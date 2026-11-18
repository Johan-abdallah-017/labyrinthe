#include <stdlib.h>
#include "maze.h"

int maze_solve(Maze *m)
{
    const int dx[4] = {0, 1, 0, -1}, dy[4] = {-1, 0, 1, 0};   /* N E S W */
    const int wall[4] = {WALL_N, WALL_E, WALL_S, WALL_W};

    Point *stack = malloc((size_t)m->width * m->height * sizeof *stack);
    if (!stack) return -1;

    int top = 0;
    stack[top++] = m->entry;
    m->cells[m->entry.y][m->entry.x].visited = true;
    m->cells[m->entry.y][m->entry.x].on_path = true;

    while (top > 0) {
        Point c = stack[top - 1];
        if (c.x == m->exit.x && c.y == m->exit.y)
            break;                                   /* sortie trouvée */

        bool moved = false;
        for (int d = 0; d < 4 && !moved; d++) {
            int nx = c.x + dx[d], ny = c.y + dy[d];
            if (nx < 0 || nx >= m->width || ny < 0 || ny >= m->height) continue;
            if (m->cells[c.y][c.x].walls & wall[d]) continue;    /* mur : on ne passe pas */
            if (m->cells[ny][nx].visited) continue;

            m->cells[ny][nx].visited = true;
            m->cells[ny][nx].on_path = true;
            stack[top++] = (Point){nx, ny};
            moved = true;
        }
        if (!moved) {                                /* impasse : retour arrière */
            m->cells[c.y][c.x].on_path = false;
            top--;
        }
    }

    int len = top;                                   /* 0 si la pile s'est vidée : pas de chemin */

    for (int y = 0; y < m->height; y++)              /* remettre visited à false */
        for (int x = 0; x < m->width; x++)
            m->cells[y][x].visited = false;

    free(stack);
    return len > 0 ? len : -1;
}