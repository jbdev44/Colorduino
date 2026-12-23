// Test de la carte HW-426 (clone de Colorduino).
// Bibliothèque : https://github.com/lincomatic/Colorduino
// Carte dans l'IDE : "Arduino Duemilanove or Diecimila", processeur ATmega328P.
#include <Affichage.h> // luminosité et orientation, communes à tous les croquis

const unsigned long DUREE_COULEUR = 5000; // laisse le temps de lire l'ampèremètre
const unsigned long DUREE_PIXEL = 80;
// Blanc plein à moitié : à fond, il pourrait dépasser 1 A, la limite du convertisseur.
const uint8_t NIVEAU_BLANC = LUMINOSITE / 2;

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
  remplir(LUMINOSITE, 0, 0);
  remplir(0, LUMINOSITE, 0);
  remplir(0, 0, LUMINOSITE);
  remplir(NIVEAU_BLANC, NIVEAU_BLANC, NIVEAU_BLANC);
  remplir(0, 0, 0);

  // 2. Un pixel parcourt la matrice, de gauche à droite puis de haut en bas
  for (uint8_t i = 0; i < 64; i++) {
    vider();
    placerPixel(i % 8, i / 8, LUMINOSITE, LUMINOSITE, LUMINOSITE);
    Colorduino.FlipPage();
    delay(DUREE_PIXEL);
  }

  // 3. Un F vert, à lire à l'endroit, avec un point rouge en haut à gauche
  static const uint8_t F[8] = {0x00, 0x3E, 0x20, 0x3C, 0x20, 0x20, 0x20, 0x00};
  vider();
  for (uint8_t y = 0; y < 8; y++)
    for (uint8_t x = 0; x < 8; x++)
      if (F[y] & (0x80 >> x)) placerPixel(x, y, 0, LUMINOSITE, 0);
  placerPixel(0, 0, LUMINOSITE, 0, 0);
  Colorduino.FlipPage();
  delay(DUREE_COULEUR);
}
