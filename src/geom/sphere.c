#include "sphere.h"

#include "math/vec.h"
#include "util/buf.h"
#include "util/macros.h"
#include "visual/mesh.h"

#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct CacheEntry
{
    uint32_t nb, value;
    struct CacheEntry *next;
} CacheEntry;

typedef buf(CacheEntry *) Cache;
typedef buf(Vec3) PointBuf;

static int
cache_try_get(const Cache *cache, uint32_t a, uint32_t b, uint32_t *out)
{
    if (b < a)
    {
        uint32_t tmp = a;
        a = b;
        b = tmp;
    }

    if (cache->size <= a)
        return 0;

    CacheEntry *e = cache->data[a];
    while (e)
    {
        if (e->nb == b)
        {
            *out = e->value;
            return 1;
        }
        e = e->next;
    }

    return 0;
}

static void cache_insert(Cache *cache, uint32_t a, uint32_t b, uint32_t value)
{
    if (b < a)
    {
        uint32_t tmp = a;
        a = b;
        b = tmp;
    }

    while (cache->size <= a)
    {
        buf_push(*cache, NULL);
    }

    CacheEntry *new = malloc(sizeof(CacheEntry));
    *new = (CacheEntry){
        .nb = b,
        .value = value,
        .next = 0,
    };

    CacheEntry *e = cache->data[a];
    if (!e)
    {
        cache->data[a] = new;
        return;
    }

    while (e->next)
    {
        e = e->next;
    }
    e->next = new;
}

static void cache_destroy(Cache cache)
{
    CacheEntry *p;
    for (uint32_t i = 0; i < cache.size; ++i)
    {
        p = cache.data[i];
        while (p)
        {
            CacheEntry e = *p;
            free(p);
            p = e.next;
        }
    }
    free(cache.data);
}

static uint32_t
create_middle_point(PointBuf *vertices, Cache *cache, uint32_t a, uint32_t b)
{
    uint32_t c;
    if (cache_try_get(cache, a, b, &c))
    {
        return c;
    }

    assert(vertices->size > a);
    assert(vertices->size > b);
    Vec3 va = vertices->data[a];
    Vec3 vb = vertices->data[b];
    Vec3 middle = vec_normalize(vec_add(va, vb));

    c = vertices->size;
    buf_push(*vertices, middle);

    cache_insert(cache, a, b, c);

    return c;
}

Mesh *sphere_create(float r, Mat mat, int recurs_depth)
{
    Mesh *m = malloc(sizeof(Mesh));
    Mat *mats = malloc(sizeof(Mat));

    if (!m || !mats)
        DIE("malloc");

    PointBuf vert_positions = { 0 };
    buf(Tri) tris = { 0 };

    float t = (1.0f + sqrtf(5.0f)) / 2.0f;

    // Icosahedron vertices
    buf_push(vert_positions, ((Vec3){ -1, t, 0 }));
    buf_push(vert_positions, ((Vec3){ 1, t, 0 }));
    buf_push(vert_positions, ((Vec3){ -1, -t, 0 }));
    buf_push(vert_positions, ((Vec3){ 1, -t, 0 }));

    buf_push(vert_positions, ((Vec3){ 0, -1, t }));
    buf_push(vert_positions, ((Vec3){ 0, 1, t }));
    buf_push(vert_positions, ((Vec3){ 0, -1, -t }));
    buf_push(vert_positions, ((Vec3){ 0, 1, -t }));

    buf_push(vert_positions, ((Vec3){ t, 0, -1 }));
    buf_push(vert_positions, ((Vec3){ t, 0, 1 }));
    buf_push(vert_positions, ((Vec3){ -t, 0, -1 }));
    buf_push(vert_positions, ((Vec3){ -t, 0, 1 }));

    for (int i = 0; i < 12; ++i)
    {
        vert_positions.data[i] = vec_normalize(vert_positions.data[i]);
    }

    // 20 triangles of an icosahedron
    buf_push(tris, ((Tri){ 0, 11, 5 }));
    buf_push(tris, ((Tri){ 0, 5, 1 }));
    buf_push(tris, ((Tri){ 0, 1, 7 }));
    buf_push(tris, ((Tri){ 0, 7, 10 }));
    buf_push(tris, ((Tri){ 0, 10, 11 }));

    buf_push(tris, ((Tri){ 1, 5, 9 }));
    buf_push(tris, ((Tri){ 5, 11, 4 }));
    buf_push(tris, ((Tri){ 11, 10, 2 }));
    buf_push(tris, ((Tri){ 10, 7, 6 }));
    buf_push(tris, ((Tri){ 7, 1, 8 }));

    buf_push(tris, ((Tri){ 3, 9, 4 }));
    buf_push(tris, ((Tri){ 3, 4, 2 }));
    buf_push(tris, ((Tri){ 3, 2, 6 }));
    buf_push(tris, ((Tri){ 3, 6, 8 }));
    buf_push(tris, ((Tri){ 3, 8, 9 }));

    buf_push(tris, ((Tri){ 4, 9, 5 }));
    buf_push(tris, ((Tri){ 2, 4, 11 }));
    buf_push(tris, ((Tri){ 6, 2, 10 }));
    buf_push(tris, ((Tri){ 8, 6, 7 }));
    buf_push(tris, ((Tri){ 9, 8, 1 }));

    // refine
    typeof(tris) new_tris = { 0 };
    Cache cache = { 0 };
    for (int i = 0; i < recurs_depth; ++i)
    {
        for (int j = 0; j < tris.size; ++j)
        {
            Tri t = tris.data[j];
            uint32_t a = create_middle_point(&vert_positions, &cache, t.b, t.c);
            uint32_t b = create_middle_point(&vert_positions, &cache, t.c, t.a);
            uint32_t c = create_middle_point(&vert_positions, &cache, t.a, t.b);

            buf_push(new_tris, ((Tri){ t.b, a, c }));
            buf_push(new_tris, ((Tri){ t.c, b, a }));
            buf_push(new_tris, ((Tri){ t.a, c, b }));
            buf_push(new_tris, ((Tri){ a, b, c }));
        }
        typeof(tris) tmp = tris;
        tris = new_tris;
        new_tris = tmp;
        buf_clear(new_tris);
    }
    free(new_tris.data);
    cache_destroy(cache);

    Vert *vertices = malloc(vert_positions.size * sizeof(Vert));
    for (uint32_t i = 0; i < vert_positions.size; ++i)
    {
        vertices[i] = (Vert){
            .p = vec_mul(vert_positions.data[i], r),
            .n = vec_normalize(vert_positions.data[i]),
            .mat = 0,
        };
    }
    free(vert_positions.data);

    mats[0] = mat;

    *m = (Mesh){
        .mats_size = 1,
        .mats = mats,
        .verts_size = vert_positions.size,
        .verts = vertices,
        .tris_size = tris.size,
        .tris = tris.data,
    };

    return m;
}
