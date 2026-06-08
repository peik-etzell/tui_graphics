#pragma once

#include "math/mat.h"
#include "output/mesh.h"
#include "output/scene.h"
#include "rect.h"

typedef struct Renderer_s *Renderer;

void render_sixel(const Renderer r);
void render_ascii(const Renderer r);

Renderer renderer_create(Rect viewport);
void renderer_destroy(Renderer r);

void render_draw_mesh(Renderer r,
                      const Scene *scene,
                      const Mat4 *mesh_tfm,
                      const Mesh *mesh);
