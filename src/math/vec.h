#pragma once

#include "output/color.h"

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
    _Generic((x), Vec2: vec_dot2, Vec3: vec_dot3, Vec4: vec_dot4)((x), (y))
#define vec_sub(x, y)                                                          \
    _Generic((x), Vec2: vec_sub2, Vec3: vec_sub3, Vec4: vec_sub4)((x), (y))
#define vec_add(x, y)                                                          \
    _Generic((x), Vec2: vec_add2, Vec3: vec_add3, Vec4: vec_add4)((x), (y))
#define vec_mul(x, y)                                                          \
    _Generic((y),                                                              \
        float: _Generic((x),                                                   \
            Vec2: vec_mul_s2,                                                  \
            Vec3: vec_mul_s3,                                                  \
            Vec4: vec_mul_s4),                                                 \
        default: _Generic((x),                                                 \
            Vec2: vec_mul_vec2,                                                \
            Vec3: vec_mul_vec3,                                                \
            Vec4: vec_mul_vec4))(x, y)
#define vec_lensqrd(x)                                                         \
    _Generic((x), Vec2: vec_dot2, Vec3: vec_dot3, Vec4: vec_dot4)(x, x)
#define vec_len(x) sqrtf(vec_lensqrd(x))
#define vec_saturate(x)                                                        \
    _Generic((x),                                                              \
        Vec2: vec2_saturate,                                                   \
        Vec3: vec3_saturate,                                                   \
        Vec4: vec4_saturate)((x))
#define to_vec2(x) _Generic((x), Vec3: vec2_from_vec3, Vec4: vec2_from_vec4)(x)
#define to_vec3(x, ...)                                                        \
    _Generic((x),                                                              \
        Color: vec3_from_color,                                                \
        Vec2: vec3_from_vec2,                                                  \
        Vec4: vec3_from_vec4)(x __VA_OPT__(, ) __VA_ARGS__)
#define to_vec4(x, ...)                                                        \
    _Generic((x),                                                              \
        Color: vec4_from_color,                                                \
        Vec2: vec4_from_vec2,                                                  \
        Vec3: vec4_from_vec3)(x __VA_OPT__(, ) __VA_ARGS__)

Vec3 vec3_from_vec2(Vec2 v, float z);
Vec3 vec3_from_vec4(Vec4 v);
Vec3 vec3_from_color(Color c);

Vec2 vec2_from_vec3(Vec3 v);
Vec2 vec2_from_vec4(Vec4 v);

Vec4 vec4_from_color(Color c);
Vec4 vec4_from_vec2(Vec2 v, float y, float z);
Vec4 vec4_from_vec3(Vec3 v, float w);

float vec_dot2(Vec2 a, Vec2 b);
float vec_dot3(Vec3 a, Vec3 b);
float vec_dot4(Vec4 a, Vec4 b);

Vec2 vec_sub2(Vec2 a, Vec2 b);
Vec3 vec_sub3(Vec3 a, Vec3 b);
Vec4 vec_sub4(Vec4 a, Vec4 b);

Vec2 vec_add2(Vec2 a, Vec2 b);
Vec3 vec_add3(Vec3 a, Vec3 b);
Vec4 vec_add4(Vec4 a, Vec4 b);

Vec2 vec_mul_vec2(Vec2 a, Vec2 b);
Vec3 vec_mul_vec3(Vec3 a, Vec3 b);
Vec4 vec_mul_vec4(Vec4 a, Vec4 b);

Vec2 vec_mul_s2(Vec2 a, float b);
Vec3 vec_mul_s3(Vec3 a, float b);
Vec4 vec_mul_s4(Vec4 a, float b);

Vec3 vec_cross(Vec3 a, Vec3 b);

Vec2 vec2_saturate(Vec2 v);
Vec3 vec3_saturate(Vec3 v);
Vec4 vec4_saturate(Vec4 v);
