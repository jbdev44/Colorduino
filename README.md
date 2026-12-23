# Colorduino

Petite matrice LED RGB 8×8 autonome, sur carte HW-426 (clone de Colorduino, ATmega328P) : motifs geek, emoji et gitmoji. À terme : boîtier 3D avec batterie, alimentation, interrupteur et accès pour la reprogrammer.

## Contenu

| Dossier | Rôle |
|---|---|
| `docs/` | Fiche technique et schéma du Colorduino v1.3, document `ME039.pdf` |
| `stl/` | Modèles 3D du boîtier, en local seulement : ils seront publiés sur MakerWorld, Printables ou Thingiverse |
| `src/test_matrice/` | Croquis de test : couleurs, balayage des pixels, orientation |
| `src/motifs_8x8/` | Programme principal : défilement des motifs en ordre aléatoire, avec fondus (`motifs.h` est généré) |
| `src/outils/` | `motifs.txt` (dessins) et `generer.py`, qui produit `motifs.h` |
| `src/tests/` | Tests des croquis sur une carte simulée |
| `src/matrixLed/` | Ancien essai (Pac-Man, fantôme, Mario), gardé comme référence |
| `src/libraries/Colorduino/` | Bibliothèque [lincomatic/Colorduino](https://github.com/lincomatic/Colorduino) (GPL v3) |

## Utilisation

1. Dans l'IDE Arduino, choisir `src` comme emplacement du carnet de croquis pour utiliser la bibliothèque fournie, ou copier `src/libraries/Colorduino` dans son dossier `libraries`.
2. Carte : « Arduino Duemilanove or Diecimila », processeur ATmega328P.
3. Téléverser `test_matrice`, puis `motifs_8x8`.

Pour modifier les dessins : éditer `src/outils/motifs.txt`, puis lancer `python src/outils/generer.py`.

Réglages en tête de `motifs_8x8.ino` : luminosité, séries affichées, durée des images et des fondus, orientation.

Pour tester sans carte (Node.js et cartes AVR de l'IDE Arduino nécessaires) : `npm install` puis `npm test` dans `src/tests`.

## État au 2026-12-23

- `test_matrice` et `motifs_8x8` compilent pour ATmega328P et passent les tests sur carte simulée, mais n'ont pas encore été testés sur la carte.
- `matrixLed` ne compile pas en l'état : le croquis et ses images ne correspondent plus. `colorduino_images.h` est la version du dépôt `matrixDisplay`, `colorduino_images_v2.h` une version plus récente jamais commitée.
