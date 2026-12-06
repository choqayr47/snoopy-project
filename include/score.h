/**
 * @file score.h
 * @brief Tableau des meilleurs scores (fichier texte persistant).
 */
#ifndef SCORE_H
#define SCORE_H

#include "config.h"

/** Une ligne du tableau des scores. */
typedef struct {
    char name[MAX_NAME];
    long score;
    int  level;   /* dernier niveau atteint (1..n) */
} ScoreEntry;

/**
 * Charge le tableau (trie par score decroissant).
 * @param[out] tab tableau d'au moins MAX_SCORES entrees
 * @return nombre d'entrees lues (0 si fichier absent)
 */
int score_load(ScoreEntry tab[MAX_SCORES]);

/**
 * Ajoute un score, conserve les MAX_SCORES meilleurs et ecrit le fichier.
 * @return 0 si OK, -1 si ecriture impossible
 */
int score_add(const char *name, long score, int level);

/** Variantes avec chemin explicite (utilisees par les tests). */
int score_load_from(const char *path, ScoreEntry tab[MAX_SCORES]);
int score_add_to(const char *path, const char *name, long score, int level);

#endif /* SCORE_H */
