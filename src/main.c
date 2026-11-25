#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "maze.h"

static void usage(const char *prog)
{
    fprintf(stderr, "Usage : %s N M [fichier.html]\n"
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

    Maze *m = maze_create(mcols, n);
    if (m == NULL) {
        fprintf(stderr, "Erreur : taille invalide ou mémoire insuffisante.\n");
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));                 // un labyrinthe différent à chaque lancement
    maze_generate(m);
    maze_set_entry_exit(m);                          // choix de l'entrée et de la sortie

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