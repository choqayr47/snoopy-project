/**
 * @file play.c
 * @brief Boucle de jeu temps reel : entrees clavier, chrono, balles, perte de vie, pause, sauvegarde.
 */
#include "play.h"
#include "console.h"
#include "game.h"
#include "level.h"
#include "render.h"
#include "save.h"
#include <stdio.h>
#include <string.h>

/** Convertit une touche en direction. @return 1 si c'est une touche de deplacement. */
static int key_to_dir(int key, Direction *d)
{
    switch (key) {
        case KEY_UP:    case 'Z': *d = DIR_UP;    return 1;
        case KEY_DOWN:  case 'X': *d = DIR_DOWN;  return 1;
        case KEY_LEFT:  case 'Q': *d = DIR_LEFT;  return 1;
        case KEY_RIGHT: case 'D': *d = DIR_RIGHT; return 1;
        default: return 0;
    }
}

static void flush_keys(void)
{
    while (console_poll_key() != KEY_NONE) { /* vide */ }
}

/** Demande un nom de fichier et sauvegarde. @return 1 si sauvegarde reussie. */
static int do_save(const Session *s, char *msg, size_t msgsz)
{
    char name[MAX_PATH_LEN], path[MAX_PATH_LEN + 8];
    console_clear();
    if (console_read_line("\n Nom du fichier de sauvegarde (vide = annuler) : ", name, sizeof name) <= 0) {
        snprintf(msg, msgsz, "Sauvegarde annulee.");
        return 0;
    }
    if (strchr(name, '.')) snprintf(path, sizeof path, "%s", name);
    else                   snprintf(path, sizeof path, "%s%s", name, SAVE_EXT);
    if (save_game(path, s) != 0) {
        snprintf(msg, msgsz, "Erreur : impossible d'ecrire le fichier de sauvegarde.");
        return 0;
    }
    console_write("\n Partie sauvegardee dans '");
    console_write(path);
    console_write("'.\n Appuyez sur une touche pour revenir au menu...\n");
    console_wait_key();
    return 1;
}

PlayResult play_level(Session *s)
{
    GameState *g = &s->state;
    int paused = 0, dirty = 1, clear = 1;
    int prev_secs = game_remaining_seconds(g);
    char msg[160] = "";
    long long last = console_now_ms();

    flush_keys();
    for (;;) {
        long long now = console_now_ms();
        long dt = (long)(now - last);
        int dead = 0, key, chg = 0;
        const char *cause = "";
        last = now;
        if (dt < 0) dt = 0;
        if (dt > MAX_FRAME_DT_MS) dt = MAX_FRAME_DT_MS;

        /* ---- entrees clavier ---- */
        while (!dead && (key = console_poll_key()) != KEY_NONE) {
            Direction d;
            if (key == 'P') { paused = !paused; msg[0] = '\0'; dirty = 1; continue; }
            if (key == 'S') {
                msg[0] = '\0';
                if (do_save(s, msg, sizeof msg)) return PLAY_SAVED;
                clear = dirty = 1; last = console_now_ms(); flush_keys();
                continue;
            }
            if (key == 'M') {
                render_game(s, 1, "Quitter la partie sans sauvegarder ? (O/N)", 0);
                flush_keys();
                key = console_wait_key();
                if (key == 'O') return PLAY_ABANDONED;
                dirty = 1; last = console_now_ms(); flush_keys();
                continue;
            }
            if (paused) continue;                       /* en pause : Snoopy ne bouge plus */
            if (key_to_dir(key, &d)) {
                MoveResult m = game_move_snoopy(g, d);
                msg[0] = '\0'; dirty = 1;
                if (m == MOVE_DEAD)                   { dead = 1; cause = "Vous avez touche un bloc piege !"; }
                else if (game_ball_hits_snoopy(g))    { dead = 1; cause = "Vous avez ete touche par la balle !"; }
                else if (game_is_won(g)) {
                    render_game(s, 0, "Les 4 oiseaux sont sauves !", clear);
                    return PLAY_WON;
                }
            } else if (key == ' ') {
                if (game_break_block(g)) dirty = 1;
            }
        }

        /* ---- avance du temps (chrono, balles, blocs) : arrete en pause ---- */
        if (!dead && !paused) {
            TickStatus ts = game_tick(g, dt, &chg);
            if (chg) dirty = 1;
            if (game_remaining_seconds(g) != prev_secs) { prev_secs = game_remaining_seconds(g); dirty = 1; }
            if (ts == TICK_BALL_HIT)      { dead = 1; cause = "Vous avez ete touche par la balle !"; }
            else if (ts == TICK_TIMEOUT)  { dead = 1; cause = "Temps ecoule !"; }
        }

        /* ---- perte de vie ---- */
        if (dead) {
            char text[160];
            s->lives--;
            snprintf(text, sizeof text, "%s  Vies restantes : %d. Appuyez sur une touche.", cause, s->lives);
            render_game(s, 0, text, clear);
            flush_keys();
            console_sleep_ms(700);
            flush_keys();
            console_wait_key();
            if (s->lives <= 0) return PLAY_GAMEOVER;
            if (level_load(s->level, g, msg, sizeof msg) != 0) return PLAY_ABANDONED;
            paused = 0; dirty = 1; clear = 1;
            prev_secs = game_remaining_seconds(g);
            last = console_now_ms();
            flush_keys();
            continue;
        }

        if (dirty) { render_game(s, paused, msg, clear); clear = 0; dirty = 0; }
        console_sleep_ms(FRAME_MS);
    }
}
