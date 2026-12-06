/**
 * @file console.c
 * @brief Implementation de la couche terminal : Windows (conio/WinAPI) et POSIX (termios).
 */
#include "console.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
/* ======================================================================= */
/*                               WINDOWS                                    */
/* ======================================================================= */
#include <windows.h>
#include <conio.h>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

static int g_ready = 0;
static UINT g_old_cp = 0;

int console_init(void)
{
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (g_ready) return 0;
    g_old_cp = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);                       /* symboles Unicode */
    if (GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING); /* couleurs ANSI */
    atexit(console_shutdown);
    console_write("\x1b[?25l");                         /* cache le curseur */
    g_ready = 1;
    return 0;
}

void console_shutdown(void)
{
    if (!g_ready) return;
    console_write("\x1b[0m\x1b[?25h");
    if (g_old_cp) SetConsoleOutputCP(g_old_cp);
    g_ready = 0;
}

int console_poll_key(void)
{
    int c;
    if (!_kbhit()) return KEY_NONE;
    c = _getch();
    if (c == 0 || c == 0xE0) {                          /* touche etendue (fleches) */
        c = _getch();
        switch (c) {
            case 72: return KEY_UP;
            case 80: return KEY_DOWN;
            case 75: return KEY_LEFT;
            case 77: return KEY_RIGHT;
            default: return KEY_NONE;
        }
    }
    if (c == '\r') return KEY_ENTER;
    if (c >= 'a' && c <= 'z') c -= 32;
    return c;
}

int console_read_line(const char *prompt, char *buf, size_t size)
{
    size_t n;
    console_write("\x1b[?25h");
    printf("%s", prompt); fflush(stdout);
    while (_kbhit()) (void)_getch();                    /* vide les touches en attente */
    if (!fgets(buf, (int)size, stdin)) { console_write("\x1b[?25l"); buf[0] = '\0'; return -1; }
    n = strlen(buf);
    while (n > 0 && (buf[n-1] == '\n' || buf[n-1] == '\r')) buf[--n] = '\0';
    console_write("\x1b[?25l");
    return (int)n;
}

long long console_now_ms(void) { return (long long)GetTickCount64(); }
void console_sleep_ms(int ms)  { Sleep((DWORD)ms); }

#else
/* ======================================================================= */
/*                          POSIX (Linux / macOS)                           */
/* ======================================================================= */
#include <termios.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <errno.h>

static struct termios g_orig;
static int g_ready = 0;

static void on_signal(int sig)
{
    console_shutdown();
    signal(sig, SIG_DFL);
    raise(sig);
}

int console_init(void)
{
    struct termios raw;
    if (g_ready) return 0;
    if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO)) return -1;
    if (tcgetattr(STDIN_FILENO, &g_orig) != 0) return -1;
    raw = g_orig;
    raw.c_lflag &= (tcflag_t)~(ICANON | ECHO);          /* pas de ligne, pas d'echo */
    raw.c_cc[VMIN]  = 0;                                /* read() non bloquant      */
    raw.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0) return -1;
    g_ready = 1;
    atexit(console_shutdown);
    signal(SIGINT,  on_signal);
    signal(SIGTERM, on_signal);
    console_write("\x1b[?25l");                         /* cache le curseur */
    return 0;
}

void console_shutdown(void)
{
    if (!g_ready) return;
    console_write("\x1b[0m\x1b[?25h");
    tcsetattr(STDIN_FILENO, TCSANOW, &g_orig);
    g_ready = 0;
}

/* Lit un octet sans bloquer : 1 si lu, 0 sinon. */
static int read_byte(unsigned char *b)
{
    ssize_t n;
    do { n = read(STDIN_FILENO, b, 1); } while (n < 0 && errno == EINTR);
    return n == 1;
}

int console_poll_key(void)
{
    unsigned char c, c2, c3;
    if (!read_byte(&c)) return KEY_NONE;
    if (c == 27) {                                      /* ESC seul ou sequence fleche */
        if (!read_byte(&c2)) return KEY_ESC;
        if (c2 == '[' || c2 == 'O') {
            if (!read_byte(&c3)) return KEY_ESC;
            switch (c3) {
                case 'A': return KEY_UP;
                case 'B': return KEY_DOWN;
                case 'C': return KEY_RIGHT;
                case 'D': return KEY_LEFT;
                default:  return KEY_NONE;
            }
        }
        return KEY_ESC;
    }
    if (c == '\r') return KEY_ENTER;
    if (c >= 'a' && c <= 'z') c = (unsigned char)(c - 32);
    return c;
}

int console_read_line(const char *prompt, char *buf, size_t size)
{
    struct termios cooked = g_orig;
    size_t n = 0;
    unsigned char ch;
    ssize_t r;
    if (g_ready) {
        cooked.c_lflag |= (ICANON | ECHO);
        cooked.c_cc[VMIN] = 1; cooked.c_cc[VTIME] = 0;
        tcflush(STDIN_FILENO, TCIFLUSH);                /* jette les touches en attente */
        tcsetattr(STDIN_FILENO, TCSANOW, &cooked);
    }
    console_write("\x1b[?25h");
    console_write(prompt);
    for (;;) {
        do { r = read(STDIN_FILENO, &ch, 1); } while (r < 0 && errno == EINTR);
        if (r <= 0) { buf[n] = '\0'; if (g_ready) { /* restaure */ } n = (size_t)-1; break; }
        if (ch == '\n') break;
        if (ch == '\r') continue;
        if (n + 1 < size) buf[n++] = (char)ch;
    }
    if (n != (size_t)-1) buf[n] = '\0'; else buf[0] = '\0';
    if (g_ready) {
        struct termios raw = g_orig;
        raw.c_lflag &= (tcflag_t)~(ICANON | ECHO);
        raw.c_cc[VMIN] = 0; raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }
    console_write("\x1b[?25l");
    return n == (size_t)-1 ? -1 : (int)n;
}

long long console_now_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (long long)ts.tv_sec * 1000LL + ts.tv_nsec / 1000000LL;
}

void console_sleep_ms(int ms)
{
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}
#endif

/* ----------------------------------------------------------------------- */
/*                        Fonctions communes                                */
/* ----------------------------------------------------------------------- */

void console_write(const char *text)
{
    fputs(text, stdout);
    fflush(stdout);
}

void console_clear(void)
{
    console_write("\x1b[2J\x1b[H");
}

int console_wait_key(void)
{
    int k;
    while ((k = console_poll_key()) == KEY_NONE)
        console_sleep_ms(10);
    return k;
}
