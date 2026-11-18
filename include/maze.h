#ifndef MAZE_H
#define MAZE_H

/*
 * maze.h : contrat commun entre les 4 membres du groupe.
 * Ne modifier ce fichier qu'après accord de tout le monde
 * (via une Pull Request relue par au moins une autre personne).
 */

#include <stdbool.h>

/* Murs d'une cellule : un bit par direction. */
#define WALL_N 0x1
#define WALL_E 0x2
#define WALL_S 0x4
#define WALL_W 0x8
#define WALL_ALL (WALL_N | WALL_E | WALL_S | WALL_W)

typedef struct {
    unsigned char walls; /* combinaison de WALL_* (bit à 1 = mur présent) */
    bool visited;        /* utilisé par la génération et par le solveur */
    bool on_path;        /* true si la cellule fait partie de la solution */
} Cell;

typedef struct {
    int x; /* colonne, 0 .. width-1 */
    int y; /* ligne,   0 .. height-1 */
} Point;

typedef struct {
    int width;      /* M : nombre de colonnes */
    int height;     /* N : nombre de lignes   */
    Cell **cells;   /* cells[y][x], allocation dynamique 2D */
    Point entry;
    Point exit;
} Maze;

/* ---- Producteur : maze.c / generator.c ------------------------------ */

/* Alloue un labyrinthe width x height, tous les murs présents.
 * Retourne NULL en cas d'erreur (taille invalide, malloc raté). */
Maze *maze_create(int width, int height);

/* Libère toute la mémoire du labyrinthe (accepte NULL). */
void maze_free(Maze *m);

/* Génère le labyrinthe (DFS) à partir de la graine donnée,
 * puis fixe m->entry et m->exit. Remet visited à false à la fin. */
void maze_generate(Maze *m, unsigned int seed);

/* ---- Coordinateur : solver.c ---------------------------------------- */

/* Cherche un chemin de m->entry à m->exit et marque on_path = true.
 * Retourne la longueur du chemin (en cellules), ou -1 si aucun chemin. */
int maze_solve(Maze *m);

/* ---- Éditeur : export.c --------------------------------------------- */

/* Écrit le labyrinthe (et la solution si elle existe) dans un fichier.
 * Retournent 0 si OK, -1 en cas d'erreur. */
int maze_export_html(const Maze *m, const char *filename);
int maze_export_xml(const Maze *m, const char *filename);

#endif /* MAZE_H */
