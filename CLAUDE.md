# Colorduino

Firmware et documents d'une matrice LED 8×8 autonome sur HW-426 (clone de Colorduino, ATmega328P). Présentation et état : `README.md`.

- Trois sous-dossiers : `docs`, `src` et `stl` (choix du 2026-12-23, remplace les deux prévus au départ).
- Le contenu de `stl` ne doit jamais être commité : les STL sont publiés sur MakerWorld, Printables ou Thingiverse. Seul `.gitkeep` est suivi.
- Ne pas éditer `src/motifs_8x8/motifs.h` : il est généré depuis `src/outils/motifs.txt` par `generer.py`.
- `src/tests` : `npm test` compile les croquis et les exécute sur un ATmega328P simulé (avr8js), en lisant les signaux envoyés à la matrice. À lancer après toute modification d'un croquis. Il ne dit rien des couleurs réelles ni de l'orientation du clone.
- Ordre des motifs (2026-12-23) : mélangé à chaque tour, graine tirée d'un compteur d'allumages en EEPROM (adresses 0 et 1) et non d'une entrée analogique, car aucune n'est garantie flottante sur ce clone.
- Version finale (2026-12-23) : seuls 8 motifs choisis par jb sont affichés (liste `ordre` de `motifs_8x8.ino`). Les 16 autres dessins restent dans `motifs.txt` et `motifs.h` pour pouvoir être réactivés : ne pas les supprimer.
- PlatformIO (2026-12-23) : projet dans `src`, un environnement par croquis, nommé comme son dossier. `outils/choisir_croquis.py` change `PROJECT_SRC_DIR` selon l'environnement, pour garder les dossiers attendus par l'IDE Arduino et les tests. Nouveau croquis = nouvelle section `[env:<dossier>]`.
- Luminosité et orientation (2026-12-23) : communes aux croquis, dans `src/libraries/Affichage`. Tout dessin passe par `placerPixel`, jamais par `Colorduino.SetPixel`. Affichage tourné de 180° et luminosité 255 à la demande de jb après essai sur la carte. Pas de blanc plein à 255 : environ 1,2 A calculés, pour un convertisseur MT3608 donné pour 1 A.
- Couleurs (2026-12-23) : les trois corrections du DM163 sont à 63, la balance des blancs se fait dans la palette de `generer.py` (blanc neutre = 146 de rouge, `ROUGE_DU_BLANC`), pour ne pas assombrir les couleurs chaudes.
- `src/libraries/Colorduino` est une bibliothèque tierce (GPL v3) : ne pas la modifier.
- Branche `main` seule. Trigramme proposé : `CLD`.
