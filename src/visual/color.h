#pragma once

#include <stdint.h>

typedef struct
{
    uint8_t r, g, b, a;
} Color;

static const Color COLOR_DARK_GRAY = { 96, 96, 96, 255 };
static const Color COLOR_PURPLE = { 156, 81, 182, 255 };
static const Color COLOR_WHITE = { 255, 255, 255, 255 };
static const Color COLOR_BLACK = { 0, 0, 0, 255 };

static const Color COLOR_RED = { 255, 0, 0, 255 };
static const Color COLOR_GREEN = { 0, 255, 0, 255 };
static const Color COLOR_BLUE = { 0, 0, 255, 255 };
static const Color COLOR_YELLOW = { 255, 255, 0, 255 };
