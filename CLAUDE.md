# Colorduino

Firmware et documents d'une matrice LED 8×8 autonome sur HW-426 (clone de Colorduino, ATmega328P). Présentation et état : `README.md`.

- Deux sous-dossiers seulement, `docs` et `src` (choix du 2026-12-23).
- Ne pas éditer `src/motifs_8x8/motifs.h` : il est généré depuis `src/outils/motifs.txt` par `generer.py`.
- `src/libraries/Colorduino` est une bibliothèque tierce (GPL v3) : ne pas la modifier.
- Branche `main` seule. Trigramme proposé : `CLD`.
