#include "rect.h"

#include <stdint.h>

uint32_t rect_width(Rect r) { return r.max_x - r.min_x; }
uint32_t rect_height(Rect r) { return r.max_y - r.min_y; }
