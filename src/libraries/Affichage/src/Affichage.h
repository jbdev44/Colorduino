// Réglages communs à tous les croquis : luminosité et orientation de la matrice.
#pragma once
#include <Colorduino.h>

const uint8_t LUMINOSITE = 255;    // 0 à 255 : la consommation des LED est proportionnelle
const uint8_t QUARTS_DE_TOUR = 2;  // 0 à 3, sens horaire
const bool MIROIR = false;

/** Allume un pixel aux coordonnées de l'image, tournée selon les réglages ci-dessus. */
inline void placerPixel(uint8_t x, uint8_t y, uint8_t r, uint8_t g, uint8_t b) {
  if (MIROIR) x = 7 - x;
  for (uint8_t q = 0; q < QUARTS_DE_TOUR; q++) {
    uint8_t t = x;
    x = 7 - y;
    y = t;
  }
  Colorduino.SetPixel(x, y, r, g, b);
}
