#ifndef MAZE_H
#define MAZE_H

#include <stdbool.h>

/* Index des murs dans le tableau walls */
#define NORD  0
#define EST   1
#define SUD   2
#define OUEST 3

typedef struct {
    int x, y;        /* coordonnees de la case */
    int visited;     /* 0 = non visitee, 1 = visitee */
    int walls[4];    /* 1 = mur, 0 = passage */
    bool on_path;    /* vrai si la case fait partie du chemin solution */
} Cell;

typedef struct {
    int dimx, dimy;  /* nombre de colonnes et de lignes */
    Cell **grid;     /* grid[y][x] */
    int entry_x, entry_y;
    int exit_x, exit_y;
} Maze;

/* maze.c : memoire */
Maze *maze_create(int dimx, int dimy);
void maze_free(Maze *m);

/* generator.c : generation */
int maze_generate(Maze *m);  /* 0 = succes, -1 = erreur */
void maze_set_entry_exit(Maze *m);

/* solver / export */
int maze_solve(Maze *m);
int maze_export_html(const Maze *m, const char *filename);
int maze_export_xml(const Maze *m, const char *filename);

#endif
