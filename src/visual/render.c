#include "render.h"

#include "geom/rect.h"
#include "math/mat.h"
#include "math/vec.h"
#include "util/macros.h"
#include "util/math.h"
#include "visual/color.h"
#include "visual/mesh.h"
#include "visual/term.h"

#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    float x_scale;
    float y_scale;
    float constant;
} SdLine;

static SdLine line_from_points(Vec2 a, Vec2 b)
{
    float x_c = b.y - a.y;
    float y_c = a.x - b.x;
    return (SdLine){ x_c, y_c, -a.x * x_c - a.y * y_c };
}
static float signed_distance(SdLine l, Vec2 p)
{
    return l.x_scale * p.x + l.y_scale * p.y + l.constant;
}

struct Renderer_s
{
    Rect viewport;
    uint32_t capacity;
    float *z_buf;
    Vec3 *color;
};

void render_clear(Renderer r, Color background)
{
    for (int i = 0; i < r->capacity; ++i)
    {
        r->z_buf[i] = FLT_MAX;
        r->color[i] = to_vec3(background);
    }
}

void render_resize(Renderer r, Rect viewport)
{
    uint32_t required = rect_width(viewport) * rect_height(viewport);
    if (r->capacity >= required)
    {
        r->viewport = viewport;
        return;
    }

    if (r->capacity < 1)
        r->capacity = 1;

    do
    {
        r->capacity *= 2;
    } while (r->capacity < required);

    *r = (struct Renderer_s){
        .viewport = viewport,
        .capacity = r->capacity,
        .z_buf = realloc(r->z_buf, r->capacity * sizeof(r->z_buf[0])),
        .color = realloc(r->color, r->capacity * sizeof(r->color[0])),
    };

    if (!r->z_buf || !r->color)
        DIE("realloc");
}

static float min3(float a, float b, float c) { return fminf(a, fminf(b, c)); }
static float max3(float a, float b, float c) { return fmaxf(a, fmaxf(b, c)); }
static Vec3 to_barycentric(Vec2 a, Vec2 b, Vec2 c, Vec2 p)
{
    Mat2 T = {
        .m11 = a.x - c.x,
        .m12 = b.x - c.x,
        .m21 = a.y - c.y,
        .m22 = b.y - c.y,
    };

    Mat2 T_inv = mat_inv(&T);
    Vec2 l1l2 = mat_mulv(&T_inv, vec_sub(p, c));
    float l3 = 1.f - l1l2.x - l1l2.y;
    return to_vec3(l1l2, l3);
}

Renderer renderer_create()
{
    Renderer r = malloc(sizeof(struct Renderer_s));
    *r = (struct Renderer_s){ 0 };

    return r;
}

void renderer_destroy(Renderer r)
{
    if (!r)
        return;

    free(r->color);
    free(r->z_buf);
    free(r);
}

void render_draw_mesh(Renderer r,
                      Vec3 light_position,
                      Vec3 light_color,
                      const Mat4 *world_to_screen,
                      const Mat4 *mesh_tfm,
                      const Mesh *mesh)
{
    Vec2 verts_pixel[mesh->verts_size];
    Vec3 verts_color[mesh->verts_size];
    Vec3 verts_normal_w[mesh->verts_size];
    float verts_z[mesh->verts_size];

    for (int i = 0; i < mesh->verts_size; ++i)
    {
        Vert v = mesh->verts[i];
        Vec3 p_w = vec_tfm(mesh_tfm, v.p);
        Vec3 n_w = vec_tfm_normal(mesh_tfm, v.n);

        Vec4 p_screen = mat_mulv(world_to_screen, to_vec4(p_w, 1.f));
        // (([-1,1] + 1) / 2) * width + min_x
        Vec2 aaa = {
            .x = rect_width(r->viewport) * 0.5f,
            .y = rect_height(r->viewport) * 0.5f,
        };
        Vec2 bbb = {
            .x = r->viewport.min_x,
            .y = r->viewport.min_y,
        };
        verts_pixel[i] = vec_add(
            vec_mul(
                vec_add(vec_mul(to_vec2(p_screen), 1.f / p_screen.z), VEC2_ONE),
                aaa),
            bbb);
        // vec_add(vec_mul(to_vec2(p_screen), 1.f / p_screen.z), VEC2_ONE);
        verts_z[i] = p_screen.z;
        verts_normal_w[i] = n_w;
        // to_vec3(mat_mulv(&scene->world_to_screen, to_vec4(n_w, 0.f)));

        Vec3 p2l = vec_sub(light_position, p_w);

        float light_intensity = fmaxf(0, vec_dot(p2l, n_w) / vec_lensqrd(p2l));
        Vec3 light = vec_mul(light_color, light_intensity);
        Vec3 ambient = { 0.3, 0.3, 0.3 };
        light = vec_saturate(vec_add(light, ambient));

        verts_color[i] = vec_mul(to_vec3(mesh->mats[v.mat].diffuse), light);
    }

    for (uint32_t t_idx = 0; t_idx < mesh->tris_size; ++t_idx)
    {
        Tri t = mesh->tris[t_idx];

        uint32_t ai, bi, ci;
        ai = t.a;
        bi = t.b;
        ci = t.c;

        Vec2 a = verts_pixel[ai];
        Vec2 b = verts_pixel[bi];
        Vec2 c = verts_pixel[ci];

        uint32_t min_x, min_y, max_x, max_y;
        min_x = (uint32_t)clampf(min3(a.x, b.x, c.x), (float)r->viewport.min_x,
                                 (float)r->viewport.max_x);
        min_y = (uint32_t)clampf(min3(a.y, b.y, c.y), (float)r->viewport.min_y,
                                 (float)r->viewport.max_y);
        max_x = (uint32_t)clampf(ceilf(max3(a.x, b.x, c.x)),
                                 (float)r->viewport.min_x,
                                 (float)r->viewport.max_x);
        max_y = (uint32_t)clampf(ceilf(max3(a.y, b.y, c.y)),
                                 (float)r->viewport.min_y,
                                 (float)r->viewport.max_y);

        // printf("{(%f, %f), (%f, %f), (%f, %f)}\n", a.x, a.y, b.x, b.y, c.x,
        //        c.y);
        // printf("x: [%u, %u)\n", min_x, max_x);
        // printf("y: [%u, %u)\n", min_y, max_y);

        SdLine ab, bc, ca;
        ab = line_from_points(a, b);
        bc = line_from_points(b, c);
        ca = line_from_points(c, a);

        // Backface?
        if (signed_distance(ab, c) <= 0)
        {
            continue;
        }

        Vec3 tri_z = {
            verts_z[ai],
            verts_z[bi],
            verts_z[ci],
        };
        Mat3 tri_color =
            mat3_from_cols(verts_color[ai], verts_color[bi], verts_color[ci]);
        Mat3 tri_normal = mat3_from_cols(verts_normal_w[ai], verts_normal_w[bi],
                                         verts_normal_w[ci]);

        for (uint32_t row = min_y; row < max_y; ++row)
        {
            for (uint32_t col = min_x; col < max_x; ++col)
            {
                Vec2 p = { .x = col, .y = row };
                float d_ab = signed_distance(ab, p);
                float d_bc = signed_distance(bc, p);
                float d_ca = signed_distance(ca, p);

                uint32_t fb_idx = row * rect_width(r->viewport) + col;

                // r->color[fb_idx] = to_vec3(COLOR_WHITE);
                // r->color[fb_idx] = to_vec3(COLOR_WHITE);
                if (d_ab >= -0.001 && d_bc >= -0.001 && d_ca >= -0.001)
                {
                    Vec3 bary = to_barycentric(a, b, c, p);

                    float z = vec_dot(bary, tri_z);

                    if (z < r->z_buf[fb_idx] && z > 0)
                    {

                        Vec3 normal = mat_mulv(&tri_normal, bary);
                        // if (vec_dot(VEC3_UNIT_Z, normal) > 0)
                        // { // Backface
                        //     r->color[fb_idx] = to_vec3(COLOR_PURPLE);
                        // }
                        // else
                        {
                            r->color[fb_idx] = mat_mulv(&tri_color, bary);
                            // r->color[fb_idx] = bary;
                        }
                        r->z_buf[fb_idx] = z;
                    }
                }
            }
        }
    }
}

void render_sixel(const Renderer r)
{
    const char sixel[] = "\033P1;0;0q"
                         "#0;2;0;0;0#1;2;100;100;0#2;2;0;100;0"
                         "#1~~@@vv@@~~@@~~$"
                         "#2??}}GG}}??}}??-"
                         "#1!14@"
                         "\033\\";
    printf("\n%s\n", sixel);
    fflush(stdout);
}

void render_ascii(const Renderer r)
{
    Color prev_color = { 0 };
    for (uint32_t row = r->viewport.min_y; row < r->viewport.max_y; ++row)
    {
        term_move(row, r->viewport.min_x);
        for (uint32_t col = r->viewport.min_x; col < r->viewport.max_x; ++col)
        {
            uint32_t fb_idx = row * rect_width(r->viewport) + col;
            Vec3 c = r->color[fb_idx];
            Color cc = { c.x * 255, c.y * 255, c.z * 255, 1.f };
            if (memcmp(&prev_color, &cc, sizeof(Color)) != 0)
            {
                prev_color = cc;
                term_bg(cc);
            }
            putchar(' ');
        }
    }
    fflush(stdout);
}

typedef struct
{
    const Mat4 *tfm;
    const Mesh *mesh;
} DrawOp;
