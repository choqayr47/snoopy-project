/**
 * @file render.h
 * @brief Affichage console du plateau, de la barre de temps et des ecrans de texte.
 */
#ifndef RENDER_H
#define RENDER_H

#include "types.h"

/** Choisit le jeu de caracteres : 1 = ASCII pur, 0 = symboles Unicode. */
void render_set_ascii(int ascii);

/**
 * Dessine l'ecran de jeu complet (en-tete, barre de temps, plateau, aide).
 * @param[in] s       session
 * @param[in] paused  1 si le jeu est en pause
 * @param[in] message ligne de message (peut etre NULL)
 * @param[in] clear   1 pour effacer tout l'ecran avant (premier affichage)
 */
void render_game(const Session *s, int paused, const char *message, int clear);

/** Ecran "regles du jeu". */
void render_rules(void);

/** Ecran du menu principal. */
void render_menu(void);

#endif /* RENDER_H */
