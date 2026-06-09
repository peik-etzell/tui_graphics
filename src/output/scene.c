#include "scene.h"

#include "math/mat.h"

#include <math.h>

Mat4 create_projection(float fov, float aspect_ratio)
{
    float f = 1 / tanf(fov * 0.5f);
    Mat4 P = { 0 };

    P.m11 = 1 / aspect_ratio;
    P.m22 = 1;
    P.m33 = 1 / f;

    P.m44 = 1;

    return P;
}
