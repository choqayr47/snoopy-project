/**
 * @file console.h
 * @brief Couche d'abstraction du terminal (Windows / Linux / macOS).
 *
 * Fournit : lecture de touches SANS ENTREE, horloge, pause, saisie de texte,
 * affichage d'un bloc de texte (sequences ANSI).
 */
#ifndef CONSOLE_H
#define CONSOLE_H

#include <stddef.h>

/** Codes de touches renvoyes par console_poll_key / console_wait_key. */
enum {
    KEY_NONE  = 0,
    KEY_ESC   = 27,
    KEY_ENTER = '\n',
    KEY_UP    = 1001,
    KEY_DOWN  = 1002,
    KEY_LEFT  = 1003,
    KEY_RIGHT = 1004
};

/**
 * Initialise le terminal (mode sans echo / sans ligne, curseur cache, UTF-8, ANSI).
 * @return 0 si OK, -1 si l'entree standard n'est pas un terminal interactif.
 */
int  console_init(void);

/** Restaure le terminal (appelee automatiquement a la sortie du programme). */
void console_shutdown(void);

/** Efface l'ecran et replace le curseur en haut a gauche. */
void console_clear(void);

/**
 * Ecrit un texte (avec sequences ANSI) d'un seul bloc puis vide le tampon.
 * @param[in] text texte termine par '\0'
 */
void console_write(const char *text);

/**
 * Lecture NON bloquante d'une touche.
 * @return KEY_NONE s'il n'y a rien ; sinon un code ASCII (lettres en MAJUSCULES)
 *         ou KEY_UP/KEY_DOWN/KEY_LEFT/KEY_RIGHT.
 */
int  console_poll_key(void);

/** Lecture bloquante d'une touche (meme codes que console_poll_key). */
int  console_wait_key(void);

/**
 * Saisie d'une ligne de texte (mode normal, avec echo).
 * @param[in]  prompt invite affichee
 * @param[out] buf    tampon de sortie (sans '\n' final)
 * @param[in]  size   taille du tampon (>= 2)
 * @return nombre de caracteres lus (0 = ligne vide), ou -1 si fin de flux.
 */
int  console_read_line(const char *prompt, char *buf, size_t size);

/** Horloge monotone en millisecondes. */
long long console_now_ms(void);

/** Attente passive. */
void console_sleep_ms(int ms);

#endif /* CONSOLE_H */
