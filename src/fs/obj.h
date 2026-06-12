#pragma once

#include "visual/mesh.h"

#include <stdio.h>

Mesh obj_parse(FILE *f);
Mesh *obj_parse_f(const char *f);
