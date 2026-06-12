#include "term.h"

#include "visual/color.h"

#include <asm-generic/ioctls.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

void term_size(uint32_t *w, uint32_t *h)
{
    struct winsize ws;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);
    *w = ws.ws_col;
    *h = ws.ws_row;
}
void term_home() { printf("\x1B[;H"); }

void term_move(uint32_t row, uint32_t col) { printf("\x1B[%u;%uH", row, col); }

void term_line_up() { printf("\x1B[F"); }

void term_line_down() { printf("\x1B[E"); }

void term_fg(Color c) { printf("\x1B[38;2;%i;%i;%im", c.r, c.g, c.b); }
void term_bg(Color c) { printf("\x1B[48;2;%i;%i;%im", c.r, c.g, c.b); }
