#include "visual/mesh.h"

#include "math/mat.h"

#include <stdlib.h>

void mesh_destroy(Mesh m)
{
    free(m.mats);
    free(m.verts);
    free(m.tris);
}

Vert vert_tfm(const Mat4 *M, Vert v)
{
    return (Vert){
        .mat = v.mat,
        .p = vec_tfm(M, v.p),
        .n = vec_tfm_normal(M, v.n),
    };
}
