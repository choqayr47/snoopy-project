/**
 * @file game.h
 * @brief Regles du jeu (logique pure, sans aucun affichage) : deplacements, blocs, balles, temps.
 */
#ifndef GAME_H
#define GAME_H

#include "types.h"

/** Resultat d'une tentative de deplacement de Snoopy. */
typedef enum {
    MOVE_BLOCKED = 0, /* obstacle : Snoopy reste en place (mais change de direction) */
    MOVE_OK,          /* deplacement simple                                          */
    MOVE_PUSHED,      /* un bloc a ete pousse                                        */
    MOVE_BIRD,        /* un oiseau a ete recupere                                    */
    MOVE_DEAD         /* Snoopy a touche un bloc piege                               */
} MoveResult;

/** Resultat d'un pas de temps. */
typedef enum { TICK_OK = 0, TICK_BALL_HIT, TICK_TIMEOUT } TickStatus;

/** Bits d'information renvoyes dans *changed par game_tick. */
#define TICK_CHG_BALL   1
#define TICK_CHG_VANISH 2

/** @return 1 si la case (r,c) est dans le plateau. */
int  game_in_bounds(int r, int c);

/** @return 1 si la case est un obstacle pour Snoopy (selon l'etat des blocs "disparition"). */
int  game_cell_is_obstacle(const GameState *g, int r, int c);

/**
 * Deplace Snoopy d'une case (ni diagonale, ni sortie du plateau), en gerant les blocs.
 * Met a jour la direction regardee (facing) meme si le deplacement est bloque.
 * @param[in,out] g etat
 * @param[in]     d direction
 */
MoveResult game_move_snoopy(GameState *g, Direction d);

/**
 * Casse le bloc cassable situe devant Snoopy (dans la direction facing). Aucun objet n'est libere.
 * @return 1 si un bloc a ete casse, 0 sinon
 */
int  game_break_block(GameState *g);

/** Fait avancer toutes les balles d'une case en diagonale (rebond sur les bords uniquement). */
void game_step_balls(GameState *g);

/** @return 1 si une balle occupe la case de Snoopy. */
int  game_ball_hits_snoopy(const GameState *g);

/**
 * Fait avancer le temps de dt_ms (chrono, balles, blocs disparition).
 * Ne doit pas etre appelee en pause.
 * @param[out] changed masque TICK_CHG_* (peut etre NULL)
 */
TickStatus game_tick(GameState *g, long dt_ms, int *changed);

/** @return 1 si les 4 oiseaux sont recuperes. */
int  game_is_won(const GameState *g);

/** @return score du niveau : secondes restantes * 100. */
long game_level_score(const GameState *g);

/** @return temps restant en secondes, arrondi par exces (pour l'affichage). */
int  game_remaining_seconds(const GameState *g);

#endif /* GAME_H */
