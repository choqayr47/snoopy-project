/**
 * @file password.h
 * @brief Mots de passe uniques par niveau.
 */
#ifndef PASSWORD_H
#define PASSWORD_H

/** @return mot de passe du niveau d'indice donne (0 = niveau 1). */
const char *password_for_level(int index);

/**
 * Recherche le niveau associe a un mot de passe (insensible a la casse, espaces ignores).
 * @param[in] pw     mot de passe saisi
 * @param[in] nlevels nombre de niveaux disponibles
 * @return indice du niveau, ou -1 si inconnu
 */
int password_find_level(const char *pw, int nlevels);

#endif /* PASSWORD_H */
