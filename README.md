# jeu-de-la-vie-cubes-orbitale
Jeu de la vie en C++ avec interface SFML, édition de motifs et vue orbitale en cubes.
# Jeu de la Vie

Projet réalisé dans le cadre de ma formation au CESI.

L'objectif est de reproduire le Jeu de la Vie de Conway en C++, en travaillant notamment sur la programmation orientée objet, la gestion d'une grille et l'évolution des cellules au fil des générations.

## Fonctionnalités

- Création manuelle ou aléatoire d'une grille.
- Simulation automatique des générations.
- Interface graphique avec SFML.
- Affichage en 2D et visualisation 3D.
- Possibilité de faire pivoter le plateau.
- Gestion d'une grille avec topologie torique.
- Tests du fonctionnement de la simulation.

## Technologies utilisées

- C++
- SFML
- Make
- Git

## Compilation

Le projet utilise un Makefile.

```bash
make
```

Pour lancer le programme :

```bash
./jeu_de_la_vie exemples/planeur.txt --gui
```

Pour afficher la visualisation 3D :

```bash
./jeu_de_la_vie exemples/planeur.txt --gui --3d
```

## Contexte

Ce projet m'a permis de mettre en pratique la programmation orientée objet et de travailler sur la représentation et la simulation d'un système évolutif.
