#pragma once

#include "math/vec.h"

typedef struct
{
    float m11, m12;
    float m21, m22;
} Mat2;

typedef struct
{
    float m11, m12, m13;
    float m21, m22, m23;
    float m31, m32, m33;
} Mat3;

typedef struct
{
    float m11, m12, m13, m14;
    float m21, m22, m23, m24;
    float m31, m32, m33, m34;
    float m41, m42, m43, m44;
} Mat4;

#define MAT4_IDENTITY ((Mat4){ 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 })

#define mat_mulv(M, v)                                                         \
    _Generic((M),                                                              \
        Mat2 *: _mat2_mul_vec,                                                 \
        const Mat2 *: _mat2_mul_vec,                                           \
        Mat3 *: _mat3_mul_vec,                                                 \
        const Mat3 *: _mat3_mul_vec,                                           \
        Mat4 *: _mat4_mul_vec,                                                 \
        const Mat4 *: _mat4_mul_vec)(M, v)
#define mat_det(M)                                                             \
    _Generic((M), const Mat2 *: _mat2_det, const Mat3 *: _mat3_det)(M)
#define mat_inv(M)                                                             \
    _Generic((M),                                                              \
        Mat2 *: _mat2_inv,                                                     \
        const Mat2 *: _mat2_inv,                                               \
        const Mat3 *: _mat3_inv)(M)

Mat3 mat3_from_rows(Vec3 r1, Vec3 r2, Vec3 r3);
Mat3 mat3_from_cols(Vec3 c1, Vec3 c2, Vec3 c3);

float _mat2_det(const Mat2 *m);
Mat2 _mat2_inv(const Mat2 *m);
Mat3 _mat3_inv(const Mat3 *m);
Vec2 _mat2_mul_vec(const Mat2 *m, Vec2 v);
Vec3 _mat3_mul_vec(const Mat3 *m, Vec3 v);
Vec4 _mat4_mul_vec(const Mat4 *m, Vec4 v);
Mat4 mat4_mul(const Mat4 *m, const Mat4 *n);
Vec3 vec_tfm(const Mat4 *m, Vec3 v);
Vec3 vec_tfm_normal(const Mat4 *m, Vec3 v);
void tfm_set_translation(Mat4 *m, Vec3 t);

void mat3_pretty_print(const Mat3 *m);
void mat4_pretty_print(const Mat4 *m);

Mat4 mat4_from_euler(float rx, float ry, float rz);
Mat4 mat4_from_translation(Vec3 t);
Mat4 mat4_rx(float rx);
Mat4 mat4_ry(float ry);
Mat4 mat4_rz(float rz);
