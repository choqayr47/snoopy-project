
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "console.h"
#include "level.h"
#include "menu.h"
#include "render.h"

int main(int argc, char **argv)
{
    char err[256] = "";
    int i, ascii = 0;
    const char *env = getenv("SNOOPY_ASCII");

    if (env && env[0] == '1') ascii = 1;
    for (i = 1; i < argc; i++)
        if (strcmp(argv[i], "--ascii") == 0) ascii = 1;

    if (level_init(err, sizeof err) < 1) {
        fprintf(stderr, "Erreur : %s\n", err[0] ? err : "aucun niveau exploitable.");
        return 1;
    }
    if (console_init() != 0) {
        fprintf(stderr, "Ce jeu doit etre lance dans un terminal interactif.\n");
        return 1;
    }
    render_set_ascii(ascii);
    menu_run();
    console_shutdown();
    console_clear();
    return 0;
}
