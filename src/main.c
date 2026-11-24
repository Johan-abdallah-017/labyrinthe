#include <stdio.h>
#include <stdlib.h>
#include "maze.h"

static void usage(const char *prog)
{
    fprintf(stderr, "Usage : %s N M [fichier.html] [graine]\n"
                    "  N : nombre de lignes, M : nombre de colonnes\n",
            prog);
}

int main(int argc, char *argv[])
{
    if (argc < 3) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    int n = atoi(argv[1]);
    int mcols = atoi(argv[2]);
    const char *out = (argc > 3) ? argv[3] : "labyrinthe.html";
    unsigned int seed = (argc > 4) ? (unsigned int)strtoul(argv[4], NULL, 10) : 42u;

    Maze *m = maze_create(mcols, n);
    if (m == NULL) {
        fprintf(stderr, "Erreur : taille invalide ou mémoire insuffisante.\n");
        return EXIT_FAILURE;
    }

    maze_generate(m, seed);

    int len = maze_solve(m);
    if (len < 0)
        fprintf(stderr, "Attention : aucune solution trouvée.\n");
    else
        printf("Solution de longueur %d.\n", len);

    if (maze_export_html(m, out) != 0) {
        fprintf(stderr, "Erreur : impossible d'écrire %s.\n", out);
        maze_free(m);
        return EXIT_FAILURE;
    }
    printf("Fichier écrit : %s\n", out);

    maze_free(m);
    return EXIT_SUCCESS;
}
