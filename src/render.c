/**
 * @file render.c
 * @brief Affichage console. Pour changer les caracteres ou les couleurs, modifier
 *        les tables GLYPHS_UTF / GLYPHS_ASCII et COLORS ci-dessous.
 */
#include "render.h"
#include "console.h"
#include "game.h"
#include "password.h"
#include "level.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/* Index d'affichage : types de cases 0..10 puis Snoopy, balle, bloc "disparu". */
enum { G_SNOOPY = 11, G_BALL = 12, G_VANISH_HIDDEN = 13, G_COUNT = 14 };

/* Symboles Unicode (equivalents des caracteres ANSI du CDC) */
static const char *const GLYPHS_UTF[G_COUNT] = {
    " ",            /* 0 vide                  */
    "\xE2\x99\xA0", /* 1 cassable      (pique) */
    "\xE2\x86\x92", /* 2 fleche auto           */
    "\xE2\x99\xA3", /* 3 piege         (trefle)*/
    "\xE2\x98\xBC", /* 4 invincible            */
    "\xE2\x97\x99", /* 5 disparition           */
    "\xE2\x96\xAC", /* 6 poussable             */
    "?",            /* 7 (non affiche)         */
    "?",            /* 8 (non affiche)         */
    "\xE2\x99\xAB", /* 9 oiseau                */
    "\xE2\x96\xAC", /* 10 poussable fige       */
    "\xE2\x98\xBA", /* Snoopy                  */
    "\xE2\x99\x82", /* balle                   */
    "\xC2\xB7"      /* bloc disparu            */
};

/* Variante ASCII pure (terminaux sans Unicode) : option --ascii */
static const char *const GLYPHS_ASCII[G_COUNT] = {
    " ", "B", ">", "T", "#", "O", "=", "?", "?", "W", "=", "S", "o", "."
};

/* Couleurs ANSI (SGR) */
static const char *const COLORS[G_COUNT] = {
    "0", "36", "35", "1;31", "90", "32", "94", "0", "0", "1;93", "90", "1;97", "1;91", "90"
};

static const char *const *g_glyphs = GLYPHS_UTF;
static int g_ascii = 0;

void render_set_ascii(int ascii)
{
    g_ascii = ascii != 0;
    g_glyphs = g_ascii ? GLYPHS_ASCII : GLYPHS_UTF;
}

/* Ajoute du texte formate a un tampon borne. */
static void put(char *buf, size_t cap, size_t *len, const char *fmt, ...)
{
    va_list ap;
    int n;
    if (*len >= cap) return;
    va_start(ap, fmt);
    n = vsnprintf(buf + *len, cap - *len, fmt, ap);
    va_end(ap);
    if (n > 0) *len += ((size_t)n < cap - *len) ? (size_t)n : cap - *len - 1;
}

/* Index d'affichage de la case (r,c) : Snoopy > balle > decor. */
static int glyph_at(const GameState *g, int r, int c)
{
    int i;
    if (r == g->snoopy_r && c == g->snoopy_c) return G_SNOOPY;
    for (i = 0; i < g->ball_count; i++)
        if (g->balls[i].r == r && g->balls[i].c == c) return G_BALL;
    if (g->grid[r][c] == CELL_VANISH && !g->vanish_visible) return G_VANISH_HIDDEN;
    return g->grid[r][c];
}

void render_game(const Session *s, int paused, const char *message, int clear)
{
    static char buf[16384];
    size_t len = 0, cap = sizeof buf;
    const GameState *g = &s->state;
    int r, c, i, secs = game_remaining_seconds(g);
    int units_total = (int)(LEVEL_TIME_MS / TIME_UNIT_MS);
    int units_left  = (int)((g->remaining_ms + TIME_UNIT_MS - 1) / TIME_UNIT_MS);
    const char *bar_col = units_left * 3 > units_total * 2 ? "32" : (units_left * 3 > units_total ? "33" : "1;31");

    buf[0] = '\0';
    if (clear) put(buf, cap, &len, "\x1b[2J");
    put(buf, cap, &len, "\x1b[H");
    put(buf, cap, &len, " SNOOPY - Niveau %d/%d  (mot de passe : %s)\x1b[K\n",
        s->level + 1, level_count(), password_for_level(s->level));
    put(buf, cap, &len, " Vies : %d   Score : %ld   Oiseaux restants : %d/%d   Temps : %02d:%02d\x1b[K\n",
        s->lives, s->score, g->birds_left, NB_BIRDS, secs / 60, secs % 60);

    /* barre de temps : 1 case = 2 secondes */
    put(buf, cap, &len, " [\x1b[%sm", bar_col);
    for (i = 0; i < units_total; i++) {
        if (i == units_left) put(buf, cap, &len, "\x1b[0;90m");
        put(buf, cap, &len, "%s", i < units_left ? (g_ascii ? "#" : "\xE2\x96\x88") : (g_ascii ? "." : "\xE2\x96\x91"));
    }
    put(buf, cap, &len, "\x1b[0m]\x1b[K\n");

    /* plateau (chaque case = symbole + espace) */
    put(buf, cap, &len, " +");
    for (c = 0; c < LEVEL_COLS * 2; c++) put(buf, cap, &len, "-");
    put(buf, cap, &len, "+\x1b[K\n");
    for (r = 0; r < LEVEL_ROWS; r++) {
        put(buf, cap, &len, " |");
        for (c = 0; c < LEVEL_COLS; c++) {
            int gi = glyph_at(g, r, c);
            put(buf, cap, &len, "\x1b[%sm%s\x1b[0m ", COLORS[gi], g_glyphs[gi]);
        }
        put(buf, cap, &len, "|\x1b[K\n");
    }
    put(buf, cap, &len, " +");
    for (c = 0; c < LEVEL_COLS * 2; c++) put(buf, cap, &len, "-");
    put(buf, cap, &len, "+\x1b[K\n");

    put(buf, cap, &len, " Fleches ou Z/Q/X/D : deplacer   ESPACE : casser   P : pause\x1b[K\n");
    put(buf, cap, &len, " S : sauvegarder et quitter     M : retour au menu\x1b[K\n");
    if (message && *message)
        put(buf, cap, &len, " \x1b[1;97m%s\x1b[0m\x1b[K\n", message);
    else if (paused)
        put(buf, cap, &len, " \x1b[1;33m*** PAUSE *** (P pour reprendre)\x1b[0m\x1b[K\n");
    else
        put(buf, cap, &len, "\x1b[K\n");
    put(buf, cap, &len, "\x1b[J");
    console_write(buf);
}

void render_rules(void)
{
    console_clear();
    console_write(
        "==================== REGLES DU JEU ====================\n\n"
        " But : recuperer les 4 oiseaux aux 4 coins du niveau en moins de\n"
        " 120 secondes, sans etre touche par la balle ni par un bloc piege.\n\n"
        " Vous avez 3 vies. Temps ecoule, balle ou piege = 1 vie perdue et\n"
        " le niveau recommence. Plus de vie = GAME OVER.\n\n"
        " Score d'un niveau = temps restant (en secondes) x 100.\n"
        " Les scores s'additionnent d'un niveau a l'autre.\n\n"
        " TOUCHES :\n"
        "   Fleches (ou Z=haut Q=gauche X=bas D=droite) : deplacer Snoopy\n"
        "   ESPACE : casser le bloc cassable situe devant Snoopy\n"
        "   P : pause / reprise        S : sauvegarder (retour au menu)\n"
        "   M : retour au menu sans sauvegarder\n\n"
        " ELEMENTS :\n");
    {
        static char buf[1024];
        size_t len = 0, cap = sizeof buf;
        static const struct { int gi; const char *txt; } LEG[] = {
            { G_SNOOPY, "Snoopy (vous)" },
            { 9,  "Oiseau a recuperer" },
            { G_BALL, "Balle : diagonale, rebondit sur les bords, traverse tout, tue" },
            { 1,  "Bloc cassable (ESPACE)" },
            { 6,  "Bloc a pousser : d'une case a la fois" },
            { 2,  "Bloc fleche : glisse dans le sens de la poussee jusqu'a un obstacle" },
            { 3,  "Bloc piege : tue instantanement" },
            { 4,  "Bloc invincible : indestructible" },
            { 5,  "Bloc qui disparait / reapparait toutes les 3 s" }
        };
        size_t k;
        buf[0] = '\0';
        for (k = 0; k < sizeof LEG / sizeof LEG[0]; k++)
            put(buf, cap, &len, "   \x1b[%sm%s\x1b[0m  %s\n", COLORS[LEG[k].gi], g_glyphs[LEG[k].gi], LEG[k].txt);
        console_write(buf);
    }
    console_write("\n Appuyez sur une touche pour revenir au menu...\n");
}

void render_menu(void)
{
    console_clear();
    console_write(
        "\n"
        "      ============================================\n"
        "            SNOOPY  -  LA REVANCHE DE SNOOPY\n"
        "      ============================================\n\n"
        "        1. Regles du jeu\n"
        "        2. Nouvelle partie (niveau 1)\n"
        "        3. Charger une partie\n"
        "        4. Lancer un niveau avec son mot de passe\n"
        "        5. Scores\n"
        "        6. Quitter\n\n"
        "      Votre choix (1-6) : ");
}
