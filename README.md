
# Générateur et solveur de labyrinthes

Ce projet est un programme en C qui génère un labyrinthe de taille N×M (grille 2D allouée dynamiquement) avec un parcours en profondeur (DFS), trouve le chemin de l'entrée à la sortie, puis exporte le résultat dans un fichier HTML ou XML que l'on ouvre dans un navigateur.

- [Générateur et solveur de labyrinthes](#générateur-et-solveur-de-labyrinthes)
  - [Installation](#installation)
    - [Prérequis](#prérequis)
    - [Clonage du dépôt](#clonage-du-dépôt)
  - [Exécution](#exécution)
  - [Arguments](#arguments)
  - [Commandes make](#commandes-make)
  - [Fonctionnement](#fonctionnement)
  - [Organisation du dépôt](#organisation-du-dépôt)
  - [Aperçu](#aperçu)
  - [Auteurs](#auteurs)
  - [Liens utiles](#liens-utiles)

## Installation

### Prérequis

Ce projet nécessite :

- un compilateur C (gcc) et make pour compiler le programme ;
- un navigateur web pour afficher le labyrinthe.

### Clonage du dépôt

Cloner le dépôt à l'aide de :

```bash
git clone https://git@github.com:Johan-abdallah-017/labyrinthe.git
```

Ou :

```bash
git clone git@github.com:Johan-abdallah-017/labyrinthe.git
```

Puis se placer dans le dossier du projet :

```bash
cd labyrinthe
```

## Exécution

Le programme se compile avec gcc, puis se lance avec `./maze N M [fichier]`. Sans nom de fichier, le résultat est écrit dans `labyrinthe.html` :

```console
$ gcc -std=c99 -Wall -Wextra -Iinclude src/*.c -o maze
$ ./maze 15 25
Solution de longueur 47.
Fichier écrit : labyrinthe.html
$ echo $?
0
```

Le labyrinthe est différent à chaque lancement, donc la longueur de la solution change. Il suffit ensuite d'ouvrir `labyrinthe.html` dans un navigateur.

Le format de sortie dépend de l'extension du fichier donné en dernier argument : `.xml` écrit un fichier XML, toute autre extension écrit une page HTML.

```console
$ ./maze 10 10 mon_labyrinthe.xml
Solution de longueur 31.
Fichier écrit : mon_labyrinthe.xml
```

Des arguments invalides affichent une erreur et le programme quitte avec le code 1 :

```console
$ ./maze 0 5
Erreur : N et M doivent être entre 1 et 500 (ou mémoire insuffisante).
$ echo $?
1
```

Sans les deux tailles, le programme affiche son mode d'emploi :

```console
$ ./maze 10
Usage : ./maze N M [fichier.html|fichier.xml]
N : nombre de lignes, M : nombre de colonnes
```

## Arguments

| Argument | Description | Valeur par défaut |
|---|---|---|
| `N` | nombre de lignes du labyrinthe, entier entre 1 et 500 | obligatoire |
| `M` | nombre de colonnes, entier entre 1 et 500 | obligatoire |
| `fichier` | fichier de sortie : `.xml` pour un export XML, toute autre extension pour du HTML | `labyrinthe.html` |

## Commandes make

| Commande | Description |
|---|---|
| `make` | compile le programme labyrinthe |
| `make run` | compile, puis lance `./maze 15 25 labyrinthe.html` |
| `make valgrind` | lance le programme sous Valgrind sur un labyrinthe 15×25 et échoue si une erreur est détectée |
| `make clean` | supprime `build/`, l'exécutable et les fichiers `.html` et `.xml` du dossier |

## Fonctionnement

Le programme enchaîne quatre étapes :

1. **Création :** allocation dynamique de la grille N×M, avec tous les murs présents (`maze_create`).
2. **Génération :** un parcours en profondeur (DFS) abat des murs pour former un labyrinthe parfait, où deux cellules sont reliées par un seul chemin (`maze_generate`).
3. **Résolution :** un second DFS cherche le chemin de l'entrée (en haut à gauche) à la sortie (en bas à droite) (`maze_solve`).
4. **Export :** écriture du labyrinthe et de sa solution dans un fichier HTML ou XML (`maze_export_html`, `maze_export_xml`).

## Organisation du dépôt

```text
include/maze.h    structures Cell, Point, Maze et prototypes communs
src/maze.c        allocation et libération de la grille
src/generator.c   génération du labyrinthe (DFS)
src/solver.c      résolution du labyrinthe (DFS)
src/export.c      export HTML et XML
src/main.c        lecture des arguments et enchaînement des étapes
Makefile          compilation et tests (make, make run, make valgrind, make clean)
README.md         ce fichier
```

## Aperçu

Labyrinthe 15×25 et son chemin solution

## Auteurs

| Nom | N° étudiant | Rôle |
|---|---|---|
| ABDALLAH Johan | 46008158 | Coordinateur |
| SHUM-HUNG RAKOTOMANDIMBY Ludovic | 46007322 | Producteur |
| ABDOUL HALECK Faïssa | 46008873 | Éditeur |
| BROCHARD-VIMBOULY Antoine | 42008983 | Distributeur |

## Liens utiles

- [Algorithme de parcours en profondeur](https://fr.wikipedia.org/wiki/Algorithme_de_parcours_en_profondeur)
- [Documentation de GCC](https://gcc.gnu.org/onlinedocs/)
