// Test de la carte HW-426 (clone de Colorduino).
// Bibliothèque : https://github.com/lincomatic/Colorduino
// Carte dans l'IDE : "Arduino Duemilanove or Diecimila", processeur ATmega328P.
#include <Colorduino.h>

const uint8_t NIVEAU = 128;             // luminosité du test, 0 à 255
const unsigned long DUREE_COULEUR = 5000; // laisse le temps de lire l'ampèremètre

void vider() {
  for (uint8_t y = 0; y < 8; y++)
    for (uint8_t x = 0; x < 8; x++) Colorduino.SetPixel(x, y, 0, 0, 0);
}

void remplir(uint8_t r, uint8_t g, uint8_t b) {
  Colorduino.ColorFill(r, g, b);
  delay(DUREE_COULEUR);
}

void setup() {
  Colorduino.Init();
  unsigned char blancs[3] = {36, 63, 63}; // rouge, vert, bleu (0 à 63)
  Colorduino.SetWhiteBal(blancs);
}

void loop() {
  // 1. Couleurs pleines : rouge, vert, bleu, blanc, puis éteint
  remplir(NIVEAU, 0, 0);
  remplir(0, NIVEAU, 0);
  remplir(0, 0, NIVEAU);
  remplir(NIVEAU, NIVEAU, NIVEAU);
  remplir(0, 0, 0);

  // 2. Un pixel parcourt la matrice, de gauche à droite puis de haut en bas
  for (uint8_t i = 0; i < 64; i++) {
    vider();
    Colorduino.SetPixel(i % 8, i / 8, NIVEAU, NIVEAU, NIVEAU);
    Colorduino.FlipPage();
    delay(80);
  }

  // 3. Un F vert, à lire à l'endroit, avec un point rouge en haut à gauche
  static const uint8_t F[8] = {0x00, 0x3E, 0x20, 0x3C, 0x20, 0x20, 0x20, 0x00};
  vider();
  for (uint8_t y = 0; y < 8; y++)
    for (uint8_t x = 0; x < 8; x++)
      if (F[y] & (0x80 >> x)) Colorduino.SetPixel(x, y, 0, NIVEAU, 0);
  Colorduino.SetPixel(0, 0, NIVEAU, 0, 0);
  Colorduino.FlipPage();
  delay(DUREE_COULEUR);
}
