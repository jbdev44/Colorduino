# Colorduino

Firmware et documents d'une matrice LED 8×8 autonome sur HW-426 (clone de Colorduino, ATmega328P). Présentation et état : `README.md`.

- Trois sous-dossiers : `docs`, `src` et `stl` (choix du 2026-12-23, remplace les deux prévus au départ).
- Le contenu de `stl` ne doit jamais être commité : les STL sont publiés sur MakerWorld, Printables ou Thingiverse. Seul `.gitkeep` est suivi.
- Ne pas éditer `src/motifs_8x8/motifs.h` : il est généré depuis `src/outils/motifs.txt` par `generer.py`.
- `src/tests` : `npm test` compile les croquis et les exécute sur un ATmega328P simulé (avr8js), en lisant les signaux envoyés à la matrice. À lancer après toute modification d'un croquis. Il ne dit rien des couleurs réelles ni de l'orientation du clone.
- Ordre des motifs (2026-12-23) : mélangé à chaque tour, graine tirée d'un compteur d'allumages en EEPROM (adresses 0 et 1) et non d'une entrée analogique, car aucune n'est garantie flottante sur ce clone.
- PlatformIO (2026-12-23) : projet dans `src`, un environnement par croquis, nommé comme son dossier. `outils/choisir_croquis.py` change `PROJECT_SRC_DIR` selon l'environnement, pour garder les dossiers attendus par l'IDE Arduino et les tests. Nouveau croquis = nouvelle section `[env:<dossier>]`.
- `src/libraries/Colorduino` est une bibliothèque tierce (GPL v3) : ne pas la modifier.
- Branche `main` seule. Trigramme proposé : `CLD`.
