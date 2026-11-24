#include <stdlib.h>
#include "maze.h"

int maze_solve(Maze *m)
{
    const int dx[4] = {0, 1, 0, -1}, dy[4] = {-1, 0, 1, 0};   // N E S W 
    const int wall[4] = {NORD, EST, SUD, OUEST};

    Point *stack = malloc((size_t)m->dimx * m->dimy * sizeof *stack);
    if (!stack) return -1;

    int top = 0;
    stack[top++] = m->entry;
    m->grid[m->entry_y][m->entry_x].visited = true;
    m->grid[m->entry.y][m->entry.x].on_path = true;

    while (top > 0) {
        Point c = stack[top - 1];
        if (c.x == m->exit_x && c.y == m->exit_y)
            break;                                   // sortie trouvée 

        bool moved = false;
        for (int d = 0; d < 4 && !moved; d++) {
            int nx = c.x + dx[d], ny = c.y + dy[d];
            if (nx < 0 || nx >= m->width || ny < 0 || ny >= m->height) continue;
            if (m->grid[c.y][c.x].walls & wall[d]) continue;    // mur : on ne passe pas
            if (m->grid[ny][nx].visited) continue;

            m->grid[ny][nx].visited = true;
            m->grid[ny][nx].on_path = true;
            stack[top++] = (Point){nx, ny};
            moved = true;
        }
        if (!moved) {                                // impasse : retour arrière
            m->grid[c.y][c.x].on_path = false;
            top--;
        }
    }

    int len = top;                                   // 0 si la pile s'est vidée : pas de chemin

    for (int y = 0; y < m->height; y++)              // remettre visited à false
        for (int x = 0; x < m->width; x++)
            m->grid[y][x].visited = false;

    free(stack);
    return len > 0 ? len : -1;
}