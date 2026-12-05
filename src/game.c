/**
 * @file game.c
 * @brief Regles du jeu : deplacements, blocs, balles, temps. Aucune entree/sortie.
 */
#include "game.h"

/* Vecteurs de deplacement indexes par Direction. */
static const int DR[4] = { -1, 1, 0, 0 };
static const int DC[4] = { 0, 0, -1, 1 };

int game_in_bounds(int r, int c)
{
    return r >= 0 && r < LEVEL_ROWS && c >= 0 && c < LEVEL_COLS;
}

int game_cell_is_obstacle(const GameState *g, int r, int c)
{
    switch (g->grid[r][c]) {
        case CELL_EMPTY:
        case CELL_BIRD:
            return 0;
        case CELL_VANISH:
            return g->vanish_visible;       /* traversable quand il a disparu */
        default:
            return 1;
    }
}

/**
 * Fait glisser le bloc situe en (r,c) dans la direction d jusqu'a l'obstacle
 * (bord du plateau ou case non vide). Le bloc doit pouvoir faire au moins un pas.
 */
static void slide_block(GameState *g, int r, int c, Direction d)
{
    unsigned char type = g->grid[r][c];
    int nr = r + DR[d], nc = c + DC[d];
    g->grid[r][c] = CELL_EMPTY;
    while (game_in_bounds(nr, nc) && g->grid[nr][nc] == CELL_EMPTY
           && !(nr == g->snoopy_r && nc == g->snoopy_c)) {
        r = nr; c = nc;
        nr += DR[d]; nc += DC[d];
    }
    g->grid[r][c] = type;
}

MoveResult game_move_snoopy(GameState *g, Direction d)
{
    int nr = g->snoopy_r + DR[d];
    int nc = g->snoopy_c + DC[d];
    int br, bc;
    MoveResult res = MOVE_OK;

    g->facing = (int)d;                         /* Snoopy se tourne, meme si bloque */
    if (!game_in_bounds(nr, nc)) return MOVE_BLOCKED;

    switch (g->grid[nr][nc]) {
    case CELL_EMPTY:
        break;
    case CELL_BIRD:
        g->grid[nr][nc] = CELL_EMPTY;
        g->birds_left--;
        res = MOVE_BIRD;
        break;
    case CELL_TRAP:
        return MOVE_DEAD;                       /* "tue instantanement si on le touche" */
    case CELL_VANISH:
        if (g->vanish_visible) return MOVE_BLOCKED;
        break;                                   /* disparu : on peut passer */
    case CELL_PUSH:                              /* pousse d'UNE case a la fois (repoussable) */
        br = nr + DR[d]; bc = nc + DC[d];
        if (!game_in_bounds(br, bc) || g->grid[br][bc] != CELL_EMPTY) return MOVE_BLOCKED;
        g->grid[br][bc] = CELL_PUSH;            /* le bloc reste poussable case par case */
        g->grid[nr][nc] = CELL_EMPTY;
        res = MOVE_PUSHED;
        break;
    case CELL_SLIDER:                            /* glisse jusqu'a l'obstacle */
        br = nr + DR[d]; bc = nc + DC[d];
        if (!game_in_bounds(br, bc) || g->grid[br][bc] != CELL_EMPTY) return MOVE_BLOCKED;
        slide_block(g, nr, nc, d);
        res = MOVE_PUSHED;
        break;
    default:                                     /* cassable, invincible, bloc fixe */
        return MOVE_BLOCKED;
    }
    g->snoopy_r = nr;
    g->snoopy_c = nc;
    return res;
}

int game_break_block(GameState *g)
{
    int nr = g->snoopy_r + DR[g->facing];
    int nc = g->snoopy_c + DC[g->facing];
    if (!game_in_bounds(nr, nc) || g->grid[nr][nc] != CELL_BREAKABLE) return 0;
    g->grid[nr][nc] = CELL_EMPTY;               /* aucun objet libere (CDC) */
    return 1;
}

void game_step_balls(GameState *g)
{
    int i;
    for (i = 0; i < g->ball_count; i++) {
        Ball *b = &g->balls[i];
        /* rebond UNIQUEMENT sur les bords ; la balle traverse tous les blocs */
        if (b->r + b->dr < 0 || b->r + b->dr >= LEVEL_ROWS) b->dr = -b->dr;
        if (b->c + b->dc < 0 || b->c + b->dc >= LEVEL_COLS) b->dc = -b->dc;
        b->r += b->dr;
        b->c += b->dc;
    }
}

int game_ball_hits_snoopy(const GameState *g)
{
    int i;
    for (i = 0; i < g->ball_count; i++)
        if (g->balls[i].r == g->snoopy_r && g->balls[i].c == g->snoopy_c) return 1;
    return 0;
}

TickStatus game_tick(GameState *g, long dt_ms, int *changed)
{
    int chg = 0;
    TickStatus st = TICK_OK;

    /* Chronometre */
    g->remaining_ms -= dt_ms;
    if (g->remaining_ms <= 0) { g->remaining_ms = 0; st = TICK_TIMEOUT; }

    /* Balles : vitesse fixe */
    g->ball_acc_ms += dt_ms;
    while (g->ball_acc_ms >= BALL_PERIOD_MS) {
        g->ball_acc_ms -= BALL_PERIOD_MS;
        game_step_balls(g);
        chg |= TICK_CHG_BALL;
        if (st == TICK_OK && game_ball_hits_snoopy(g)) st = TICK_BALL_HIT;
    }

    /* Blocs disparition / apparition */
    g->vanish_acc_ms += dt_ms;
    if (g->vanish_acc_ms >= VANISH_PERIOD_MS) {
        if (!g->vanish_visible && g->grid[g->snoopy_r][g->snoopy_c] == CELL_VANISH) {
            /* Snoopy se tient sur la case : le bloc attend qu'il parte. */
            g->vanish_acc_ms = VANISH_PERIOD_MS;
        } else {
            g->vanish_acc_ms -= VANISH_PERIOD_MS;
            g->vanish_visible = !g->vanish_visible;
            chg |= TICK_CHG_VANISH;
        }
    }
    if (changed) *changed = chg;
    return st;
}

int game_is_won(const GameState *g)
{
    return g->birds_left == 0;
}

long game_level_score(const GameState *g)
{
    long secs = g->remaining_ms / 1000L;
    return secs * SCORE_PER_SECOND;
}

int game_remaining_seconds(const GameState *g)
{
    return (int)((g->remaining_ms + 999L) / 1000L);
}
