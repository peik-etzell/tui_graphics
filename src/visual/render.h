#pragma once

#include "geom/rect.h"
#include "math/mat.h"
#include "math/vec.h"
#include "visual/color.h"
#include "visual/mesh.h"

typedef struct Renderer_s *Renderer;

void render_sixel(const Renderer r);
void render_ascii(const Renderer r);

Renderer renderer_create();
void renderer_destroy(Renderer r);

void render_resize(Renderer r, Rect viewport);

// void render_draw_scene(Renderer r, const Scene *scene);

void render_draw_mesh(Renderer r,
                      Vec3 light_position,
                      Vec3 light_color,
                      const Mat4 *world_to_screen,
                      const Mat4 *mesh_tfm,
                      const Mesh *mesh);

void render_clear(Renderer r, Color background);
