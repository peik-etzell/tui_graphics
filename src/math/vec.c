#include "math/vec.h"

#include "output/color.h"

#include <math.h>

Vec4 vec4_from_vec3(Vec3 v, float w)
{
    return (Vec4){ .x = v.x, .y = v.y, .z = v.z, .w = w };
}

float vec_dot2(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }
float vec_dot3(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
float vec_dot4(Vec4 a, Vec4 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

Vec2 vec_sub2(Vec2 a, Vec2 b)
{
    return (Vec2){
        .x = a.x - b.x,
        .y = a.y - b.y,
    };
}
Vec3 vec_sub3(Vec3 a, Vec3 b)
{
    return (Vec3){
        .x = a.x - b.x,
        .y = a.y - b.y,
        .z = a.z - b.z,
    };
}
Vec4 vec_sub4(Vec4 a, Vec4 b)
{
    return (Vec4){
        .x = a.x - b.x,
        .y = a.y - b.y,
        .z = a.z - b.z,
        .w = a.w - b.w,
    };
}

Vec2 vec_add2(Vec2 a, Vec2 b)
{
    return (Vec2){
        .x = a.x + b.x,
        .y = a.y + b.y,
    };
}
Vec3 vec_add3(Vec3 a, Vec3 b)
{
    return (Vec3){
        .x = a.x + b.x,
        .y = a.y + b.y,
        .z = a.z + b.z,
    };
}
Vec4 vec_add4(Vec4 a, Vec4 b)
{
    return (Vec4){
        .x = a.x + b.x,
        .y = a.y + b.y,
        .z = a.z + b.z,
        .w = a.w + b.w,
    };
}

Vec2 vec_mul_vec2(Vec2 a, Vec2 b)
{
    return (Vec2){
        .x = a.x * b.x,
        .y = a.y * b.y,
    };
}
Vec3 vec_mul_vec3(Vec3 a, Vec3 b)
{
    return (Vec3){
        .x = a.x * b.x,
        .y = a.y * b.y,
        .z = a.z * b.z,
    };
}
Vec4 vec_mul_vec4(Vec4 a, Vec4 b)
{
    return (Vec4){
        .x = a.x * b.x,
        .y = a.y * b.y,
        .z = a.z * b.z,
        .w = a.w * b.w,
    };
}

Vec2 vec_mul_s2(Vec2 a, float s)
{
    return (Vec2){
        .x = a.x * s,
        .y = a.y * s,
    };
}
Vec3 vec_mul_s3(Vec3 a, float s)
{
    return (Vec3){
        .x = a.x * s,
        .y = a.y * s,
        .z = a.z * s,
    };
}
Vec4 vec_mul_s4(Vec4 a, float s)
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

Vec3 vec3_from_vec4(Vec4 v) { return (Vec3){ .x = v.x, .y = v.y, .z = v.z }; }
Vec2 vec2_from_vec4(Vec4 v) { return (Vec2){ .x = v.x, .y = v.y }; }

static void foo()
{
    Vec3 v;
    float s;
    Vec3 a = vec_mul(v, s);
}
Vec3 vec3_from_color(Color c)
{
    return (Vec3){
        .x = c.r / 255.f,
        .y = c.g / 255.f,
        .z = c.b / 255.f,
    };
}
Vec4 vec4_from_color(Color c) { return (Vec4){ c.r, c.b, c.g, c.a }; }
Vec3 vec3_from_vec2(Vec2 v, float z)
{
    return (Vec3){ .x = v.x, .y = v.y, .z = z };
}

Vec2 vec2_saturate(Vec2 v)
{
    return (Vec2){
        fminf(v.x, 1),
        fminf(v.y, 1),
    };
}
Vec3 vec3_saturate(Vec3 v)
{
    return (Vec3){
        fminf(v.x, 1),
        fminf(v.y, 1),
        fminf(v.z, 1),
    };
}
Vec4 vec4_saturate(Vec4 v)
{
    return (Vec4){
        fminf(v.x, 1),
        fminf(v.y, 1),
        fminf(v.z, 1),
        fminf(v.w, 1),
    };
}
