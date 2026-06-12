#include "square.h"

#include "math/mat.h"
#include "math/vec.h"
#include "util/macros.h"
#include "visual/mesh.h"

#include <stdlib.h>

Mesh *square_create(Mat4 tfm, float sx, float sy, Mat mat)
{
    Mesh *m = malloc(sizeof(Mesh));
    Vert *verts = malloc(4 * sizeof(Vert));
    Tri *tris = malloc(2 * sizeof(Tri));
    Mat *mats = malloc(sizeof(Mat));

    if (!m || !verts || !tris || !mats)
        DIE("malloc");

    float hx = sx / 2, hy = sy / 2;

    verts[0] = (Vert){
        .p = (Vec3){ +hx, +hy },
        .n = VEC3_UNIT_Z,
        .mat = 0,
    };
    verts[1] = (Vert){
        .p = (Vec3){ -hx, +hy },
        .n = VEC3_UNIT_Z,
        .mat = 0,
    };
    verts[2] = (Vert){
        .p = (Vec3){ -hx, -hy },
        .n = VEC3_UNIT_Z,
        .mat = 0,
    };
    verts[3] = (Vert){
        .p = (Vec3){ +hx, -hy },
        .n = VEC3_UNIT_Z,
        .mat = 0,
    };

    tris[0] = (Tri){ 0, 1, 2 };
    tris[1] = (Tri){ 2, 3, 0 };

    mats[0] = mat;

    *m = (Mesh){
        .verts_size = 4,
        .verts = verts,

        .tris_size = 2,
        .tris = tris,

        .mats_size = 1,
        .mats = mats,
    };

    return m;
}
