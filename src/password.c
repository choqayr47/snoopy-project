/**
 * @file password.c
 * @brief Mots de passe des niveaux (un par niveau, uniques).
 */
#include "password.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Table des mots de passe. Pour ajouter un niveau : ajouter une ligne ici. */
static const char *const PASSWORDS[] = {
    "WOODSTOCK",   /* niveau 1 */
    "CHARLIE",     /* niveau 2 */
    "LINUS",       /* niveau 3 */
    "LUCY",        /* niveau 4 */
    "SCHROEDER"    /* niveau 5 */
};
#define NB_TABLE ((int)(sizeof PASSWORDS / sizeof PASSWORDS[0]))

const char *password_for_level(int index)
{
    static char generated[4][24];
    static int slot = 0;
    if (index >= 0 && index < NB_TABLE) return PASSWORDS[index];
    /* niveaux supplementaires : mot de passe genere "NIVEAU<n>" */
    slot = (slot + 1) % 4;
    snprintf(generated[slot], sizeof generated[slot], "NIVEAU%d", index + 1);
    return generated[slot];
}

int password_find_level(const char *pw, int nlevels)
{
    char norm[32];
    size_t n = 0;
    int i;
    for (; *pw && n + 1 < sizeof norm; pw++)
        if (!isspace((unsigned char)*pw)) norm[n++] = (char)toupper((unsigned char)*pw);
    norm[n] = '\0';
    if (n == 0) return -1;
    for (i = 0; i < nlevels; i++)
        if (strcmp(norm, password_for_level(i)) == 0) return i;
    return -1;
}
