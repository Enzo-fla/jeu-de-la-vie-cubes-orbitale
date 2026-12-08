# Jeu de la Vie — C++ / SFML

Projet réalisé dans le cadre de ma formation au CESI. Il reprend le Jeu de la Vie de Conway en C++, avec une interface graphique et une vue orbitale en cubes.

## Fonctionnalités

- Création manuelle ou aléatoire d'une grille.
- Simulation automatique ou pas à pas.
- Motifs prédéfinis et obstacles.
- Interface graphique avec SFML.
- Topologie bornée ou torique.
- Vue 2D et vue orbitale en cubes.
- Tests de la simulation.

La vue en cubes est une représentation visuelle : la simulation reste un automate 2D sur le plan XY.

## Compilation sous Linux Mint ou Ubuntu

Installer les dépendances :

```bash
sudo apt-get install build-essential libsfml-dev
```

Compiler l'interface graphique :

```bash
make
```

Compiler la version console :

```bash
make console
```

## Utilisation

Depuis le dossier du projet :

```bash
./jeu_de_la_vie exemples/planeur.txt
./jeu_de_la_vie exemples/planeur.txt --gui
./jeu_de_la_vie exemples/planeur.txt --3d
./jeu_de_la_vie exemples/planeur.txt --gui --torus
./jeu_de_la_vie --test
```

La commande `make console` construit la version sans interface graphique.

## Commandes de l'interface

- Clic gauche : activer une cellule ou placer un motif.
- Clic droit : effacer une cellule.
- Espace : lecture ou pause.
- N : avancer d'un pas.
- Retour arrière : réinitialiser.
- E : vider la grille.
- H : grille aléatoire.
- V : basculer entre les vues 2D et orbitale.
- Molette : zoomer.
- Clic milieu maintenu et déplacement : tourner autour du plateau.

## Format des grilles

Les fichiers d'exemple se trouvent dans `exemples/`.

- `0` : cellule morte.
- `1` : cellule vivante.
- `2` : obstacle vivant.
- `3` : obstacle mort.

La police DejaVu fournie dans `assets/` conserve sa licence dans `assets/DejaVu-LICENSE.txt`. 
