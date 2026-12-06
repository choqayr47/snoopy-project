/**
 * @file play.h
 * @brief Boucle de jeu temps reel d'un niveau.
 */
#ifndef PLAY_H
#define PLAY_H

#include "types.h"

/** Issue d'une session de jeu sur un niveau. */
typedef enum {
    PLAY_WON = 0,    /* les 4 oiseaux sont recuperes                          */
    PLAY_GAMEOVER,   /* plus de vie                                           */
    PLAY_SAVED,      /* partie sauvegardee -> retour au menu                  */
    PLAY_ABANDONED   /* retour au menu sans sauvegarde                        */
} PlayResult;

/**
 * Joue le niveau contenu dans s->state jusqu'a une issue. Gere la perte de vie
 * (rechargement du niveau, chrono remis a 120 s), la pause, la sauvegarde.
 */
PlayResult play_level(Session *s);

#endif /* PLAY_H */
