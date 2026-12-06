/**
 * @file save.c
 * @brief Sauvegarde / chargement texte d'une partie, avec validation complete.
 *
 * Format :
 *   SNOOPY_SAVE 1
 *   level <n>            (1..nbNiveaux)
 *   lives <n>
 *   score <n>
 *   remaining_ms <n>
 *   snoopy <r> <c> <facing>
 *   balls <k>
 *   ball <r> <c> <dr> <dc>      (k lignes)
 *   vanish <visible> <acc_ms>
 *   board
 *   <10 lignes de 20 caracteres : '0'..'6','9' ou 'A' (bloc pousse fige)>
 */
#include "save.h"
#include <stdio.h>
#include <string.h>

static void set_err(char *err, size_t n, const char *msg)
{
    if (err && n) snprintf(err, n, "%s", msg);
}

int save_game(const char *path, const Session *s)
{
    const GameState *g = &s->state;
    FILE *f = fopen(path, "w");
    int r, c, i;
    if (!f) return -1;
    fprintf(f, "%s %d\n", SAVE_MAGIC, SAVE_VERSION);
    fprintf(f, "level %d\n", s->level + 1);
    fprintf(f, "lives %d\n", s->lives);
    fprintf(f, "score %ld\n", s->score);
    fprintf(f, "remaining_ms %ld\n", g->remaining_ms);
    fprintf(f, "snoopy %d %d %d\n", g->snoopy_r, g->snoopy_c, g->facing);
    fprintf(f, "balls %d\n", g->ball_count);
    for (i = 0; i < g->ball_count; i++)
        fprintf(f, "ball %d %d %d %d\n", g->balls[i].r, g->balls[i].c, g->balls[i].dr, g->balls[i].dc);
    fprintf(f, "vanish %d %ld\n", g->vanish_visible, g->vanish_acc_ms);
    fprintf(f, "board\n");
    for (r = 0; r < LEVEL_ROWS; r++) {
        for (c = 0; c < LEVEL_COLS; c++) {
            unsigned char v = g->grid[r][c];
            fputc(v == CELL_PUSH_USED ? 'A' : (char)('0' + v), f);
        }
        fputc('\n', f);
    }
    if (fflush(f) != 0 || ferror(f)) { fclose(f); return -1; }
    return fclose(f) == 0 ? 0 : -1;
}

int load_game(const char *path, Session *out, int nlevels, char *err, size_t errsz)
{
    FILE *f = fopen(path, "r");
    Session s;
    GameState *g = &s.state;
    char word[32], line[128];
    int ver, lvl, i, r, c;

    if (!f) { set_err(err, errsz, "Fichier de sauvegarde introuvable."); return -1; }
    memset(&s, 0, sizeof s);

#define FAIL(m) do { fclose(f); set_err(err, errsz, m); return -1; } while (0)

    if (fscanf(f, "%31s %d", word, &ver) != 2 || strcmp(word, SAVE_MAGIC) != 0 || ver != SAVE_VERSION)
        FAIL("Ce fichier n'est pas une sauvegarde Snoopy valide.");
    if (fscanf(f, " level %d", &lvl) != 1 || lvl < 1 || lvl > nlevels)
        FAIL("Sauvegarde corrompue : niveau invalide.");
    s.level = lvl - 1;
    if (fscanf(f, " lives %d", &s.lives) != 1 || s.lives < 1 || s.lives > 99)
        FAIL("Sauvegarde corrompue : nombre de vies invalide.");
    if (fscanf(f, " score %ld", &s.score) != 1 || s.score < 0)
        FAIL("Sauvegarde corrompue : score invalide.");
    if (fscanf(f, " remaining_ms %ld", &g->remaining_ms) != 1
        || g->remaining_ms <= 0 || g->remaining_ms > LEVEL_TIME_MS)
        FAIL("Sauvegarde corrompue : temps restant invalide.");
    if (fscanf(f, " snoopy %d %d %d", &g->snoopy_r, &g->snoopy_c, &g->facing) != 3
        || !(g->snoopy_r >= 0 && g->snoopy_r < LEVEL_ROWS && g->snoopy_c >= 0 && g->snoopy_c < LEVEL_COLS)
        || g->facing < 0 || g->facing > 3)
        FAIL("Sauvegarde corrompue : position de Snoopy invalide.");
    if (fscanf(f, " balls %d", &g->ball_count) != 1 || g->ball_count < 0 || g->ball_count > MAX_BALLS)
        FAIL("Sauvegarde corrompue : nombre de balles invalide.");
    for (i = 0; i < g->ball_count; i++) {
        Ball *b = &g->balls[i];
        if (fscanf(f, " ball %d %d %d %d", &b->r, &b->c, &b->dr, &b->dc) != 4
            || !(b->r >= 0 && b->r < LEVEL_ROWS && b->c >= 0 && b->c < LEVEL_COLS)
            || (b->dr != 1 && b->dr != -1) || (b->dc != 1 && b->dc != -1))
            FAIL("Sauvegarde corrompue : balle invalide.");
    }
    if (fscanf(f, " vanish %d %ld", &g->vanish_visible, &g->vanish_acc_ms) != 2
        || (g->vanish_visible != 0 && g->vanish_visible != 1)
        || g->vanish_acc_ms < 0 || g->vanish_acc_ms > VANISH_PERIOD_MS)
        FAIL("Sauvegarde corrompue : blocs disparition invalides.");
    if (fscanf(f, " %31s", word) != 1 || strcmp(word, "board") != 0)
        FAIL("Sauvegarde corrompue : plateau absent.");

    for (r = 0; r < LEVEL_ROWS; r++) {
        if (fscanf(f, " %127s", line) != 1 || (int)strlen(line) != LEVEL_COLS)
            FAIL("Sauvegarde corrompue : plateau incomplet.");
        for (c = 0; c < LEVEL_COLS; c++) {
            char ch = line[c];
            if (ch == 'A') g->grid[r][c] = CELL_PUSH_USED;
            else if (ch >= '0' && ch <= '6') g->grid[r][c] = (unsigned char)(ch - '0');
            else if (ch == '9') { g->grid[r][c] = CELL_BIRD; g->birds_left++; }
            else FAIL("Sauvegarde corrompue : caractere de plateau invalide.");
        }
    }
    fclose(f);
#undef FAIL

    if (g->birds_left < 1 || g->birds_left > NB_BIRDS) { set_err(err, errsz, "Sauvegarde corrompue : nombre d'oiseaux invalide."); return -1; }
    {
        unsigned char under = g->grid[g->snoopy_r][g->snoopy_c];
        if (under != CELL_EMPTY && under != CELL_VANISH) { set_err(err, errsz, "Sauvegarde corrompue : Snoopy dans un bloc."); return -1; }
    }
    g->ball_acc_ms = 0;
    *out = s;
    return 0;
}
