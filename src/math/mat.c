#include "math/mat.h"

#include "math/vec.h"

#include <math.h>
#include <stdio.h>

Vec2 _mat2_mul_vec(const Mat2 *m, Vec2 v)
{
    return (Vec2){
        .x = m->m11 * v.x + m->m12 * v.y,
        .y = m->m21 * v.x + m->m22 * v.y,
    };
}
Vec3 _mat3_mul_vec(const Mat3 *m, Vec3 v)
{
    return (Vec3){
        .x = m->m11 * v.x + m->m12 * v.y + m->m13 * v.z,
        .y = m->m21 * v.x + m->m22 * v.y + m->m23 * v.z,
        .z = m->m31 * v.x + m->m32 * v.y + m->m33 * v.z,
    };
}
Vec4 _mat4_mul_vec(const Mat4 *m, Vec4 v)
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

float _mat2_det(const Mat2 *m) { return m->m11 * m->m22 - m->m12 * m->m21; }

Mat2 _mat2_inv(const Mat2 *m)
{
    float f = 1.f / _mat2_det(m);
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
Mat4 mat4_rx(float rx)
{
    float ca = cosf(rx);
    float sa = sinf(rx);

    return (Mat4){
        1, 0,  0,   0, //
        0, ca, -sa, 0, //
        0, sa, ca,  0, //
        0, 0,  0,   1, //
    };
}
Mat4 mat4_ry(float ry)
{
    float cb = cosf(ry);
    float sb = sinf(ry);

    return (Mat4){
        cb,  0, sb, 0, //
        0,   1, 0,  0, //
        -sb, 0, cb, 0, //
        0,   0, 0,  1, //
    };
}

Mat4 mat4_rz(float rz)
{
    float cg = cosf(rz);
    float sg = sinf(rz);

    return (Mat4){
        cg, -sg, 0, 0, //
        sg, cg,  0, 0, //
        0,  0,   1, 0, //
        0,  0,   0, 1, //
    };
}

Mat4 mat4_mul(const Mat4 *m, const Mat4 *n)
{
    return (Mat4){
        .m11 = (m->m11 * n->m11) + (m->m12 * n->m21) + (m->m13 * n->m31) +
               (m->m14 * n->m41),
        .m12 = (m->m11 * n->m12) + (m->m12 * n->m22) + (m->m13 * n->m32) +
               (m->m14 * n->m42),
        .m13 = (m->m11 * n->m13) + (m->m12 * n->m23) + (m->m13 * n->m33) +
               (m->m14 * n->m43),
        .m14 = (m->m11 * n->m14) + (m->m12 * n->m24) + (m->m13 * n->m34) +
               (m->m14 * n->m44),

        .m21 = (m->m21 * n->m11) + (m->m22 * n->m21) + (m->m23 * n->m31) +
               (m->m24 * n->m41),
        .m22 = (m->m21 * n->m12) + (m->m22 * n->m22) + (m->m23 * n->m32) +
               (m->m24 * n->m42),
        .m23 = (m->m21 * n->m13) + (m->m22 * n->m23) + (m->m23 * n->m33) +
               (m->m24 * n->m43),
        .m24 = (m->m21 * n->m14) + (m->m22 * n->m24) + (m->m23 * n->m34) +
               (m->m24 * n->m44),

        .m31 = (m->m31 * n->m11) + (m->m32 * n->m21) + (m->m33 * n->m31) +
               (m->m34 * n->m41),
        .m32 = (m->m31 * n->m12) + (m->m32 * n->m22) + (m->m33 * n->m32) +
               (m->m34 * n->m42),
        .m33 = (m->m31 * n->m13) + (m->m32 * n->m23) + (m->m33 * n->m33) +
               (m->m34 * n->m43),
        .m34 = (m->m31 * n->m14) + (m->m32 * n->m24) + (m->m33 * n->m34) +
               (m->m34 * n->m44),

        .m41 = (m->m41 * n->m11) + (m->m42 * n->m21) + (m->m43 * n->m31) +
               (m->m44 * n->m41),
        .m42 = (m->m41 * n->m12) + (m->m42 * n->m22) + (m->m43 * n->m32) +
               (m->m44 * n->m42),
        .m43 = (m->m41 * n->m13) + (m->m42 * n->m23) + (m->m43 * n->m33) +
               (m->m44 * n->m43),
        .m44 = (m->m41 * n->m14) + (m->m42 * n->m24) + (m->m43 * n->m34) +
               (m->m44 * n->m44),
    };
}
Mat4 mat4_from_translation(Vec3 t)
{
    Mat4 M = MAT4_IDENTITY;
    tfm_set_translation(&M, t);
    return M;
}
