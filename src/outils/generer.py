"""Génère motifs_8x8/motifs.h (et un JSON avec --json) depuis motifs.txt."""
import json, pathlib, sys
ICI = pathlib.Path(__file__).resolve().parent
# Valeurs pour les trois couleurs du pilote au maximum : le blanc neutre contient 146 de rouge.
# Chaque couleur vive a au moins une composante à 255, pour être aussi lumineuse que possible.
PALETTE = {'.':(0,0,0),'R':(255,0,0),'O':(255,122,0),'Y':(219,255,0),'G':(0,255,35),
 'C':(0,255,255),'B':(0,40,255),'V':(170,0,255),'P':(255,87,192),'W':(146,255,255),
 'N':(75,44,0),'g':(60,105,120),'S':(255,210,87)}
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
h += ['};','','struct Motif { uint8_t premiereImage; uint8_t nbImages; };','','const Motif MOTIFS[] PROGMEM = {']
h += [f"  {{{d}, {n}}}, // {m['id']}" for d,n,m in table]
h += ['};','','// Noms à utiliser dans la liste des motifs affichés, dans l\'ordre de MOTIFS','enum NomMotif : uint8_t {']
h += [f"  {m['id'].upper()}," for m in motifs] + ['};','']
(ICI.parent/'motifs_8x8'/'motifs.h').write_text('\n'.join(h), encoding='utf-8')
if '--json' in sys.argv:
    print(json.dumps(dict(palette=PALETTE, motifs=motifs), ensure_ascii=False, separators=(',',':')))
