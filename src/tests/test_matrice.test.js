import assert from 'node:assert/strict';
import { before, describe, it } from 'node:test';
import { Carte } from './carte.js';
import { compiler } from './compiler.js';

const RAPIDE = { 'DUREE_COULEUR = 5000': 'DUREE_COULEUR = 50', 'DUREE_PIXEL = 80': 'DUREE_PIXEL = 20' };
const NOIR = [0, 0, 0], ROUGE = [255, 0, 0], VERT = [0, 255, 0], BLEU = [0, 0, 255];

describe('test_matrice', () => {
  let images, ecransUnis, correction;

  before(() => {
    const carte = new Carte(compiler('test_matrice', RAPIDE).programme);
    carte.avancer(1.8);
    correction = carte.correction;
    images = carte.images.map((i) => i.pixels);
    // Écarte les images de transition, saisies au milieu d'un changement d'écran.
    ecransUnis = images.filter((pixels) => pixels.every((p) => p.join() === pixels[0].join()))
      .map(([couleur]) => couleur).filter((couleur) => couleur.join() !== NOIR.join());
  });

  it('laisse les trois couleurs du pilote à leur maximum', () => {
    // GIVEN
    const maximum = 63;

    // WHEN
    const reglee = correction;

    // THEN
    assert.deepEqual(reglee, { r: maximum, g: maximum, b: maximum });
  });

  it('commence par un écran rouge uni, à pleine luminosité', () => {
    // GIVEN
    const ecrans = ecransUnis;

    // WHEN
    const premier = ecrans[0];

    // THEN
    assert.deepEqual(premier, ROUGE);
  });

  it('limite le blanc plein à la moitié de la luminosité, pour ménager le convertisseur', () => {
    // GIVEN
    const ecrans = ecransUnis;

    // WHEN
    const apresLeBleu = ecrans[ecrans.findIndex((couleur) => couleur.join() === BLEU.join()) + 1];

    // THEN
    assert.deepEqual(apresLeBleu, [72, 127, 127]);
  });

  it('affiche le F tourné de 180°, avec le point rouge dans le coin opposé', () => {
    // GIVEN
    const F = ['........', '..#####.', '..#.....', '..####..', '..#.....', '..#.....', '..#.....', '........'];
    const attendue = [...F.join('')].map((c) => (c === '#' ? VERT : NOIR));
    attendue[0] = ROUGE;
    attendue.reverse();

    // WHEN
    const affichees = images.map((pixels) => pixels.join());

    // THEN
    assert.equal(affichees.filter((i) => i === attendue.join()).length, 1);
  });
});
