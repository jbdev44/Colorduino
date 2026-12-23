import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { join } from 'node:path';
import { before, describe, it } from 'node:test';
import { Carte } from './carte.js';
import { compiler } from './compiler.js';

const LUMINOSITE = 255;
const RAPIDE = { 'DUREE_IMAGE = 400': 'DUREE_IMAGE = 40', 'PALIERS_FONDU = 16': 'PALIERS_FONDU = 4' };
const SECONDES_PAR_MOTIF_RAPIDE = 0.6;

const CHOISIS = ['envahisseur', 'fantome', 'glouton', 'champignon', 'blocs', 'manette', 'fire', 'rocket'];

/** Motifs attendus, lus dans motifs.h : { nom, images }, chaque image étant ses 192 composantes jointes. */
function lireMotifs() {
  const source = readFileSync(join(import.meta.dirname, '..', 'motifs_8x8', 'motifs.h'), 'utf-8');
  const palette = [...source.matchAll(/\{(\d+), (\d+), (\d+)\}, \/\/ .$/gm)]
    .map((m) => m.slice(1, 4).map((v) => Math.floor((Number(v) * LUMINOSITE) / 255)));
  // Affichage tourné de 180° : le dernier pixel du dessin arrive en premier.
  const images = [...source.matchAll(/\{(0x[^}]+)\}/g)].map((m) =>
    m[1].split(',').map(Number).flatMap((o) => [palette[o >> 4], palette[o & 15]]).reverse().join());
  return [...source.matchAll(/\{(\d+), (\d+)\}, \/\/ ([a-z_]+)$/gm)].map(([, debut, nombre, nom]) => ({
    nom,
    images: images.slice(Number(debut), Number(debut) + Number(nombre)),
  }));
}

const intensite = ({ pixels }) => Math.max(...pixels.flat());

/** Découpe les images affichées à chaque extinction, puis reconnaît le motif de chaque morceau. */
function motifsAffiches(carte, motifs) {
  const connues = new Set(motifs.flatMap((m) => m.images));
  const morceaux = [new Set()];
  for (const image of carte.images) {
    const cle = image.pixels.flat().join();
    if (intensite(image) === 0) morceaux.push(new Set());
    else if (connues.has(cle)) morceaux.at(-1).add(cle);
  }
  return morceaux.filter((vues) => vues.size > 0).map((vues) =>
    motifs.find((m) => m.images.length === vues.size && m.images.every((i) => vues.has(i)))?.nom ?? 'inconnu');
}

describe('motifs_8x8', () => {
  const motifs = lireMotifs().filter((m) => CHOISIS.includes(m.nom));
  let affiches, apresRedemarrage;

  before(() => {
    const { programme } = compiler('motifs_8x8', RAPIDE);
    const carte = new Carte(programme);
    carte.avancer(2 * motifs.length * SECONDES_PAR_MOTIF_RAPIDE);
    affiches = motifsAffiches(carte, motifs);
    const redemarree = new Carte(programme, carte.eeprom);
    redemarree.avancer(9 * SECONDES_PAR_MOTIF_RAPIDE);
    apresRedemarrage = motifsAffiches(redemarree, motifs);
  });

  it('affiche une seule fois par tour les 8 motifs choisis', () => {
    // GIVEN
    const attendus = [...CHOISIS].sort();

    // WHEN
    const premierTour = affiches.slice(0, CHOISIS.length).sort();

    // THEN
    assert.deepEqual(premierTour, attendus);
  });

  it("change l'ordre des motifs au tour suivant", () => {
    // GIVEN
    const premierTour = affiches.slice(0, 8);

    // WHEN
    const secondTour = affiches.slice(motifs.length, motifs.length + 8);

    // THEN
    assert.equal(secondTour.length, 8);
    assert.notDeepEqual(secondTour, premierTour);
  });

  it("change l'ordre des motifs à l'allumage suivant", () => {
    // GIVEN
    const premierAllumage = affiches.slice(0, 8);

    // WHEN
    const secondAllumage = apresRedemarrage.slice(0, 8);

    // THEN
    assert.equal(secondAllumage.length, 8);
    assert.notDeepEqual(secondAllumage, premierAllumage);
  });

  it("n'affiche jamais deux fois de suite le même motif", () => {
    // GIVEN
    const suite = affiches;

    // WHEN
    const repetitions = suite.filter((nom, i) => nom === suite[i - 1]);

    // THEN
    assert.deepEqual(repetitions, []);
  });

  it('fait apparaître le premier motif en fondu, sans dépasser la luminosité choisie', () => {
    // GIVEN
    const carte = new Carte(compiler('motifs_8x8').programme);

    // WHEN
    carte.avancer(0.5);
    const paliers = [...new Set(carte.images.map(intensite))];

    // THEN
    assert.deepEqual(paliers, [...paliers].sort((a, b) => a - b));
    assert.ok(paliers.length > 10, `seulement ${paliers.length} paliers`);
    assert.equal(paliers.at(-1), LUMINOSITE);
  });
});
