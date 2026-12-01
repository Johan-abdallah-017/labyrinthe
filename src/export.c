#include <stdio.h>
#include "maze.h"

#define CELL     30   /* cote d'une case en unites SVG */
#define MARGIN   15   /* marge autour du labyrinthe */
#define TRACE_W  10   /* epaisseur du trait du chemin */

/* Direction -> deplacement (meme ordre que NORD, EST, SUD, OUEST) */
static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

/* Coordonnee SVG du centre de la case i (en x ou en y) */
#define CENTRE(i) (MARGIN + (i) * CELL + CELL / 2)

/* Nombre de cases marquees comme faisant partie du chemin */
static int count_path(const Maze *m)
{
    int x, y, n = 0;

    for (y = 0; y < m->dimy; y++)
        for (x = 0; x < m->dimx; x++)
            if (m->grid[y][x].on_path)
                n++;
    return n;
}

/* Trace le chemin sous forme d'une ligne continue : on part de l'entree
   et on avance de case en case sur les cases on_path, sans reculer. */
static void write_trace(FILE *f, const Maze *m, int len)
{
    int x = m->entry_x, y = m->entry_y;
    int px = -1, py = -1;               /* case d'ou l'on vient */
    int steps = 0, d, nx, ny, moved;
    double duree = len * 0.04;          /* duree de l'animation (secondes) */

    if (duree < 1.0) duree = 1.0;
    if (duree > 6.0) duree = 6.0;

    fprintf(f, "<g id=\"solution\">\n"
               "<polyline id=\"trace\" class=\"trace anime\" pathLength=\"1\" "
               "style=\"animation-duration:%.1fs\" stroke-width=\"%d\" points=\"",
            duree, TRACE_W);

    for (;;) {
        fprintf(f, "%d,%d ", CENTRE(x), CENTRE(y));
        if (x == m->exit_x && y == m->exit_y)
            break;
        if (++steps > m->dimx * m->dimy)     /* securite anti-boucle */
            break;

        moved = 0;
        for (d = 0; d < 4 && !moved; d++) {
            nx = x + DX[d];
            ny = y + DY[d];
            if (nx < 0 || nx >= m->dimx || ny < 0 || ny >= m->dimy)
                continue;
            if (m->grid[y][x].walls[d] || !m->grid[ny][nx].on_path)
                continue;
            if (nx == px && ny == py)
                continue;
            px = x; py = y;
            x = nx; y = ny;
            moved = 1;
        }
        if (!moved)
            break;
    }
    fprintf(f, "\"/>\n</g>\n");
}

/* Pastille coloree avec une lettre (E = entree, S = sortie) */
static void write_marker(FILE *f, int x, int y, const char *classe, const char *lettre)
{
    fprintf(f, "<circle class=\"%s\" cx=\"%d\" cy=\"%d\" r=\"%d\"/>\n"
               "<text class=\"lettre\" x=\"%d\" y=\"%d\">%s</text>\n",
            classe, CENTRE(x), CENTRE(y), CELL * 2 / 5,
            CENTRE(x), CENTRE(y), lettre);
}

int maze_export_html(const Maze *m, const char *filename)
{
    FILE *f;
    int x, y, x0, y0, w, h, len;

    if (m == NULL || filename == NULL)
        return -1;
    f = fopen(filename, "w");
    if (f == NULL)
        return -1;

    len = count_path(m);
    w = m->dimx * CELL + 2 * MARGIN;
    h = m->dimy * CELL + 2 * MARGIN;

    /* --- En-tete et style (texte fixe : fputs, donc pas de souci avec %) --- */
    fputs("<!DOCTYPE html>\n<html lang=\"fr\">\n<head>\n"
          "<meta charset=\"UTF-8\">\n"
          "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n", f);
    fprintf(f, "<title>Labyrinthe %d x %d</title>\n", m->dimy, m->dimx);
    fputs("<style>\n"
          ":root { --mur:#1f2a44; --chemin:#ff7a18; --entree:#2e9e5b; --sortie:#d64545; }\n"
          "* { box-sizing: border-box; }\n"
          "body { margin:0; min-height:100vh; padding:28px 12px;\n"
          "  display:flex; flex-direction:column; align-items:center;\n"
          "  font-family:'Segoe UI',system-ui,sans-serif; color:var(--mur);\n"
          "  background:linear-gradient(135deg,#e6ecf9,#f5eefc); }\n"
          "h1 { margin:0 0 4px; font-size:1.9rem; }\n"
          ".info { margin:0 0 18px; color:#5a6580; }\n"
          ".barre { display:flex; flex-wrap:wrap; gap:14px; align-items:center;\n"
          "  justify-content:center; margin-bottom:18px; }\n"
          "button { border:0; border-radius:999px; padding:9px 18px; cursor:pointer;\n"
          "  font-size:.95rem; color:#fff; background:var(--mur); }\n"
          "button:hover { background:#34456f; }\n"
          "label { cursor:pointer; user-select:none; }\n"
          ".carte { background:#fff; border-radius:18px; padding:14px;\n"
          "  width:fit-content; max-width:96vw;\n"
          "  box-shadow:0 12px 34px rgba(31,42,68,.18); }\n"
          "svg { display:block; max-width:100%; height:auto; }\n"
          ".mur { fill:none; stroke:var(--mur); stroke-width:3;\n"
          "  stroke-linecap:round; stroke-linejoin:round; }\n"
          ".trace { fill:none; stroke:var(--chemin); stroke-linecap:round;\n"
          "  stroke-linejoin:round; stroke-dasharray:1; stroke-dashoffset:0; }\n"
          ".trace.anime { animation-name:dessin; animation-timing-function:ease-in-out;\n"
          "  animation-fill-mode:forwards; }\n"
          "@keyframes dessin { from { stroke-dashoffset:1; } to { stroke-dashoffset:0; } }\n"
          ".entree { fill:var(--entree); }\n"
          ".sortie { fill:var(--sortie); }\n"
          ".lettre { fill:#fff; font:bold 14px 'Segoe UI',sans-serif;\n"
          "  text-anchor:middle; dominant-baseline:central; }\n"
          ".legende { margin-top:16px; display:flex; gap:18px; flex-wrap:wrap;\n"
          "  justify-content:center; color:#5a6580; font-size:.92rem; }\n"
          ".pt { display:inline-block; width:12px; height:12px; border-radius:50%;\n"
          "  margin-right:6px; vertical-align:middle; }\n"
          "</style>\n</head>\n<body>\n", f);

    /* --- Titre, informations, boutons --- */
    fprintf(f, "<h1>Labyrinthe</h1>\n<p class=\"info\">%d lignes &times; %d colonnes",
            m->dimy, m->dimx);
    if (len > 0)
        fprintf(f, " &mdash; chemin de %d cases", len);
    else
        fputs(" &mdash; aucune solution trouvée", f);
    fputs("</p>\n"
          "<div class=\"barre\">\n"
          "<label><input type=\"checkbox\" id=\"sol\" checked> Afficher la solution</label>\n"
          "<button id=\"rejouer\" type=\"button\">Rejouer l'animation</button>\n"
          "</div>\n<div class=\"carte\">\n", f);

    /* --- Dessin SVG --- */
    fprintf(f, "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %d %d\" "
               "width=\"%d\" height=\"%d\">\n", w, h, w, h);

    if (len > 0)
        write_trace(f, m, len);

    /* Murs : NORD et OUEST de chaque case, SUD et EST seulement sur le bord
       (les autres sont deja dessines par la case voisine) */
    fputs("<path class=\"mur\" d=\"\n", f);
    for (y = 0; y < m->dimy; y++) {
        for (x = 0; x < m->dimx; x++) {
            x0 = MARGIN + x * CELL;
            y0 = MARGIN + y * CELL;
            if (m->grid[y][x].walls[NORD])
                fprintf(f, "M%d %dh%d ", x0, y0, CELL);
            if (m->grid[y][x].walls[OUEST])
                fprintf(f, "M%d %dv%d ", x0, y0, CELL);
            if (y == m->dimy - 1 && m->grid[y][x].walls[SUD])
                fprintf(f, "M%d %dh%d ", x0, y0 + CELL, CELL);
            if (x == m->dimx - 1 && m->grid[y][x].walls[EST])
                fprintf(f, "M%d %dv%d ", x0 + CELL, y0, CELL);
        }
        fputs("\n", f);
    }
    fputs("\"/>\n", f);

    write_marker(f, m->entry_x, m->entry_y, "entree", "E");
    write_marker(f, m->exit_x, m->exit_y, "sortie", "S");
    fputs("</svg>\n</div>\n", f);

    /* --- Legende et script --- */
    fputs("<div class=\"legende\">\n"
          "<span><i class=\"pt\" style=\"background:var(--entree)\"></i>Entrée</span>\n"
          "<span><i class=\"pt\" style=\"background:var(--sortie)\"></i>Sortie</span>\n"
          "<span><i class=\"pt\" style=\"background:var(--chemin)\"></i>Chemin solution</span>\n"
          "</div>\n"
          "<script>\n"
          "var sol = document.getElementById('sol');\n"
          "var groupe = document.getElementById('solution');\n"
          "var trace = document.getElementById('trace');\n"
          "sol.addEventListener('change', function () {\n"
          "  if (groupe) groupe.style.display = this.checked ? '' : 'none';\n"
          "});\n"
          "document.getElementById('rejouer').addEventListener('click', function () {\n"
          "  if (!trace) return;\n"
          "  sol.checked = true;\n"
          "  groupe.style.display = '';\n"
          "  trace.classList.remove('anime');\n"
          "  void trace.getBoundingClientRect();\n"
          "  trace.classList.add('anime');\n"
          "});\n"
          "</script>\n</body>\n</html>\n", f);

    if (ferror(f)) {
        fclose(f);
        return -1;
    }
    return fclose(f) == 0 ? 0 : -1;
}

int maze_export_xml(const Maze *m, const char *filename)
{
    FILE *f;
    int x, y;

    if (m == NULL || filename == NULL)
        return -1;
    f = fopen(filename, "w");
    if (f == NULL)
        return -1;

    fprintf(f, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    fprintf(f, "<labyrinthe lignes=\"%d\" colonnes=\"%d\">\n", m->dimy, m->dimx);
    fprintf(f, "  <entree x=\"%d\" y=\"%d\"/>\n", m->entry_x, m->entry_y);
    fprintf(f, "  <sortie x=\"%d\" y=\"%d\"/>\n", m->exit_x, m->exit_y);
    for (y = 0; y < m->dimy; y++)
        for (x = 0; x < m->dimx; x++) {
            const Cell *c = &m->grid[y][x];
            fprintf(f, "  <case x=\"%d\" y=\"%d\" nord=\"%d\" est=\"%d\" "
                       "sud=\"%d\" ouest=\"%d\" chemin=\"%d\"/>\n",
                    x, y, c->walls[NORD], c->walls[EST],
                    c->walls[SUD], c->walls[OUEST], c->on_path ? 1 : 0);
        }
    fprintf(f, "</labyrinthe>\n");

    if (ferror(f)) {
        fclose(f);
        return -1;
    }
    return fclose(f) == 0 ? 0 : -1;
}
