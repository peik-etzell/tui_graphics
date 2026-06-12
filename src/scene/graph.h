#pragma once

#include "math/mat.h"
#include "math/vec.h"
#include "scene/node.h"
#include "visual/render.h"

#include <stdint.h>

typedef struct
{
    Vec3 light;
    Vec3 light_color;
    Mat4 world_to_screen;

    Renderer render;

    Node *root;
} Scene;

Mat4 create_projection(float fov, float aspect_ratio);
void scene_update(Scene *s, float dt);

void scene_draw(const Scene *s);

Scene *scene_create();
void scene_destroy(Scene *s);

uint32_t scene_tri_count(const Scene *s);
