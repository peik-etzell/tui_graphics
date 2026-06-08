#include "util.h"

#include <math.h>

float clampf(float v, float lo, float hi) { return fminf(hi, fmaxf(v, lo)); }
