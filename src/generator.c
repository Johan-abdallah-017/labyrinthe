#include <stdlib.h>
#include <stddef.h>
#include "maze.h"

/* Deplacement associe a chaque direction */
static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

void maze_set_entry_exit(Maze *m)
{
    if (m == NULL)
        return;

    m->entry_x = 0;
    m->entry_y = 0;
    m->exit_x = m->dimx - 1;
    m->exit_y = m->dimy - 1;
}

int maze_generate(Maze *m)
{
    size_t nb_cases;
    size_t *pile;
    size_t sommet = 0;
    int x, y, d, n, nx, ny;
    int libres[4];

    /* Verification des parametres */
    if (m == NULL || m->grid == NULL ||
        m->dimx <= 0 || m->dimy <= 0)
        return -1;

    /* Verification du calcul du nombre de cases */
    if ((size_t)m->dimx > (size_t)-1 / (size_t)m->dimy)
        return -1;

    nb_cases = (size_t)m->dimx * (size_t)m->dimy;

    /* Verification de la taille de la pile */
    if (nb_cases > (size_t)-1 / sizeof(size_t))
        return -1;

    /* Allocation dynamique de la pile */
    pile = malloc(nb_cases * sizeof(size_t));

    if (pile == NULL)
        return -1;

    /* Reinitialisation du labyrinthe */
    for (y = 0; y < m->dimy; y++) {
        if (m->grid[y] == NULL) {
            free(pile);
            return -1;
        }

        for (x = 0; x < m->dimx; x++) {
            m->grid[y][x].visited = 0;

            for (d = 0; d < 4; d++)
                m->grid[y][x].walls[d] = 1;

            m->grid[y][x].on_path = false;
        }
    }

    /* Depart en haut a gauche */
    m->grid[0][0].visited = 1;
    pile[sommet++] = 0;

    /* Parcours en profondeur iteratif */
    while (sommet > 0) {
        size_t position = pile[sommet - 1];

        x = (int)(position % (size_t)m->dimx);
        y = (int)(position / (size_t)m->dimx);

        n = 0;

        /* Recherche des voisines non visitees */
        for (d = 0; d < 4; d++) {
            nx = x + DX[d];
            ny = y + DY[d];

            if (nx >= 0 && nx < m->dimx &&
                ny >= 0 && ny < m->dimy &&
                m->grid[ny][nx].visited == 0) {
                libres[n++] = d;
            }
        }

        if (n > 0) {
            /* Choix aleatoire d'une voisine */
            d = libres[rand() % n];

            nx = x + DX[d];
            ny = y + DY[d];

            /* Ouverture des deux murs */
            m->grid[y][x].walls[d] = 0;
            m->grid[ny][nx].walls[(d + 2) % 4] = 0;

            /* Marquage et empilement */
            m->grid[ny][nx].visited = 1;

            pile[sommet++] =
                (size_t)ny * (size_t)m->dimx + (size_t)nx;
        }
        else {
            /* Impasse : retour en arriere */
            sommet--;
        }
    }

    /* Liberation de la pile */
    free(pile);

    return 0;
}
