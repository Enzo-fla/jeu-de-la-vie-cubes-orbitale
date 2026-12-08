# Game of Life (C++ / SFML)

## Compilation

MSYS2 (terminal UCRT64) :

    pacman -S mingw-w64-ucrt-x86_64-sfml
    g++ -std=c++17 -Isrc src/*.cpp -o jeu_de_la_vie -lsfml-graphics -lsfml-window -lsfml-system

Linux / WSL :

    sudo apt-get install build-essential libsfml-dev
    make

Sans SFML (console et tests uniquement) :

    make console

Le programme se lance depuis le dossier du projet (le dossier assets/ contient la police de l'interface).

## Utilisation

    ./jeu_de_la_vie exemples/planeur.txt                 mode console, sorties dans planeur_out
    ./jeu_de_la_vie exemples/planeur.txt --gui           interface graphique
    ./jeu_de_la_vie exemples/planeur.txt --3d            interface graphique, demarre en vue caméra orbitale
    ./jeu_de_la_vie exemples/planeur.txt --gui --torus   grille torique
    ./jeu_de_la_vie --test                               tests unitaires

## Interface graphique

Souris : clic gauche active une cellule, clic droit l'efface, maintenir pour dessiner.
Avec un motif selectionne dans le panneau, le clic gauche le place sur la grille.

Clavier : Espace lecture/pause, N pas a pas, Retour arriere reinitialisation, E vider, H aleatoire,
V vue 2D/caméra orbitale, X lignes de grille, Echap outil cellule.
Motifs au curseur : B bloc, C clignotant, P planeur, U pulsar, L vaisseau, R pentomino, G canon.

Vue 3D volumétrique : les cellules vivantes et les obstacles sont affichés sous forme de petits cubes avec une face supérieure et des faces latérales ombrées. Le moteur du Jeu de la vie reste un automate 2D sur le plan XY : la hauteur des cubes est un effet de représentation, elle ne crée pas une troisième dimension de simulation. Maintenir le clic milieu et déplacer la souris pour tourner autour du plateau (rotation horizontale complète et inclinaison au-dessus / en dessous). Molette pour zoomer. Les flèches gauche/droite tournent horizontalement ; haut/bas changent l’inclinaison.

Sauver / Charger : fichier sauvegarde.txt (meme format que les fichiers d'entree).
Format : 0 mort, 1 vivant, 2 obstacle vivant, 3 obstacle mort.
