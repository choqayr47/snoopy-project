/**
 * @file score.c
 * @brief Tableau des scores persistant : une ligne "nom score niveau" par entree.
 */
#include "score.h"
#include <stdio.h>
#include <string.h>

int score_load_from(const char *path, ScoreEntry tab[MAX_SCORES])
{
    FILE *f = fopen(path, "r");
    int n = 0;
    char name[64];
    long sc;
    int lv;
    if (!f) return 0;
    while (n < MAX_SCORES && fscanf(f, "%63s %ld %d", name, &sc, &lv) == 3) {
        memcpy(tab[n].name, name, MAX_NAME - 1);
        tab[n].name[MAX_NAME - 1] = '\0';
        tab[n].score = sc;
        tab[n].level = lv;
        n++;
    }
    fclose(f);
    return n;
}

int score_add_to(const char *path, const char *name, long score, int level)
{
    ScoreEntry tab[MAX_SCORES + 1];
    int n = score_load_from(path, tab), i, pos;
    FILE *f;
    ScoreEntry e;

    /* nom nettoye : pas d'espace (format "mot score niveau"), jamais vide */
    strncpy(e.name, (name && *name) ? name : "Anonyme", MAX_NAME - 1);
    e.name[MAX_NAME - 1] = '\0';
    for (i = 0; e.name[i]; i++) if (e.name[i] == ' ' || e.name[i] == '\t') e.name[i] = '_';
    e.score = score;
    e.level = level;

    /* insertion triee (a egalite, le plus ancien reste devant) */
    pos = n;
    for (i = 0; i < n; i++) if (score > tab[i].score) { pos = i; break; }
    for (i = n; i > pos; i--) tab[i] = tab[i-1];
    tab[pos] = e;
    if (n < MAX_SCORES) n++;

    f = fopen(path, "w");
    if (!f) return -1;
    for (i = 0; i < n; i++) fprintf(f, "%s %ld %d\n", tab[i].name, tab[i].score, tab[i].level);
    fclose(f);
    return 0;
}

int score_load(ScoreEntry tab[MAX_SCORES])               { return score_load_from(SCORE_FILE, tab); }
int score_add(const char *name, long score, int level)   { return score_add_to(SCORE_FILE, name, score, level); }
