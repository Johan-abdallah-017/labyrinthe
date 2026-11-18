#include <stdlib.h>
#include "maze.h"

/* Deplacement associe a chaque direction : NORD, EST, SUD, OUEST */
static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

void maze_set_entry_exit(Maze *m)
{
    m->entry_x = 0;                 /* entree en haut a gauche */
    m->entry_y = 0;
    m->exit_x = m->dimx - 1;        /* sortie en bas a droite */
    m->exit_y = m->dimy - 1;
}

/* ParcoursAbattre(x, y) : parcours en profondeur recursif */
static void parcours_abattre(Maze *m, int x, int y)
{
    int d, n, nx, ny;
    int libres[4];

    m->grid[y][x].visited = 1;

    while (1) {
        /* voisines non visitees (attention aux bords) */
        n = 0;
        for (d = 0; d < 4; d++) {
            nx = x + DX[d];
            ny = y + DY[d];
            if (nx >= 0 && nx < m->dimx && ny >= 0 && ny < m->dimy
                && m->grid[ny][nx].visited == 0)
                libres[n++] = d;
        }
        if (n == 0)                 /* toutes visitees : fin */
            return;

        d = libres[rand() % n];     /* choix aleatoire */
        nx = x + DX[d];
        ny = y + DY[d];
        m->grid[y][x].walls[d] = 0;               /* abattre le mur */
        m->grid[ny][nx].walls[(d + 2) % 4] = 0;   /* et le mur oppose */
        parcours_abattre(m, nx, ny);
    }
}

void maze_generate(Maze *m)
{
    parcours_abattre(m, 0, 0);
}