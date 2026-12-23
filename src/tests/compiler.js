// Compile un croquis pour ATmega328P avec les outils installés par l'IDE Arduino.
import { execFileSync } from 'node:child_process';
import { existsSync, mkdirSync, mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { homedir, tmpdir } from 'node:os';
import { join } from 'node:path';

const SRC = join(import.meta.dirname, '..');
const DONNEES = process.platform === 'win32'
  ? join(process.env.LOCALAPPDATA, 'Arduino15')
  : join(homedir(), '.arduino15');
const ARDUINO = join(DONNEES, 'packages', 'arduino');

function derniereVersion(dossier) {
  if (!existsSync(dossier)) throw new Error(`Introuvable : ${dossier}. Installer les cartes AVR dans l'IDE Arduino.`);
  const versions = readdirSync(dossier).sort((a, b) => a.localeCompare(b, 'en', { numeric: true }));
  return join(dossier, versions.at(-1));
}

/**
 * Renvoie le programme compilé et la RAM statique utilisée, en octets.
 * `remplacements` change des constantes du croquis, pour accélérer un test.
 */
export function compiler(croquis, remplacements = {}) {
  const avr = derniereVersion(join(ARDUINO, 'hardware', 'avr'));
  const bin = join(derniereVersion(join(ARDUINO, 'tools', 'avr-gcc')), 'bin');
  const coeur = join(avr, 'cores', 'arduino');
  const bibliotheque = join(SRC, 'libraries', 'Colorduino', 'src');
  const affichage = join(SRC, 'libraries', 'Affichage', 'src');
  const sortie = mkdtempSync(join(tmpdir(), 'colorduino-'));
  try {
    let code = readFileSync(join(SRC, croquis, `${croquis}.ino`), 'utf-8');
    for (const [avant, apres] of Object.entries(remplacements)) {
      if (!code.includes(avant)) throw new Error(`Absent du croquis : ${avant}`);
      code = code.replace(avant, apres);
    }
    const principal = join(sortie, 'croquis.cpp');
    writeFileSync(principal, `#include <Arduino.h>\n${code}`);

    const options = [
      '-mmcu=atmega328p', '-DF_CPU=16000000L', '-DARDUINO=10819', '-DARDUINO_AVR_DUEMILANOVE', '-DARDUINO_ARCH_AVR',
      '-Os', '-w', '-ffunction-sections', '-fdata-sections', '-flto',
      ...[coeur, join(avr, 'variants', 'standard'), bibliotheque, affichage, join(SRC, croquis)].map((d) => `-I${d}`),
    ];
    const fichiers = readdirSync(coeur);
    const duCoeur = (extension) => fichiers.filter((f) => f.endsWith(extension)).map((f) => join(coeur, f));
    const objets = join(sortie, 'objets');
    mkdirSync(objets);
    const lancer = (outil, ...args) => execFileSync(join(bin, outil), args, { cwd: objets, encoding: 'utf-8' });

    lancer('avr-gcc', ...options, '-x', 'assembler-with-cpp', '-c', ...duCoeur('.S'));
    lancer('avr-gcc', ...options, '-std=gnu11', '-c', ...duCoeur('.c'));
    lancer('avr-g++', ...options, '-std=gnu++11', '-fno-exceptions', '-fno-threadsafe-statics', '-fpermissive',
      '-c', ...duCoeur('.cpp'), join(bibliotheque, 'Colorduino.cpp'), principal);

    const elf = join(sortie, 'croquis.elf');
    lancer('avr-gcc', '-mmcu=atmega328p', '-Os', '-w', '-flto', '-fuse-linker-plugin', '-Wl,--gc-sections',
      '-o', elf, ...readdirSync(objets), '-lm');
    const image = join(sortie, 'croquis.bin');
    lancer('avr-objcopy', '-O', 'binary', '-R', '.eeprom', elf, image);
    const tailles = lancer('avr-size', '-A', elf);
    const section = (nom) => Number(tailles.match(new RegExp(`^\\${nom}\\s+(\\d+)`, 'm'))?.[1] ?? 0);
    return { programme: readFileSync(image), ram: section('.data') + section('.bss') };
  } finally {
    rmSync(sortie, { recursive: true, force: true });
  }
}
