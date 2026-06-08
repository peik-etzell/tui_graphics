#pragma once

#include "math/mat.h"
#include "math/vec.h"

typedef struct
{
    Mat4 view;
    Mat4 proj;
} Camera;

typedef struct
{
    Vec3 light;
    Vec3 light_color;
    Mat4 world_to_screen;
} Scene;

Mat4 create_projection(float fov, float aspect_ratio);
