#include "output/mesh.h"

#include <stdlib.h>

void mesh_destroy(Mesh m)
{
    free(m.mats);
    free(m.verts);
    free(m.tris);
}
