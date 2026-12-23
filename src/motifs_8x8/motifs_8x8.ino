// Défilement des motifs 8x8 geek, emoji et gitmoji sur HW-426 (clone de Colorduino).
// Bibliothèque : https://github.com/lincomatic/Colorduino
#include <Colorduino.h>
#include "motifs.h"

const uint8_t LUMINOSITE = 96;                  // 0 à 255 : plus bas = plus d'autonomie
const uint8_t SERIES = GEEK | EMOJI | GITMOJI;  // séries affichées
const unsigned int DUREE_IMAGE = 400;           // ms par image
const uint8_t IMAGES_PAR_MOTIF = 10;            // soit 4 s par motif

// Si le F du programme de test apparaît tourné ou en miroir, changer ces valeurs.
const uint8_t QUARTS_DE_TOUR = 0;               // 0 à 3, sens horaire
const bool MIROIR = false;

uint8_t echelle(uint8_t v) { return (uint16_t)v * LUMINOSITE / 255; }

void dessiner(uint8_t image) {
  for (uint8_t y = 0; y < 8; y++) {
    for (uint8_t x = 0; x < 8; x++) {
      uint8_t octet = pgm_read_byte(&IMAGES[image][y * 4 + x / 2]);
      uint8_t c = (x & 1) ? (octet & 0x0F) : (octet >> 4);
      uint8_t px = MIROIR ? 7 - x : x, py = y;
      for (uint8_t q = 0; q < QUARTS_DE_TOUR; q++) {
        uint8_t t = px;
        px = 7 - py;
        py = t;
      }
      Colorduino.SetPixel(px, py, echelle(pgm_read_byte(&PALETTE[c][0])),
                          echelle(pgm_read_byte(&PALETTE[c][1])),
                          echelle(pgm_read_byte(&PALETTE[c][2])));
    }
  }
  Colorduino.FlipPage();
}

void setup() {
  Colorduino.Init();
  unsigned char blancs[3] = {36, 63, 63};
  Colorduino.SetWhiteBal(blancs);
}

void loop() {
  for (uint8_t m = 0; m < NB_MOTIFS; m++) {
    Motif motif;
    memcpy_P(&motif, &MOTIFS[m], sizeof(motif));
    if (!(motif.serie & SERIES)) continue;
    for (uint8_t i = 0; i < IMAGES_PAR_MOTIF; i++) {
      dessiner(motif.premiereImage + i % motif.nbImages);
      delay(DUREE_IMAGE);
    }
  }
}
