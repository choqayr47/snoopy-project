/**
 * @file config.h
 * @brief Parametres modifiables du jeu (valeurs d'initialisation, vitesses, chemins).
 *
 * Tout ce qui est "reglable" est regroupe ici afin qu'un autre developpeur
 * puisse adapter le jeu sans parcourir le code (cf. cahier des charges, 3.3).
 * Les caracteres/couleurs d'affichage se changent dans render.c (tables GLYPHS / COLORS).
 */
#ifndef CONFIG_H
#define CONFIG_H

/* ---- Plateau ---------------------------------------------------------- */
#define LEVEL_ROWS        10      /* nombre de lignes du plateau (CDC : 10)   */
#define LEVEL_COLS        20      /* nombre de colonnes du plateau (CDC : 20) */
#define NB_BIRDS          4       /* oiseaux a recuperer par niveau           */
#define MAX_BALLS         2       /* nombre maximal de balles par niveau      */

/* ---- Regles ------------------------------------------------------------ */
#define INITIAL_LIVES     3       /* vies au debut d'une partie               */
#define LEVEL_TIME_MS     120000L /* temps imparti par niveau : 120 s         */
#define TIME_UNIT_MS      2000L   /* 1 case de la barre de temps = 2 s        */
#define SCORE_PER_SECOND  100L    /* S_niveau = temps restant (s) * 100       */

/* ---- Vitesses (en millisecondes) --------------------------------------- */
#ifndef BALL_PERIOD_MS
#define BALL_PERIOD_MS    300L    /* la balle avance d'une case diagonale tous les 300 ms (vitesse FIXE) */
#endif
#define VANISH_PERIOD_MS  3000L   /* blocs "disparition/apparition" : bascule toutes les 3 s */
#define FRAME_MS          20      /* pas de la boucle de jeu                  */
#define MAX_FRAME_DT_MS   250L    /* plafond du dt (evite les sauts apres une saisie de texte) */

/* ---- Niveaux, scores, sauvegardes ------------------------------------- */
#define MAX_LEVELS        32      /* nombre maximal de niveaux detectes       */
#define LEVEL_FILE_FMT    "niveau%d.txt"
#define LEVEL_DIR_ENV     "SNOOPY_LEVELS_DIR"   /* variable d'environnement optionnelle */
#define SCORE_FILE        "scores.txt"
#define SAVE_EXT          ".sav"
#define SAVE_MAGIC        "SNOOPY_SAVE"
#define SAVE_VERSION      1
#define MAX_SCORES        10      /* taille du tableau des meilleurs scores   */
#define MAX_NAME          16      /* longueur max. d'un nom de joueur (avec '\0') */
#define MAX_PATH_LEN      256

#endif /* CONFIG_H */
