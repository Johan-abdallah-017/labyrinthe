#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "maze.h"

#define TAILLE_MAX 500

/* Renvoie la taille lue, ou -1 si le texte n'est pas un entier valide */
static int lire_taille(const char *s)
{
    char *fin;
    long v = strtol(s, &fin, 10);

    if (fin == s || *fin != '\0' || v < 1 || v > TAILLE_MAX)
        return -1;
    return (int)v;
}

static void usage(const char *prog)
{
    fprintf(stderr, "Usage : %s N M [fichier.html|fichier.xml]\n"
                    "  N : nombre de lignes, M : nombre de colonnes\n",
            prog);
}

int main(int argc, char *argv[])
{
    if (argc < 3 || argc > 4) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    int n = lire_taille(argv[1]);
    int mcols = lire_taille(argv[2]);
    const char *out = (argc > 3) ? argv[3] : "labyrinthe.html";

    Maze *m = maze_create(mcols, n);
    if (m == NULL) {
        fprintf(stderr, "Erreur : N et M doivent être entre 1 et %d (ou mémoire insuffisante).\n", TAILLE_MAX);
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));                 // un labyrinthe différent à chaque lancement
    if (maze_generate(m) != 0) {
        fprintf(stderr, "Erreur : mémoire insuffisante.\n");
        maze_free(m);
        return EXIT_FAILURE;
    }

    int len = maze_solve(m);
    if (len < 0)
        fprintf(stderr, "Attention : aucune solution trouvée.\n");
    else
        printf("Solution de longueur %d.\n", len);

    const char *ext = strrchr(out, '.');
    int err = (ext != NULL && strcmp(ext, ".xml") == 0)
              ? maze_export_xml(m, out)
              : maze_export_html(m, out);
    if (err != 0) {
        fprintf(stderr, "Erreur : impossible d'écrire %s.\n", out);
        maze_free(m);
        return EXIT_FAILURE;
    }
    printf("Fichier écrit : %s\n", out);

    maze_free(m);
    return EXIT_SUCCESS;
}