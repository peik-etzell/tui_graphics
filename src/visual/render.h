#pragma once

#include "geom/rect.h"
#include "math/mat.h"
#include "math/vec.h"
#include "visual/color.h"
#include "visual/mesh.h"

typedef struct Renderer_s *Renderer;

void renderer_output_sixel(const Renderer r);
void renderer_output_ascii(const Renderer r);

Renderer renderer_create();
void renderer_destroy(Renderer r);

void renderer_draw_mesh(Renderer r,
                        Vec3 light_position,
                        Vec3 light_color,
                        const Mat4 *world_to_screen,
                        const Mat4 *mesh_tfm,
                        const Mesh *mesh);

void renderer_reset(Renderer r, Rect viewport, Color background);
