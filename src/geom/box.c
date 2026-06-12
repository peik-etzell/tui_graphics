#include "box.h"

#include "math/vec.h"
#include "util/macros.h"
#include "visual/mesh.h"

#include <stdint.h>
#include <stdlib.h>

static Vec3 unit_vecs[] = {
    { +1, 0, 0 }, // 0: +X
    { -1, 0, 0 }, // 1: -X
    { 0, +1, 0 }, // 2: +Y
    { 0, -1, 0 }, // 3: -Y
    { 0, 0, +1 }, // 4: +Z
    { 0, 0, -1 }, // 5: -Z
};

// Indexes into `unit_vecs`, correponding to 3 basis vectors with the first as
// the face normal, and `cross(e1, e2) = e3`
static uint8_t faces[][3] = {
    { 0, 2, 4 }, { 1, 2, 5 }, { 2, 1, 4 },
    { 3, 0, 4 }, { 4, 2, 1 }, { 5, 2, 0 },
};

Mesh *box_create(float x, float y, float z, Mat mat)
{
    float hx = x / 2, hy = y / 2, hz = z / 2;

    Mesh *m = malloc(sizeof(Mesh));
    Vert *verts = malloc(24 * sizeof(Vert));
    Tri *tris = malloc(12 * sizeof(Tri));
    Mat *mats = malloc(sizeof(Mat));

    if (!m || !verts || !tris || !mats)
        DIE("malloc");

    mats[0] = mat;

    Vec3 hs = { hx, hy, hz };
    for (uint32_t face = 0; face < arrlen(faces); ++face)
    {
        uint8_t *t = faces[face];
        Vec3 e1 = unit_vecs[t[0]], e2 = unit_vecs[t[1]], e3 = unit_vecs[t[2]];
        // e1+e2+e3
        Vec3 unit_a = vec_add(e1, vec_add(e2, e3));
        // e1-e2+e3
        Vec3 unit_b = vec_add(e1, vec_sub(e3, e2));
        // e1-e2-e3
        Vec3 unit_c = vec_sub(e1, vec_add(e2, e3));
        // e1+e2-e3
        Vec3 unit_d = vec_add(e1, vec_sub(e2, e3));

        verts[face * 4 + 0] = (Vert){
            .p = vec_mul(hs, unit_a),
            .n = e1,
            .mat = 0,
        };
        verts[face * 4 + 1] = (Vert){
            .p = vec_mul(hs, unit_b),
            .n = e1,
            .mat = 0,
        };
        verts[face * 4 + 2] = (Vert){
            .p = vec_mul(hs, unit_c),
            .n = e1,
            .mat = 0,
        };
        verts[face * 4 + 3] = (Vert){
            .p = vec_mul(hs, unit_d),
            .n = e1,
            .mat = 0,
        };

        // a-b-c
        tris[face * 2 + 0] = (Tri){
            face * 4 + 0,
            face * 4 + 1,
            face * 4 + 2,
        };
        // c-d-a
        tris[face * 2 + 1] = (Tri){
            face * 4 + 2,
            face * 4 + 3,
            face * 4 + 0,
        };
    }

    *m = (Mesh){
        .mats_size = 1,
        .mats = mats,

        .verts_size = 24,
        .verts = verts,

        .tris_size = 12,
        .tris = tris,
    };

    return m;
}
