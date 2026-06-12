#pragma once

#include <stdint.h>

typedef struct
{
    uint32_t min_x, min_y, max_x, max_y;
} Rect;

uint32_t rect_width(Rect r);
uint32_t rect_height(Rect r);
