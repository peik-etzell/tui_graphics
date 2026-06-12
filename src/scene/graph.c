#include "graph.h"

#include "geom/rect.h"
#include "math/mat.h"
#include "scene/node.h"
#include "util/units.h"
#include "visual/color.h"
#include "visual/render.h"
#include "visual/term.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>

Mat4 create_projection(float fov, float aspect_ratio)
{
    float f = 1 / tanf(fov * 0.5f);
    Mat4 P = { 0 };

    P.m11 = 1 / aspect_ratio;
    P.m22 = 1;
    P.m33 = 1 / f;

    P.m44 = 1;

    return P;
}

void scene_update(Scene *s, float dt)
{
    Rect viewport = { 0 };
    term_size(&viewport.max_x, &viewport.max_y);
    render_resize(s->render, viewport);

    float aspect_ratio = 0.5f * (float)viewport.max_x / viewport.max_y;
    s->world_to_screen = create_projection(deg(30), aspect_ratio);

    render_clear(s->render, COLOR_BLACK);
}

Scene *scene_create()
{
    Scene *s = malloc(sizeof(Scene));
    s->root = node_create();
    s->render = renderer_create();

    return s;
}

void scene_destroy(Scene *s)
{
    node_destroy(s->root);
    renderer_destroy(s->render);
    free(s);
}

static void
scene_draw_recurs(const Scene *scene, Mat4 parent_tfm, const Node *node)
{
    parent_tfm = mat4_mul(&parent_tfm, &node->tfm);
    if (node->mesh)
    {
        render_draw_mesh(scene->render, scene->light, scene->light_color,
                         &scene->world_to_screen, &parent_tfm, node->mesh);
    }
    for (uint32_t i = 0; i < node->children.size; ++i)
    {
        scene_draw_recurs(scene, parent_tfm, node->children.data[i]);
    }
}

void scene_draw(const Scene *scene)
{
    scene_draw_recurs(scene, MAT4_IDENTITY, scene->root);
    render_ascii(scene->render);
}

static uint32_t node_tri_count(const Node *node)
{
    uint32_t count = 0;
    if (node->mesh)
        count += node->mesh->tris_size;

    for (uint32_t i = 0; i < node->children.size; ++i)
    {
        count += node_tri_count(node->children.data[i]);
    }
    return count;
}

uint32_t scene_tri_count(const Scene *s) { return node_tri_count(s->root); }
