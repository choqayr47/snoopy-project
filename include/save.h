/**
 * @file save.h
 * @brief Sauvegarde / chargement d'une partie (fichier texte).
 */
#ifndef SAVE_H
#define SAVE_H

#include <stddef.h>
#include "types.h"

/**
 * Sauvegarde la partie : niveau, vies, score, temps restant, positions de Snoopy,
 * des balles et de tous les elements du decor.
 * @return 0 si OK, -1 si ecriture impossible
 */
int save_game(const char *path, const Session *s);

/**
 * Charge une partie sauvegardee en validant TOUT le contenu.
 * @param[out] s   session restauree
 * @param[out] err message d'erreur (peut etre NULL)
 * @param[in]  nlevels nombre de niveaux disponibles (pour valider l'indice)
 * @return 0 si OK, -1 si fichier absent ou corrompu
 */
int load_game(const char *path, Session *s, int nlevels, char *err, size_t errsz);

#endif /* SAVE_H */
