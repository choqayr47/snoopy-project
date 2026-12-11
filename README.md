# La revanche de Snoopy

Jeu de réflexion en mode console, développé en langage C (projet ING3, semestre 1).
Snoopy doit récupérer les 4 oiseaux de chaque niveau en moins de 120 secondes, sans être touché par la balle ni par un bloc piégé.

## Équipe et répartition

| Membre | Branche Git | Fichiers | Niveau présenté |
|---|---|---|---|
| Membre 1 (CHOQAYR Nourddine) | `feature/game` | `game.h`, `game.c` | Niveau 1 |
| Membre 2 (ANOUNOU IMRANE) | `feature/ui` | `console.h/.c`, `render.h/.c`, `play.h/.c` | Niveau 2 |
| Membre 3 (BOUTARAMT Mustapha) | `feature/storage` | `save.h/.c`, `score.h/.c`, `password.h/.c` | Niveau 3 |
| Membre 4 (AFJDGHIGH Issam) | `feature/menu-levels` | `level.h/.c`, `menu.h/.c`, `main.c` | Niveaux 4 et 5 |

`config.h`, `types.h` et le dossier `levels/` sont communs (commit initial sur `main`).
Toute modification de `config.h` ou `types.h` se fait après accord de toute l'équipe.

## Structure du projet

```
include/   en-têtes .h (prototypes commentés avec paramètres IN/OUT)
src/       fichiers sources .c
levels/    niveau1.txt à niveau5.txt (10 lignes x 20 chiffres)
```

## Compilation

Depuis la racine du projet (le dossier `levels/` doit être visible depuis le dossier d'exécution).

**Windows (MinGW / gcc), PowerShell ou terminal :**
```
gcc -std=c99 -Wall -Wextra -Iinclude -o snoopy.exe src/console.c src/game.c src/level.c src/password.c src/play.c src/render.c src/save.c src/score.c src/menu.c src/main.c
.\snoopy.exe
```

**Linux / macOS :**
```
gcc -std=c99 -Wall -Wextra -D_POSIX_C_SOURCE=200809L -Iinclude -o snoopy src/*.c
./snoopy
```

Option `--ascii` : affichage avec des caractères ASCII simples si les symboles ne s'affichent pas correctement.

## Commandes du jeu

| Touche | Action |
|---|---|
| Flèches ou Z / Q / X / D | Haut / gauche / bas / droite |
| Espace | Casser le bloc cassable devant Snoopy |
| P | Pause / reprise |
| S | Sauvegarder (retour au menu) |
| M | Retour au menu sans sauvegarder |

## Mots de passe des niveaux

| Niveau | Mot de passe |
|---|---|
| 1 | WOODSTOCK |
| 2 | CHARLIE |
| 3 | LINUS |
| 4 | LUCY |
| 5 | SCHROEDER |

## Fichiers de niveau

10 lignes de 20 chiffres, sans espace :

| Chiffre | Élément |
|---|---|
| 0 | Case vide |
| 1 | Bloc cassable |
| 2 | Bloc flèche (glisse jusqu'à un obstacle) |
| 3 | Bloc piégé |
| 4 | Bloc invincible |
| 5 | Bloc disparition / apparition |
| 6 | Bloc à pousser case par case |
| 7 | Snoopy |
| 8 | Balle |
| 9 | Oiseau |

Contraintes : 1 Snoopy, 4 oiseaux, 2 balles au maximum. Pour ajouter un niveau, créer `niveauN.txt` dans `levels/`.

## Règles de collaboration (Git)

- Une branche par membre (voir le tableau), fusionnée dans `main` par Pull Request.
- Chaque membre ne modifie que ses propres fichiers.
- Messages de commit clairs et commits réguliers.
