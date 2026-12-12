#include <stdlib.h>
#include <stdint.h>
#include "maze.h"

Maze *maze_create(int dimx, int dimy)
{
    int x, y, d;
    Maze *m;

    if (dimx <= 0 || dimy <= 0)
        return NULL;

    /* Verification de la taille des allocations */
    if ((size_t)dimy > SIZE_MAX / sizeof(Cell *))
        return NULL;

    if ((size_t)dimx > SIZE_MAX / sizeof(Cell))
        return NULL;

    m = malloc(sizeof(Maze));
    if (m == NULL)
        return NULL;

    m->dimx = dimx;
    m->dimy = dimy;
    m->entry_x = 0;
    m->entry_y = 0;
    m->exit_x = dimx - 1;
    m->exit_y = dimy - 1;

    m->grid = malloc((size_t)dimy * sizeof(Cell *));
    if (m->grid == NULL) {
        free(m);
        return NULL;
    }

    for (y = 0; y < dimy; y++) {
        m->grid[y] = malloc((size_t)dimx * sizeof(Cell));

        if (m->grid[y] == NULL) {
            while (y > 0)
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
                m->grid[y][x].walls[d] = 1;
        }
    }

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
