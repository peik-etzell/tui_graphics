#include "math/mat.h"

#include "math/vec.h"

#include <math.h>
#include <stdio.h>

Vec2 mat2_mul_vec(const Mat2 *m, Vec2 v)
{
    return (Vec2){
        .x = m->m11 * v.x + m->m12 * v.y,
        .y = m->m21 * v.x + m->m22 * v.y,
    };
}
Vec3 mat3_mul_vec(const Mat3 *m, Vec3 v)
{
    return (Vec3){
        .x = m->m11 * v.x + m->m12 * v.y + m->m13 * v.z,
        .y = m->m21 * v.x + m->m22 * v.y + m->m23 * v.z,
        .z = m->m31 * v.x + m->m32 * v.y + m->m33 * v.z,
    };
}
Vec4 mat4_mul_vec(const Mat4 *m, Vec4 v)
{
    return (Vec4){
        .x = m->m11 * v.x + m->m12 * v.y + m->m13 * v.z + m->m14 * v.w,
        .y = m->m21 * v.x + m->m22 * v.y + m->m23 * v.z + m->m24 * v.w,
        .z = m->m31 * v.x + m->m32 * v.y + m->m33 * v.z + m->m34 * v.w,
        .w = m->m41 * v.x + m->m42 * v.y + m->m43 * v.z + m->m44 * v.w,
    };
}
Vec3 vec_tfm(const Mat4 *m, Vec3 v)
{
    return (Vec3){
        .x = m->m11 * v.x + m->m12 * v.y + m->m13 * v.z + m->m14,
        .y = m->m21 * v.x + m->m22 * v.y + m->m23 * v.z + m->m24,
        .z = m->m31 * v.x + m->m32 * v.y + m->m33 * v.z + m->m34,
    };
}

Vec3 vec_tfm_normal(const Mat4 *m, Vec3 v)
{
    return (Vec3){
        .x = m->m11 * v.x + m->m12 * v.y + m->m13 * v.z,
        .y = m->m21 * v.x + m->m22 * v.y + m->m23 * v.z,
        .z = m->m31 * v.x + m->m32 * v.y + m->m33 * v.z,
    };
}
float mat2_det(const Mat2 *m) { return m->m11 * m->m22 - m->m12 * m->m21; }

Mat2 mat2_inv(const Mat2 *m)
{
    float f = 1.f / mat2_det(m);
    return (Mat2){
        +m->m22 * f,
        -m->m12 * f,
        -m->m21 * f,
        +m->m11 * f,
    };
}
Mat3 mat3_from_rows(Vec3 r1, Vec3 r2, Vec3 r3)
{
    return (Mat3){
        r1.x, r1.y, r1.z, //
        r2.x, r2.y, r2.z, //
        r3.x, r3.y, r3.z, //
    };
}
Mat3 mat3_from_cols(Vec3 c1, Vec3 c2, Vec3 c3)
{
    return (Mat3){
        c1.x, c2.x, c3.x, //
        c1.y, c2.y, c3.y, //
        c1.z, c2.z, c3.z, //
    };
}

void tfm_set_translation(Mat4 *m, Vec3 t)
{
    m->m14 = t.x;
    m->m24 = t.y;
    m->m34 = t.z;
}

void mat3_pretty_print(const Mat3 *m)
{
    printf("%f, %f, %f\n", m->m11, m->m12, m->m13);
    printf("%f, %f, %f\n", m->m21, m->m22, m->m23);
    printf("%f, %f, %f\n", m->m31, m->m32, m->m33);
}

void mat4_pretty_print(const Mat4 *m)
{
    printf("%f, %f, %f, %f\n", m->m11, m->m12, m->m13, m->m14);
    printf("%f, %f, %f, %f\n", m->m21, m->m22, m->m23, m->m24);
    printf("%f, %f, %f, %f\n", m->m31, m->m32, m->m33, m->m34);
    printf("%f, %f, %f, %f\n", m->m41, m->m42, m->m43, m->m44);
}
Mat4 mat4_from_euler(float rx, float ry, float rz)
{
    float ca = cosf(rx);
    float cb = cosf(ry);
    float cg = cosf(rz);
    float sa = sinf(rx);
    float sb = sinf(ry);
    float sg = sinf(rz);

    return (Mat4){
        cb * cg,
        -cb * sg,
        sb,
        0, //
        ca * sg + cg * sa * sb,
        ca * cg - sa * sb * sg,
        -cb * sa,
        0, //
        sa * sg - ca * cg * sb,
        cg * sa + ca * sb * sg,
        ca * cb,
        0, //
        0,
        0,
        0,
        1, //
    };
}

