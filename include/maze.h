#ifndef MAZE_H
#define MAZE_H

/* Index des murs dans le tableau walls */
#define NORD  0
#define EST   1
#define SUD   2
#define OUEST 3

typedef struct {
    int x, y;        /* coordonnees de la case */
    int visited;     /* 0 = non visitee, 1 = visitee */
    int walls[4];    /* 1 = mur (Vrai), 0 = paas de mur (Faux) */
} Cell;

typedef struct {
    int dimx, dimy;  /* DIMX colonnes, DIMY lignes */
    Cell **grid;     /* grid[y][x] */
    int entry_x, entry_y;
    int exit_x, exit_y;
} Maze;

/* maze.c : memoire */
Maze *maze_create(int dimx, int dimy);  /* NULL en cas d'erreur */
void  maze_free(Maze *m);

/* generator.c : generation */
void  maze_generate(Maze *m);           /* labyrinthe parfait depuis (0,0) */
void  maze_set_entry_exit(Maze *m);     /* choix de l'entree et de la sortie */

#endif