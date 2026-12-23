// Défilement des motifs 8x8 geek, emoji et gitmoji sur HW-426 (clone de Colorduino).
// Bibliothèque : https://github.com/lincomatic/Colorduino
#include <Colorduino.h>
#include <avr/eeprom.h>
#include "motifs.h"

const uint8_t LUMINOSITE = 96;                  // 0 à 255 : plus bas = plus d'autonomie
const uint8_t SERIES = GEEK | EMOJI | GITMOJI;  // séries affichées
const unsigned int DUREE_IMAGE = 400;           // ms par image
const uint8_t IMAGES_PAR_MOTIF = 10;            // soit 4 s par motif, hors fondus
const uint8_t PALIERS_FONDU = 16;               // 1 = pas de fondu
const uint8_t DUREE_PALIER = 20;                // ms, soit environ 0,3 s par fondu

// Si le F du programme de test apparaît tourné ou en miroir, changer ces valeurs.
const uint8_t QUARTS_DE_TOUR = 0;               // 0 à 3, sens horaire
const bool MIROIR = false;

static_assert(SERIES & (GEEK | EMOJI | GITMOJI), "Choisir au moins une série");

uint8_t ordre[NB_MOTIFS];  // indices des motifs affichés, mélangés à chaque tour
uint8_t nbAffiches = 0;

uint8_t echelle(uint8_t v, uint8_t niveau) { return (uint16_t)v * niveau / 255; }

void dessiner(uint8_t image, uint8_t niveau) {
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
      Colorduino.SetPixel(px, py, echelle(pgm_read_byte(&PALETTE[c][0]), niveau),
                          echelle(pgm_read_byte(&PALETTE[c][1]), niveau),
                          echelle(pgm_read_byte(&PALETTE[c][2]), niveau));
    }
  }
  Colorduino.FlipPage();
}

// Progression au carré : l'œil perçoit mieux les écarts dans les faibles luminosités.
uint8_t niveauPalier(uint8_t palier) {
  return (uint32_t)LUMINOSITE * palier * palier / ((uint16_t)PALIERS_FONDU * PALIERS_FONDU);
}

void apparaitre(uint8_t image) {
  for (uint8_t p = 1; p <= PALIERS_FONDU; p++) {
    dessiner(image, niveauPalier(p));
    delay(DUREE_PALIER);
  }
}

void disparaitre(uint8_t image) {
  for (uint8_t p = PALIERS_FONDU; p-- > 0;) {
    dessiner(image, niveauPalier(p));
    delay(DUREE_PALIER);
  }
}

void afficher(const Motif &motif) {
  apparaitre(motif.premiereImage);
  uint8_t image = motif.premiereImage;
  for (uint8_t i = 0; i < IMAGES_PAR_MOTIF; i++) {
    image = motif.premiereImage + i % motif.nbImages;
    dessiner(image, LUMINOSITE);
    delay(DUREE_IMAGE);
  }
  disparaitre(image);
}

void echanger(uint8_t a, uint8_t b) {
  uint8_t t = ordre[a];
  ordre[a] = ordre[b];
  ordre[b] = t;
}

// Mélange de Fisher-Yates, sans reprendre par le motif qui vient d'être affiché.
void melanger() {
  uint8_t dernier = ordre[nbAffiches - 1];
  for (uint8_t i = nbAffiches - 1; i > 0; i--) echanger(i, random(i + 1));
  if (ordre[0] == dernier) echanger(0, nbAffiches - 1);
}

// Aucune entrée n'est garantie « flottante » sur ce clone pour tirer une graine au hasard :
// un compteur d'allumages en EEPROM (100 000 écritures garanties) donne un ordre neuf à chaque fois.
void initialiserHasard() {
  uint16_t *adresse = (uint16_t *)0;
  uint16_t allumages = eeprom_read_word(adresse) + 1;
  eeprom_write_word(adresse, allumages);
  randomSeed(((uint32_t)allumages + 1) * 2654435761UL);
}

void setup() {
  Colorduino.Init();
  unsigned char blancs[3] = {36, 63, 63};
  Colorduino.SetWhiteBal(blancs);
  initialiserHasard();
  for (uint8_t m = 0; m < NB_MOTIFS; m++)
    if (pgm_read_byte(&MOTIFS[m].serie) & SERIES) ordre[nbAffiches++] = m;
}

void loop() {
  melanger();
  for (uint8_t i = 0; i < nbAffiches; i++) {
    Motif motif;
    memcpy_P(&motif, &MOTIFS[ordre[i]], sizeof(motif));
    afficher(motif);
  }
}
