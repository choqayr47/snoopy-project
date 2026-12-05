/**
 * @file types.h
 * @brief Types de donnees communs : cases, directions, balles, etat de jeu, session.
 */
#ifndef TYPES_H
#define TYPES_H

#include "config.h"

/** Identifiants des cases : valeurs 0..9 = chiffres du fichier de niveau (CDC). */
typedef enum {
    CELL_EMPTY     = 0,  /* case vide                                          */
    CELL_BREAKABLE = 1,  /* bloc cassable (touche ESPACE)                      */
    CELL_SLIDER    = 2,  /* bloc poussable a deplacement automatique (fleche)  */
    CELL_TRAP      = 3,  /* bloc piege : tue instantanement                    */
    CELL_SOLID     = 4,  /* bloc invincible (mur indestructible)               */
    CELL_VANISH    = 5,  /* bloc disparition / apparition                      */
    CELL_PUSH      = 6,  /* bloc a pousser case par case (repoussable)         */
    CELL_SNOOPY    = 7,  /* Snoopy (fichier uniquement, absent du plateau)     */
    CELL_BALL      = 8,  /* balle  (fichier uniquement, absente du plateau)    */
    CELL_BIRD      = 9,  /* oiseau a recuperer                                 */
    CELL_PUSH_USED = 10  /* (inutilise : reserve, compatible anciennes sauvegardes) */
} CellType;

/** Directions de deplacement. */
typedef enum { DIR_UP = 0, DIR_DOWN, DIR_LEFT, DIR_RIGHT } Direction;

/** Une balle : position et vecteur diagonal (dr, dc) in {-1,+1}. */
typedef struct {
    int r, c;
    int dr, dc;
} Ball;

/** Etat complet d'un niveau en cours de jeu. */
typedef struct {
    unsigned char grid[LEVEL_ROWS][LEVEL_COLS]; /* decor (sans Snoopy ni balles) */
    int  snoopy_r, snoopy_c;     /* position de Snoopy                           */
    int  facing;                 /* derniere direction (Direction)               */
    Ball balls[MAX_BALLS];       /* balles                                       */
    int  ball_count;
    int  birds_left;             /* oiseaux restant a recuperer                  */
    long remaining_ms;           /* temps restant en millisecondes               */
    long ball_acc_ms;            /* temps accumule depuis le dernier pas de balle*/
    long vanish_acc_ms;          /* temps accumule depuis la derniere bascule    */
    int  vanish_visible;         /* 1 = blocs "disparition" solides              */
} GameState;

/** Une partie : niveau courant + vies + score cumule. */
typedef struct {
    GameState state;
    int  level;                  /* indice du niveau (0 = niveau 1)              */
    int  lives;
    long score;
} Session;

#endif /* TYPES_H */
