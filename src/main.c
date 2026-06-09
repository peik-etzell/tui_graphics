#include "geom/box.h"
#include "math/mat.h"
#include "math/vec.h"
#include "output/color.h"
#include "output/mesh.h"
#include "output/render.h"
#include "output/scene.h"
#include "output/term.h"
#include "rect.h"
#include "units.h"
#include "util.h"

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

volatile sig_atomic_t status = 0;

static void catch_sigterm(int signo) { status = signo; }

int main(int argc, char *argv[])
{
    if (signal(SIGINT, catch_sigterm))
    {
        fprintf(stderr, "An error occurred while setting a signal handler\n");
        exit(1);
    }

    Rect viewport = { 0 };

    term_size(&viewport.max_x, &viewport.max_y);
    printf("[%d, %d]\n", viewport.max_x, viewport.max_y);

    Renderer r = renderer_create(viewport);

    Mat mats[] = {
        { .diffuse = COLOR_RED },
        { .diffuse = COLOR_GREEN },
        { .diffuse = COLOR_BLUE },
    };
    Vert verts[] = {
        (Vert){ .p = { 0, -0.7, 1 }, .n = { 0, 0, -1 }, .mat = 0 },
        (Vert){ .p = { -0.7, 0.7, 1 }, .n = { 0, 0, -1 }, .mat = 1 },
        (Vert){ .p = { 0.7, 0.7, 1 }, .n = { 0, 0, -1 }, .mat = 2 },
    };

    Tri tris[] = { (Tri){ 0, 1, 2 } };

    Mesh mesh = {
        .mats_size = arrlen(mats),
        .mats = mats,

        .verts_size = arrlen(verts),
        .verts = verts,

        .tris_size = arrlen(tris),
        .tris = tris,
    };

    Scene scene = {
        .light = { 0, -1, 1 },
        .light_color = to_vec3(COLOR_WHITE),
        .world_to_screen = create_projection(deg(80), 16. / 9),
    };
    Mat4 mesh_tfm = MAT4_IDENTITY;

    // render_draw_mesh(r, &scene, &mesh_tfm, &mesh);

    mesh_tfm = mat4_from_euler(0.2, 0.7, 2);
    tfm_set_translation(&mesh_tfm, (Vec3){ .z = 2 });

    Mesh box_mesh = box_create(1, 1, 1, mats[0]);
    render_draw_mesh(r, &scene, &mesh_tfm, &box_mesh);

    render_ascii(r);

    // while (status != SIGINT)
    {
        // printf("sleeping\n");
        // sleep(1);
    }

    renderer_destroy(r);

    return 0;
}
