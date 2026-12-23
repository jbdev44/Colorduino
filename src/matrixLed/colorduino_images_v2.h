/*
  colorduino_images.h
  Images/frames pour matrice 8x8 stockées en PROGMEM.

  Usage :
    #include "colorduino_images.h"
    // lire une couleur :
    uint32_t c = pgm_read_dword_near(ghost8x8 + idx);
    uint8_t r = (c >> 16) & 0xFF;
    uint8_t g = (c >> 8) & 0xFF;
    uint8_t b = c & 0xFF;

  Remarque :
    - Contient : ghost8x8, pacman_closed, pacman_open, mario_frameA, mario_frameB, heart8x8
*/

#ifndef COLORUDINO_IMAGES_H
#define COLORUDINO_IMAGES_H

#include <avr/pgmspace.h>
#include <stdint.h>
#include "gamma8.h"

#define ColorduinoScreenWidth 8
#define ColorduinoScreenHeight 8

// Couleurs (format 0xRRGGBB)
#ifndef CLR_BG
#define CLR_BG 0x000000
#endif
#ifndef CLR_WHITE
#define CLR_WHITE 0xFFFFFF
#endif

// Couleurs
#define CLR_BLACK 0x000000

// MARIO COLOR (exemples, non utilisés ici)
#define CLR_RED_MARIO 0xC40000
#define CLR_SKIN_MARIO 0xF1C27D
#define CLR_YELLOW_MARIO 0xFFD700
#define CLR_BLUE_MARIO 0x0000A8
#define CLR_BROWN_MARIO 0x7B3F00

// PACMAN COLOR (exemples)
#define CLR_YELLOW_PACMAN 0xFFFF00
#define CLR_BLUE_GHOST 0x46bfee
#define CLR_BLUE_GHOST_DARK 0x46bfee
#define CLR_ORANGE_GHOST 0xdb851c
#define CLR_ORANGE_GHOST_DARK 0xdb851c
#define CLR_PINK_GHOST 0xea82e5
#define CLR_PINK_GHOST_DARK 0xea82e5
#define CLR_RED_GHOST 0x320000
#define CLR_RED_GHOST_DARK 0x320000

// MINECRAFT COLOR
#define CLR_GREEN_MINECRAFT 0x4caf50
#define CLR_BLUE_MINECRAFT 0x46bfee

// types pour HSV/RGB
typedef struct {
  uint8_t r;
  uint8_t g;
  uint8_t b;
} ColorRGB;

typedef struct {
  uint8_t h; // 0..255
  uint8_t s; // 0..255
  uint8_t v; // 0..255
} ColorHSV;

// -----------------------------------------------------------------------------
// Helpers pour le le mask et les couleurs paramétrable
// -----------------------------------------------------------------------------
static inline void clearMatrix() {
  for (uint8_t y = 0; y < ColorduinoScreenHeight; y++) {
    for (uint8_t x = 0; x < ColorduinoScreenWidth; x++) {
      Colorduino.SetPixel(x, y, 0, 0, 0);
    }
  }
}

// Retourne la couleur 0xRRGGBB pour le pixel idx du fantôme en utilisant bodyColor
static inline uint32_t colorAt(const uint8_t *maskPtr, uint16_t idx, const uint32_t colors[9]) {
  uint8_t m = pgm_read_byte_near(maskPtr + idx);
  if (m >= 0 && m <= 9) return colors[m]; // mask value 1 -> colors[0], ... 9 -> colors[8]
  return CLR_BG; // cas par defaut
}

// Remplit un buffer (taille WIDTH*HEIGHT) en RAM avec la frame du fantôme colorée.
// dest doit être un tableau uint32_t[WIDTH*HEIGHT] (ou équivalent alloué).
static inline void fillMaskFrame(const uint8_t *maskPtr, uint32_t *dest, const uint32_t colors[9]) {
  for (uint16_t i = 0; i < (ColorduinoScreenWidth * ColorduinoScreenHeight); i++) {
    dest[i] = colorAt(maskPtr, i, colors);
  }
}

// Dessine une frame 8x8 depuis une source RAM ou PROGMEM.
// frame: pointeur vers uint32_t (si fromProgmem==true => doit pointer vers un tableau PROGMEM)
// fromProgmem: true pour lire avec pgm_read_dword_near(), false pour lire directement en RAM
static inline void drawFrame(const uint32_t *frame, bool fromProgmem = false) {
  clearMatrix();
  for (uint8_t y = 0; y < ColorduinoScreenHeight; y++) {
    for (uint8_t x = 0; x < ColorduinoScreenWidth; x++) {
      uint16_t idx = (uint16_t)y * (uint16_t)ColorduinoScreenWidth + x;
      uint32_t c;
      if (fromProgmem) {
        c = pgm_read_dword_near(frame + idx);
      } else {
        c = frame[idx];
      }
      uint8_t r = (c >> 16) & 0xFF;
      uint8_t g = (c >> 8) & 0xFF;
      uint8_t b = c & 0xFF;
      Colorduino.SetPixel(x, y, r, g, b);
    }
  }
  Colorduino.FlipPage();  // ou Colorduino.Show() selon ta lib
}

// -----------------------------------------------------------------------------
// Fantôme : mask 8x8 (valeurs 0..3) stocké en PROGMEM (row-major)
// 0 = background, 1 = mainColor, 2 = eye white, 3 = pupil black, 4 = secondColor
//
// Mask dérivé du fantôme fourni : toutes les variantes de rouge sont considérées
// comme "body" (1). Les blancs = yeux (2), les noirs = pupilles (3).
// -----------------------------------------------------------------------------
const uint8_t ghost_mask[ColorduinoScreenWidth * ColorduinoScreenHeight] PROGMEM = {
  0, 0, 1, 1, 2, 2, 0, 0,
  0, 1, 1, 1, 1, 2, 2, 0,
  1, 1, 3, 0, 1, 3, 0, 2,
  1, 1, 3, 3, 1, 3, 3, 2,
  1, 1, 1, 1, 1, 1, 2, 2,
  1, 1, 1, 1, 1, 1, 2, 2,
  1, 1, 1, 1, 1, 1, 2, 2,
  1, 0, 1, 0, 1, 0, 2, 2
};

// -----------------------------------------------------------------------------
// Pac-Man fermé / ouvert (simplifié)
const uint8_t pacman_closed[ColorduinoScreenWidth * ColorduinoScreenHeight] PROGMEM = {
  0, 0, 1, 1, 1, 1, 0, 0,
  0, 1, 1, 1, 0, 1, 1, 0,
  1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1,
  0, 1, 1, 1, 1, 1, 1, 0,
  0, 0, 1, 1, 1, 1, 0, 0
};

const uint8_t pacman_open[ColorduinoScreenWidth * ColorduinoScreenHeight] PROGMEM = {
  0, 0, 1, 1, 1, 1, 0, 0,
  0, 1, 1, 1, 0, 1, 1, 0,
  1, 1, 1, 1, 1, 1, 1, 0,
  1, 1, 1, 1, 1, 0, 0, 0,
  1, 1, 1, 1, 0, 0, 0, 0,
  1, 1, 1, 1, 1, 1, 0, 0,
  0, 1, 1, 1, 1, 1, 1, 0,
  0, 0, 1, 1, 1, 1, 0, 0
};

// -----------------------------------------------------------------------------
// Mario : 2 frames simples pour marche (8x8)
const uint8_t mario_frameA[ColorduinoScreenWidth * ColorduinoScreenHeight] PROGMEM = {
  0, 0, 1, 1, 1, 1, 0, 0,
  1, 1, 1, 1, 1, 1, 1, 1,
  3, 3, 3, 4, 1, 2, 1, 0,
  3, 4, 3, 4, 4, 3, 4, 4,
  4, 4, 4, 4, 3, 3, 3, 0,
  0, 3, 1, 3, 1, 3, 0, 0,
  4, 1, 4, 1, 4, 1, 4, 0,
  0, 1, 1, 0, 1, 1, 0, 0
};

const uint8_t mario_frameB[ColorduinoScreenWidth * ColorduinoScreenHeight] PROGMEM = {
  0, 0, 1, 1, 1, 1, 0, 0,
  0, 1, 1, 1, 1, 1, 1, 0,
  1, 1, 2, 1, 1, 2, 1, 1,
  1, 2, 2, 2, 2, 2, 2, 1,
  1, 2, 2, 4, 4, 2, 2, 1,
  0, 2, 2, 2, 2, 2, 2, 0,
  0, 0, 0, 2, 0, 0, 0, 0,
  0, 0, 2, 0, 0, 0, 0, 0
};

// -----------------------------------------------------------------------------
// Coeur 8x8 (rouge simple)
const uint8_t heart_mask[ColorduinoScreenWidth * ColorduinoScreenHeight] PROGMEM = {
  0, 1, 1, 0, 0, 1, 1, 0,
  1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1,
  0, 1, 1, 1, 1, 1, 1, 0,
  0, 0, 1, 1, 1, 1, 0, 0,
  0, 0, 0, 1, 1, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0
};

// -----------------------------------------------------------------------------
// vault boy 8x8
const uint8_t vault_boy_mask[ColorduinoScreenWidth * ColorduinoScreenHeight] PROGMEM = {
  0, 0, 1, 1, 1, 1, 0, 0,
  0, 1, 1, 1, 1, 1, 0, 0,
  0, 1, 2, 99, 2, 99, 0, 0,
  0, 2, 2, 2, 2, 2, 0, 0,
  3, 3, 3, 1, 3, 3, 3, 2,
  2, 3, 3, 1, 3, 3, 0, 0,
  0, 3, 3, 1, 3, 3, 0, 0,
  0, 4, 0, 0, 0, 4, 0, 0
};

// -----------------------------------------------------------------------------
// minecraft 8x8
const uint8_t minecraft_mask[ColorduinoScreenWidth * ColorduinoScreenHeight] PROGMEM = {
  2, 1, 1, 2, 1, 1, 2, 1,
  1, 0, 0, 2, 1, 0, 0, 1,
  1, 0, 0, 1, 1, 0, 0, 1,
  2, 1, 1, 0, 0, 1, 1, 2,
  1, 1, 0, 0, 0, 0, 1, 1,
  2, 1, 0, 0, 0, 0, 1, 1,
  1, 1, 0, 1, 1, 0, 2, 1,
  1, 1, 2, 1, 2, 1, 1, 1
};

// -----------------------------------------------------------------------------
// --- Affichages / Animations -----------------------------------------------
// -----------------------------------------------------------------------------

// affiche un fantome (mask version)
void showGhost(uint16_t holdMs = 1500) {
  uint32_t mainColors[] = { CLR_RED_GHOST, CLR_BLUE_GHOST, CLR_PINK_GHOST, CLR_ORANGE_GHOST };
  uint32_t secondColors[] = { CLR_RED_GHOST_DARK, CLR_BLUE_GHOST_DARK, CLR_PINK_GHOST_DARK, CLR_ORANGE_GHOST_DARK };
  uint8_t ci = random(sizeof(mainColors) / sizeof(mainColors[0]));
  const uint32_t colors[9] = { CLR_BG, mainColors[ci], secondColors[ci], CLR_WHITE };
  // ghost_mask is uint8_t mask, index 5 in mask used for second color
  // we pass color1=mainColors[ci], color5=secondColors[ci] by using color2.. etc:
  // fillMaskFrame supports up to color9; we set color5 argument
  uint32_t buf[ColorduinoScreenWidth * ColorduinoScreenHeight];
  fillMaskFrame(ghost_mask, buf, colors);
  drawFrame(buf);
  delay(holdMs);
}

void showPacman(uint16_t holdMs = 1500) {
  uint32_t buf[ColorduinoScreenWidth * ColorduinoScreenHeight];
  const uint32_t colors[9] = { CLR_BG, CLR_YELLOW_PACMAN };
  fillMaskFrame(pacman_open, buf, colors);
  drawFrame(buf);
  delay(holdMs);
}

void showHeart(uint16_t holdMs = 1500) {
  uint32_t buf[ColorduinoScreenWidth * ColorduinoScreenHeight];
  const uint32_t colors[9] = { CLR_BG, CLR_RED_MARIO };
  fillMaskFrame(heart_mask, buf, colors);
  drawFrame(buf);
  delay(holdMs);
}

void showVaultBoy(uint16_t holdMs = 1500) {
  uint32_t buf[ColorduinoScreenWidth * ColorduinoScreenHeight];
  const uint32_t colors[9] = { CLR_WHITE, CLR_YELLOW_MARIO, CLR_SKIN_MARIO, CLR_BLUE_MARIO, CLR_BROWN_MARIO };
  fillMaskFrame(vault_boy_mask, buf, colors);
  drawFrame(buf);
  delay(holdMs);
}

void showMinecraft(uint16_t holdMs = 1500) {
  uint32_t buf[ColorduinoScreenWidth * ColorduinoScreenHeight];
  const uint32_t colors[9] = { CLR_BG, CLR_GREEN_MINECRAFT, CLR_BLUE_MINECRAFT };
  fillMaskFrame(minecraft_mask, buf, colors);
  drawFrame(buf);
  delay(holdMs);
}

#endif // COLORUDINO_IMAGES_H