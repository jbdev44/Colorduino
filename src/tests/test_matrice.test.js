import assert from 'node:assert/strict';
import { describe, it } from 'node:test';
import { Carte } from './carte.js';
import { compiler } from './compiler.js';

describe('test_matrice', () => {
  it('commence par un écran rouge uni', () => {
    // GIVEN
    const carte = new Carte(compiler('test_matrice').programme);

    // WHEN
    carte.avancer(0.5);

    // THEN
    assert.deepEqual(carte.images.at(-1).pixels, Array(64).fill([128, 0, 0]));
  });
});
