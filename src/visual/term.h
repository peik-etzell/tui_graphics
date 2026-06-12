#pragma once

#include "visual/color.h"

#include <stdint.h>

void term_size(uint32_t *w, uint32_t *h);

void term_home();
void term_move(uint32_t row, uint32_t col);
void term_line_up();
void term_line_down();
void term_fg(Color c);
void term_bg(Color c);
