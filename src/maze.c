#include <stdlib.h>
#include "maze.h"

Maze *maze_create(int dimx, int dimy)
{
    int x, y, d;
    Maze *m;

    if (dimx <= 0 || dimy <= 0)
        return NULL;

    m = malloc(sizeof(Maze));
    if (m == NULL)
        return NULL;

    m->dimx = dimx;
    m->dimy = dimy;
    m->grid = malloc(dimy * sizeof(Cell *));
    if (m->grid == NULL) {
        free(m);
        return NULL;
    }

    for (y = 0; y < dimy; y++) {
        m->grid[y] = malloc(dimx * sizeof(Cell));
        if (m->grid[y] == NULL) {
            while (y > 0)               /* on libere les lignes deja allouees */
                free(m->grid[--y]);
            free(m->grid);
            free(m);
            return NULL;
        }
        for (x = 0; x < dimx; x++) {
            m->grid[y][x].x = x;
            m->grid[y][x].y = y;
            m->grid[y][x].visited = 0;
            m->grid[y][x].on_path = false;
            for (d = 0; d < 4; d++)
                m->grid[y][x].walls[d] = 1;    /* tous les murs au depart */
        }
    }

    maze_set_entry_exit(m);
    return m;
}

void maze_free(Maze *m)
{
    int y;

    if (m == NULL)
        return;
    for (y = 0; y < m->dimy; y++)
        free(m->grid[y]);
    free(m->grid);
    free(m);
}