# Colorduino

Firmware et documents d'une matrice LED 8×8 autonome sur HW-426 (clone de Colorduino, ATmega328P). Présentation et état : `README.md`.

- Trois sous-dossiers : `docs`, `src` et `stl` (choix du 2026-12-23, remplace les deux prévus au départ).
- Le contenu de `stl` ne doit jamais être commité : les STL sont publiés sur MakerWorld, Printables ou Thingiverse. Seul `.gitkeep` est suivi.
- Ne pas éditer `src/motifs_8x8/motifs.h` : il est généré depuis `src/outils/motifs.txt` par `generer.py`.
- `src/libraries/Colorduino` est une bibliothèque tierce (GPL v3) : ne pas la modifier.
- Branche `main` seule. Trigramme proposé : `CLD`.
