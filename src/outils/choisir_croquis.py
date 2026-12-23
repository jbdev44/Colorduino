"""Compile le croquis dont le dossier porte le nom de l'environnement PlatformIO.

PlatformIO n'accepte qu'un seul `src_dir` par projet : ce script le remplace pour
chaque environnement, ce qui garde un dossier par croquis, comme l'exige l'IDE Arduino.
"""
from os.path import join

Import("env")  # noqa: F821 (fourni par PlatformIO)

env["PROJECT_SRC_DIR"] = join(env["PROJECT_DIR"], env["PIOENV"])  # noqa: F821
