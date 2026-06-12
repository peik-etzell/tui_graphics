#pragma once

#include "visual/color.h"

#include <math.h>

typedef struct
{
    float x, y;
} Vec2;

typedef struct
{
    float x, y, z;
} Vec3;

typedef struct
{
    float x, y, z, w;
} Vec4;

#define VEC2_ONE ((Vec2){ 1, 1 })
#define VEC3_ONE ((Vec3){ 1, 1, 1 })
#define VEC4_ONE ((Vec4){ 1, 1, 1, 1 })

#define VEC2_ZERO ((Vec2){ 0, 0 })
#define VEC3_ZERO ((Vec3){ 0, 0, 0 })
#define VEC4_ZERO ((Vec4){ 0, 0, 0, 0 })

#define VEC3_UNIT_X ((Vec3){ 1, 0, 0 })
#define VEC3_UNIT_Y ((Vec3){ 0, 1, 0 })
#define VEC3_UNIT_Z ((Vec3){ 0, 0, 1 })

#define vec_dot(x, y)                                                          \
    _Generic((x), Vec2: _vec2_dot, Vec3: _vec3_dot, Vec4: _vec4_dot)((x), (y))
#define vec_sub(x, y)                                                          \
    _Generic((x), Vec2: _vec2_sub, Vec3: _vec3_sub, Vec4: _vec4_sub)((x), (y))
#define vec_add(x, y)                                                          \
    _Generic((x), Vec2: _vec2_add, Vec3: _vec3_add, Vec4: _vec4_add)((x), (y))
#define vec_mul(x, y)                                                          \
    _Generic((y),                                                              \
        float: _Generic((x),                                                   \
            Vec2: _vec2_mul_s,                                                 \
            Vec3: _vec3_mul_s,                                                 \
            Vec4: _vec4_mul_s),                                                \
        default: _Generic((x),                                                 \
            Vec2: _vec2_mul_vec,                                               \
            Vec3: _vec3_mul_vec,                                               \
            Vec4: _vec4_mul_vec))((x), (y))
#define vec_lensqrd(x)                                                         \
    _Generic((x), Vec2: _vec2_dot, Vec3: _vec3_dot, Vec4: _vec4_dot)(x, x)
#define vec_len(x) sqrtf(vec_lensqrd(x))
#define vec_normalize(x) vec_mul((x), 1.f / vec_len(x))
#define vec_saturate(x)                                                        \
    _Generic((x),                                                              \
        Vec2: _vec2_saturate,                                                  \
        Vec3: _vec3_saturate,                                                  \
        Vec4: _vec4_saturate)((x))
#define to_vec2(x)                                                             \
    _Generic((x), Vec3: _vec2_from_vec3, Vec4: _vec2_from_vec4)(x)
#define to_vec3(x, ...)                                                        \
    _Generic((x),                                                              \
        Color: _vec3_from_color,                                               \
        Vec2: _vec3_from_vec2,                                                 \
        Vec4: _vec3_from_vec4)(x __VA_OPT__(, ) __VA_ARGS__)
#define to_vec4(x, ...)                                                        \
    _Generic((x),                                                              \
        Color: _vec4_from_color,                                               \
        Vec2: _vec4_from_vec2,                                                 \
        Vec3: _vec4_from_vec3)(x __VA_OPT__(, ) __VA_ARGS__)

Vec3 _vec3_from_vec2(Vec2 v, float z);
Vec3 _vec3_from_vec4(Vec4 v);
Vec3 _vec3_from_color(Color c);

Vec2 _vec2_from_vec3(Vec3 v);
Vec2 _vec2_from_vec4(Vec4 v);

Vec4 _vec4_from_color(Color c);
Vec4 _vec4_from_vec2(Vec2 v, float y, float z);
Vec4 _vec4_from_vec3(Vec3 v, float w);

float _vec2_dot(Vec2 a, Vec2 b);
float _vec3_dot(Vec3 a, Vec3 b);
float _vec4_dot(Vec4 a, Vec4 b);

Vec2 _vec2_sub(Vec2 a, Vec2 b);
Vec3 _vec3_sub(Vec3 a, Vec3 b);
Vec4 _vec4_sub(Vec4 a, Vec4 b);

Vec2 _vec2_add(Vec2 a, Vec2 b);
Vec3 _vec3_add(Vec3 a, Vec3 b);
Vec4 _vec4_add(Vec4 a, Vec4 b);

Vec2 _vec2_mul_vec(Vec2 a, Vec2 b);
Vec3 _vec3_mul_vec(Vec3 a, Vec3 b);
Vec4 _vec4_mul_vec(Vec4 a, Vec4 b);

Vec2 _vec2_mul_s(Vec2 a, float b);
Vec3 _vec3_mul_s(Vec3 a, float b);
Vec4 _vec4_mul_s(Vec4 a, float b);

Vec3 vec_cross(Vec3 a, Vec3 b);

Vec2 _vec2_saturate(Vec2 v);
Vec3 _vec3_saturate(Vec3 v);
Vec4 _vec4_saturate(Vec4 v);
