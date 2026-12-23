"""Génère motifs_8x8/motifs.h (et un JSON avec --json) depuis motifs.txt."""
import json, pathlib, sys
ICI = pathlib.Path(__file__).resolve().parent
PALETTE = {'.':(0,0,0),'R':(255,0,0),'O':(255,70,0),'Y':(255,170,0),'G':(0,220,30),
 'C':(0,190,255),'B':(0,40,255),'V':(130,0,255),'P':(255,50,110),'W':(255,255,255),
 'N':(90,30,0),'g':(70,70,80),'S':(255,120,50)}
INDEX = {c:i for i,c in enumerate(PALETTE)}
motifs = []
for ligne in (ICI/'motifs.txt').read_text(encoding='utf-8').splitlines():
    if ligne.startswith('@'):
        serie, ident, nom, sens = ligne[1:].split('|')
        motifs.append(dict(serie=serie, id=ident, nom=nom, sens=sens, images=[]))
    elif ligne.strip() and not ligne.startswith('#'):
        img = ligne.split()
        assert len(img)==8 and all(len(l)==8 and set(l)<=set(PALETTE) for l in img), (motifs[-1]['id'], img)
        motifs[-1]['images'].append(''.join(img))
assert all(1<=len(m['images'])<=2 for m in motifs)
h = ['// Fichier généré par outils/generer.py : modifier outils/motifs.txt, puis relancer.',
     '#pragma once','#include <avr/pgmspace.h>','',
     '// 2 pixels par octet (indice de palette), 32 octets par image','const uint8_t PALETTE[][3] PROGMEM = {']
h += [f'  {{{r}, {g}, {b}}}, // {c}' for c,(r,g,b) in PALETTE.items()] + ['};','','const uint8_t IMAGES[][32] PROGMEM = {']
debut, table = 0, []
for m in motifs:
    for i,img in enumerate(m['images']):
        o = [INDEX[img[k]]<<4 | INDEX[img[k+1]] for k in range(0,64,2)]
        h.append(f"  {{{','.join(f'0x{v:02X}' for v in o)}}}, // {m['id']} {i+1}")
    table.append((debut,len(m['images']),m)); debut += len(m['images'])
h += ['};','','enum Serie : uint8_t { GEEK = 1, EMOJI = 2, GITMOJI = 4 };',
      'struct Motif { uint8_t premiereImage; uint8_t nbImages; uint8_t serie; };','','const Motif MOTIFS[] PROGMEM = {']
h += [f"  {{{d}, {n}, {m['serie'].upper()}}}, // {m['id']}" for d,n,m in table]
h += ['};','const uint8_t NB_MOTIFS = sizeof(MOTIFS) / sizeof(MOTIFS[0]);','']
(ICI.parent/'motifs_8x8'/'motifs.h').write_text('\n'.join(h), encoding='utf-8')
if '--json' in sys.argv:
    print(json.dumps(dict(palette=PALETTE, motifs=motifs), ensure_ascii=False, separators=(',',':')))
