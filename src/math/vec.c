#include "math/vec.h"

#include "visual/color.h"

#include <math.h>

Vec4 _vec4_from_vec3(Vec3 v, float w)
{
    return (Vec4){ .x = v.x, .y = v.y, .z = v.z, .w = w };
}

float _vec2_dot(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }
float _vec3_dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
float _vec4_dot(Vec4 a, Vec4 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

Vec2 _vec2_sub(Vec2 a, Vec2 b)
{
    return (Vec2){
        .x = a.x - b.x,
        .y = a.y - b.y,
    };
}
Vec3 _vec3_sub(Vec3 a, Vec3 b)
{
    return (Vec3){
        .x = a.x - b.x,
        .y = a.y - b.y,
        .z = a.z - b.z,
    };
}
Vec4 _vec4_sub(Vec4 a, Vec4 b)
{
    return (Vec4){
        .x = a.x - b.x,
        .y = a.y - b.y,
        .z = a.z - b.z,
        .w = a.w - b.w,
    };
}

Vec2 _vec2_add(Vec2 a, Vec2 b)
{
    return (Vec2){
        .x = a.x + b.x,
        .y = a.y + b.y,
    };
}
Vec3 _vec3_add(Vec3 a, Vec3 b)
{
    return (Vec3){
        .x = a.x + b.x,
        .y = a.y + b.y,
        .z = a.z + b.z,
    };
}
Vec4 _vec4_add(Vec4 a, Vec4 b)
{
    return (Vec4){
        .x = a.x + b.x,
        .y = a.y + b.y,
        .z = a.z + b.z,
        .w = a.w + b.w,
    };
}

Vec2 _vec2_mul_vec(Vec2 a, Vec2 b)
{
    return (Vec2){
        .x = a.x * b.x,
        .y = a.y * b.y,
    };
}
Vec3 _vec3_mul_vec(Vec3 a, Vec3 b)
{
    return (Vec3){
        .x = a.x * b.x,
        .y = a.y * b.y,
        .z = a.z * b.z,
    };
}
Vec4 _vec4_mul_vec(Vec4 a, Vec4 b)
{
    return (Vec4){
        .x = a.x * b.x,
        .y = a.y * b.y,
        .z = a.z * b.z,
        .w = a.w * b.w,
    };
}

Vec2 _vec2_mul_s(Vec2 a, float s)
{
    return (Vec2){
        .x = a.x * s,
        .y = a.y * s,
    };
}
Vec3 _vec3_mul_s(Vec3 a, float s)
{
    return (Vec3){
        .x = a.x * s,
        .y = a.y * s,
        .z = a.z * s,
    };
}
Vec4 _vec4_mul_s(Vec4 a, float s)
{
    return (Vec4){
        .x = a.x * s,
        .y = a.y * s,
        .z = a.z * s,
        .w = a.w * s,
    };
}

Vec3 vec_cross(Vec3 a, Vec3 b)
{
    return (Vec3){ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
                   a.x * b.y - a.y * b.x };
}

Vec3 _vec3_from_vec4(Vec4 v) { return (Vec3){ .x = v.x, .y = v.y, .z = v.z }; }
Vec2 _vec2_from_vec4(Vec4 v) { return (Vec2){ .x = v.x, .y = v.y }; }

Vec3 _vec3_from_color(Color c)
{
    return (Vec3){
        .x = c.r / 255.f,
        .y = c.g / 255.f,
        .z = c.b / 255.f,
    };
}
Vec4 _vec4_from_color(Color c) { return (Vec4){ c.r, c.b, c.g, c.a }; }
Vec3 _vec3_from_vec2(Vec2 v, float z)
{
    return (Vec3){ .x = v.x, .y = v.y, .z = z };
}

Vec2 _vec2_saturate(Vec2 v)
{
    return (Vec2){
        fminf(v.x, 1),
        fminf(v.y, 1),
    };
}
Vec3 _vec3_saturate(Vec3 v)
{
    return (Vec3){
        fminf(v.x, 1),
        fminf(v.y, 1),
        fminf(v.z, 1),
    };
}
Vec4 _vec4_saturate(Vec4 v)
{
    return (Vec4){
        fminf(v.x, 1),
        fminf(v.y, 1),
        fminf(v.z, 1),
        fminf(v.w, 1),
    };
}
