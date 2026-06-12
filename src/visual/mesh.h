#pragma once

#include "color.h"
#include "math/mat.h"
#include "math/vec.h"

#include <stdint.h>

typedef struct
{
    uint32_t a, b, c;
} Tri;

typedef struct
{
    Vec3 p;
    Vec3 n;
    uint32_t mat;
} Vert;

typedef struct
{
    Color diffuse;
} Mat;

typedef struct
{
    uint32_t mats_size;
    Mat *mats;

    uint32_t verts_size;
    Vert *verts;

    uint32_t tris_size;
    Tri *tris;
} Mesh;

Vert vert_tfm(const Mat4 *M, Vert v);
void mesh_destroy(Mesh m);
