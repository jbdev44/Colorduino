# Colorduino

Petite matrice LED RGB 8×8 autonome, sur carte HW-426 (clone de Colorduino, ATmega328P) : motifs geek, emoji et gitmoji. À terme : boîtier 3D avec batterie, alimentation, interrupteur et accès pour la reprogrammer.

## Contenu

| Dossier | Rôle |
|---|---|
| `docs/` | Fiche technique et schéma du Colorduino v1.3, document `ME039.pdf` |
| `stl/` | Modèles 3D du boîtier, en local seulement : ils seront publiés sur MakerWorld, Printables ou Thingiverse |
| `src/test_matrice/` | Croquis de test : couleurs, balayage des pixels, orientation |
| `src/motifs_8x8/` | Programme principal : défilement de 8 motifs choisis, en ordre aléatoire, avec fondus (`motifs.h` est généré) |
| `src/platformio.ini` | Projet PlatformIO : un environnement par croquis |
| `src/outils/` | `motifs.txt` (dessins), `generer.py`, qui produit `motifs.h`, et `choisir_croquis.py`, utilisé par PlatformIO |
| `src/tests/` | Tests des croquis sur une carte simulée |
| `src/matrixLed/` | Ancien essai (Pac-Man, fantôme, Mario), gardé comme référence |
| `src/libraries/Affichage/` | Réglages communs aux croquis : luminosité et orientation |
| `src/libraries/Colorduino/` | Bibliothèque [lincomatic/Colorduino](https://github.com/lincomatic/Colorduino) (GPL v3) |

## Utilisation

### Avec PlatformIO

Ouvrir le dossier `src` (et non la racine du dépôt) dans VS Code avec l'extension PlatformIO, ou lancer depuis `src` :

| Commande | Effet |
|---|---|
| `pio run` | Compile le programme principal, `motifs_8x8` |
| `pio run -e test_matrice` | Compile le croquis de test |
| `pio run -e test_matrice -t upload` | Téléverse le croquis de test |
| `pio run -t upload` | Téléverse le programme principal |

Le port de l'adaptateur USB-série est fixé à COM6 par `upload_port` dans `platformio.ini`. Sur un autre PC, le trouver avec `pio device list`.

### Avec l'IDE Arduino

1. Dans l'IDE Arduino, choisir `src` comme emplacement du carnet de croquis pour utiliser la bibliothèque fournie, ou copier les deux dossiers de `src/libraries` dans son dossier `libraries`.
2. Carte : « Arduino Duemilanove or Diecimila », processeur ATmega328P.
3. Téléverser `test_matrice`, puis `motifs_8x8`.

### Modifier et tester

Motifs affichés : liste `ordre` en tête de `motifs_8x8.ino`. Le dépôt contient 24 dessins ; pour en afficher un autre, ajouter son nom, pris à la fin de `motifs.h`.

Pour modifier les dessins : éditer `src/outils/motifs.txt`, puis lancer `python src/outils/generer.py`.

Réglages de luminosité et d'orientation, communs aux deux programmes : `src/libraries/Affichage/src/Affichage.h`.
Autres réglages en tête de `motifs_8x8.ino` : durée des images et des fondus.

Courant des LED, calculé d'après les fiches techniques (résistances de 1 kΩ du schéma v1.3) et non mesuré :

| `LUMINOSITE` | Moyenne des 8 motifs | Motif le plus gourmand |
|---|---|---|
| 96 | 0,18 A | 0,31 A |
| 160 | 0,31 A | 0,51 A |
| 255 (réglage actuel) | 0,49 A | 0,81 A |

Un écran entièrement blanc à 255 demanderait environ 1,2 A : `test_matrice` l'affiche à moitié.

Pour tester sans carte (Node.js et cartes AVR de l'IDE Arduino nécessaires) : `npm install` puis `npm test` dans `src/tests`.

## État au 2026-12-23

- `test_matrice` et `motifs_8x8` compilent pour ATmega328P et passent les tests sur carte simulée. `test_matrice` a été téléversé avec succès sur la carte, montée à 180° ; `motifs_8x8` reste à y essayer.
- `matrixLed` ne compile pas en l'état : le croquis et ses images ne correspondent plus. `colorduino_images.h` est la version du dépôt `matrixDisplay`, `colorduino_images_v2.h` une version plus récente jamais commitée.

## Crédits

Le pilotage de la matrice repose sur la bibliothèque [lincomatic/Colorduino](https://github.com/lincomatic/Colorduino) de Sam C. Lin, elle-même tirée du code C de zzy (ITeadStudio). Merci à eux ! Ce projet est indépendant : ce n'est pas un fork de la bibliothèque, dont une copie est fournie dans `src/libraries/Colorduino`.

## Licence

Projet sous licence [GPL v3](LICENSE), celle de la bibliothèque [lincomatic/Colorduino](https://github.com/lincomatic/Colorduino) fournie dans `src/libraries/Colorduino`. Cela vaut aussi pour `src/matrixLed`, dont le README d'origine annonçait une licence MIT.

Les PDF de `docs/` sont des documents de fabricants, non couverts par cette licence : ils restent la propriété de leurs auteurs.
