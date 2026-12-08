
#include "level.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char g_dir[MAX_PATH_LEN] = "levels";
static int  g_count = 0;

static void set_err(char *err, size_t n, const char *fmt, const char *a, int b)
{
    if (err && n) snprintf(err, n, fmt, a, b);
}

int level_parse_file(const char *path, GameState *out, char *err, size_t errsz)
{
    FILE *f;
    char line[256];
    int r, c, snoopy_n = 0;
    GameState g;

    memset(&g, 0, sizeof g);
    f = fopen(path, "r");
    if (!f) { set_err(err, errsz, "Impossible d'ouvrir '%s'%.0d", path, 0); return -1; }

    for (r = 0; r < LEVEL_ROWS; r++) {
        size_t len;
        if (!fgets(line, sizeof line, f)) {
            fclose(f);
            set_err(err, errsz, "'%s' : il manque la ligne %d", path, r + 1);
            return -1;
        }
        len = strlen(line);
        while (len > 0 && (line[len-1] == '\n' || line[len-1] == '\r')) line[--len] = '\0';
        if ((int)len != LEVEL_COLS) {
            fclose(f);
            set_err(err, errsz, "'%s' : la ligne %d n'a pas la bonne largeur", path, r + 1);
            return -1;
        }
        for (c = 0; c < LEVEL_COLS; c++) {
            int v = line[c] - '0';
            if (v < 0 || v > 9) {
                fclose(f);
                set_err(err, errsz, "'%s' : caractere invalide ligne %d", path, r + 1);
                return -1;
            }
            switch (v) {
            case CELL_SNOOPY:
                g.snoopy_r = r; g.snoopy_c = c; snoopy_n++;
                g.grid[r][c] = CELL_EMPTY;
                break;
            case CELL_BALL:
                if (g.ball_count >= MAX_BALLS) {
                    fclose(f);
                    set_err(err, errsz, "'%s' : trop de balles (ligne %d)", path, r + 1);
                    return -1;
                }
                g.balls[g.ball_count].r  = r;
                g.balls[g.ball_count].c  = c;
                /* direction initiale : vers le centre du plateau */
                g.balls[g.ball_count].dr = (r < LEVEL_ROWS / 2) ? 1 : -1;
                g.balls[g.ball_count].dc = (c < LEVEL_COLS / 2) ? 1 : -1;
                g.ball_count++;
                g.grid[r][c] = CELL_EMPTY;
                break;
            case CELL_BIRD:
                g.birds_left++;
                g.grid[r][c] = CELL_BIRD;
                break;
            default:
                g.grid[r][c] = (unsigned char)v;
            }
        }
    }
    fclose(f);
    if (snoopy_n != 1) { set_err(err, errsz, "'%s' : il faut exactement 1 Snoopy (7)%.0d", path, 0); return -1; }
    if (g.birds_left != NB_BIRDS) { set_err(err, errsz, "'%s' : il faut exactement 4 oiseaux (9)%.0d", path, 0); return -1; }

    g.facing         = DIR_DOWN;
    g.remaining_ms   = LEVEL_TIME_MS;
    g.ball_acc_ms    = 0;
    g.vanish_acc_ms  = 0;
    g.vanish_visible = 1;
    *out = g;
    return 0;
}

static int file_exists(const char *p)
{
    FILE *f = fopen(p, "r");
    if (f) fclose(f);
    return f != NULL;
}

static void level_path(char *dst, size_t n, int index)
{
    char name[32];
    snprintf(name, sizeof name, LEVEL_FILE_FMT, index + 1);
    snprintf(dst, n, "%s/%s", g_dir, name);
}

int level_init(char *err, size_t errsz)
{
    static const char *const CAND[] = { "levels", "../levels", "../../levels", "../share/snoopy/levels" };
    char path[MAX_PATH_LEN + 64];
    const char *env = getenv(LEVEL_DIR_ENV);
    size_t i;
    int n;

    g_count = 0;
    g_dir[0] = '\0';
    if (env && *env) {
        snprintf(g_dir, sizeof g_dir, "%s", env);
        level_path(path, sizeof path, 0);
        if (!file_exists(path)) g_dir[0] = '\0';
    }
    for (i = 0; !g_dir[0] && i < sizeof CAND / sizeof CAND[0]; i++) {
        snprintf(g_dir, sizeof g_dir, "%s", CAND[i]);
        level_path(path, sizeof path, 0);
        if (!file_exists(path)) g_dir[0] = '\0';
    }
    if (!g_dir[0]) {
        if (err && errsz)
            snprintf(err, errsz, "Dossier 'levels' introuvable (niveau1.txt absent). "
                     "Lancez le jeu depuis le dossier du projet ou definissez %s.", LEVEL_DIR_ENV);
        return 0;
    }
    for (n = 0; n < MAX_LEVELS; n++) {
        GameState tmp;
        level_path(path, sizeof path, n);
        if (!file_exists(path)) break;
        if (level_parse_file(path, &tmp, err, errsz) != 0) return 0;  /* niveau invalide */
        g_count++;
    }
    return g_count;
}

int level_count(void) { return g_count; }

int level_load(int index, GameState *out, char *err, size_t errsz)
{
    char path[MAX_PATH_LEN + 64];
    if (index < 0 || index >= g_count) {
        if (err && errsz) snprintf(err, errsz, "Niveau %d inexistant", index + 1);
        return -1;
    }
    level_path(path, sizeof path, index);
    return level_parse_file(path, out, err, errsz);
}

const char *level_dir(void) { return g_dir; }
