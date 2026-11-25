#include <stdlib.h>
#include "maze.h"

int maze_solve(Maze *m)
{
    const int dx[4] = {0, 1, 0, -1};
    const int dy[4] = {-1, 0, 1, 0};                         // N E S O

    int *stack = malloc((size_t)m->dimx * m->dimy * sizeof *stack);   // pile d'indices y * dimx + x
    if (!stack) return -1;

    for (int y = 0; y < m->dimy; y++)                        // remise à zéro avant de commencer
        for (int x = 0; x < m->dimx; x++) {
            m->grid[y][x].visited = 0;
            m->grid[y][x].on_path = false;
        }

    int top = 0;
    stack[top++] = m->entry_y * m->dimx + m->entry_x;        // on part de l'entrée
    m->grid[m->entry_y][m->entry_x].visited = 1;
    m->grid[m->entry_y][m->entry_x].on_path = true;

    while (top > 0) {
        int c  = stack[top - 1];                             // case en haut de la pile
        int cx = c % m->dimx;
        int cy = c / m->dimx;

        if (cx == m->exit_x && cy == m->exit_y)
            break;                                           // sortie trouvée

        bool moved = false;
        for (int d = 0; d < 4 && !moved; d++) {
            int nx = cx + dx[d];
            int ny = cy + dy[d];

            if (nx < 0 || nx >= m->dimx || ny < 0 || ny >= m->dimy) continue;   // hors grille
            if (m->grid[cy][cx].walls[d]) continue;          // mur : on ne passe pas
            if (m->grid[ny][nx].visited) continue;           // déjà visitée

            m->grid[ny][nx].visited = 1;
            m->grid[ny][nx].on_path = true;
            stack[top++] = ny * m->dimx + nx;                // on avance sur la nouvelle case
            moved = true;
        }
        if (!moved) {                                        // impasse : retour arrière
            m->grid[cy][cx].on_path = false;
            top--;
        }
    }

    int len = top;                                           // 0 si la pile s'est vidée : pas de chemin

    for (int y = 0; y < m->dimy; y++)                        // remettre visited à 0 (on_path est gardé pour l'export)
        for (int x = 0; x < m->dimx; x++)
            m->grid[y][x].visited = 0;

    free(stack);
    return len > 0 ? len : -1;
}