#include "fs/obj.h"
#include "geom/box.h"
#include "geom/sphere.h"
#include "geom/square.h"
#include "math/mat.h"
#include "math/vec.h"
#include "scene/graph.h"
#include "scene/node.h"
#include "util/units.h"
#include "visual/color.h"
#include "visual/mesh.h"
#include "visual/term.h"

#include <bits/time.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

volatile sig_atomic_t status = 0;

static void catch_sigterm(int signo) { status = signo; }

int main(int argc, char *argv[])
{
    if (signal(SIGINT, catch_sigterm))
    {
        fprintf(stderr, "An error occurred while setting a signal handler\n");
        exit(1);
    }

    Scene *s = scene_create();
    s->light = (Vec3){ 5, -10, 10 };
    s->light_color = vec_mul(to_vec3(COLOR_WHITE), 5.f);

    // Floor
    {
        Node *floor = node_create_child(s->root);
        floor->mesh = square_create(MAT4_IDENTITY, 10, 10, (Mat){ COLOR_RED });

        Mat4 T = mat4_from_translation((Vec3){ 0, 3.5, 20 });
        Mat4 R = mat4_rx(deg(90));
        floor->tfm = mat4_mul(&T, &R);
    }

    // Box
    {
        Node *box = node_create_child(s->root);
        box->mesh = box_create(1.5, 1.5, 1.5, (Mat){ COLOR_GREEN });

        Mat4 T = mat4_from_translation((Vec3){ 4, 2.75, 20 });
        Mat4 R = mat4_ry(deg(60));
        box->tfm = mat4_mul(&T, &R);
    }

    // Sphere
    {
        Node *sphere = node_create_child(s->root);
        sphere->mesh = sphere_create(1, (Mat){ COLOR_YELLOW }, 3);

        sphere->tfm = mat4_from_translation((Vec3){ -4, 2.5, 20 });
    }

    // Cow
    Node *cow = node_create_child(s->root);
    cow->mesh = obj_parse_f("data/cow.obj");
    cow->tfm = mat4_rz(deg(180));
    tfm_set_translation(&cow->tfm, (Vec3){ 0, 0, .z = 20 });

    const float target_ft = 1.f / 24;
    struct timespec last_render, pre_render, post_render;

    uint32_t tri_count = scene_tri_count(s);

    {
        struct termios t;
        tcgetattr(STDIN_FILENO, &t);
        t.c_lflag &= ~ECHO;   // No echo
        t.c_lflag &= ~ICANON; // Non-canonical mode
        t.c_cc[VMIN] = 0;     // Polling read
        t.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &t);
    }

    float cow_rot_speed = deg(45);
    while (status != SIGINT)
    {
        {
            char c;
            while (read(STDIN_FILENO, &c, 1) == 1)
            {
                if (c == 'k')
                    cow_rot_speed *= 1.1f;
                else if (c == 'j')
                    cow_rot_speed /= 1.1f;
                else if (c == ' ')
                    cow_rot_speed *= -1;
            }
        }

        clock_gettime(CLOCK_MONOTONIC, &pre_render);
        float dt = (pre_render.tv_sec - last_render.tv_sec) +
                   (pre_render.tv_nsec - last_render.tv_nsec) * 1e-9f;

        last_render = pre_render;

        Mat4 R = mat4_ry(cow_rot_speed * dt);
        cow->tfm = mat4_mul(&cow->tfm, &R);

        scene_update(s, dt);
        scene_draw(s);

        clock_gettime(CLOCK_MONOTONIC, &post_render);

        // Debug info
        {
            term_bg(COLOR_BLACK);
            term_move(0, 0);

            float ft_ms = (post_render.tv_sec - pre_render.tv_sec) * 1000 +
                          (post_render.tv_nsec - pre_render.tv_nsec) * 1e-6f;
            printf("ft: %.1f ms, render: %.1f ms", dt * 1000, ft_ms);
            term_line_down();
            printf("tris: %d", tri_count);
            fflush(stdout);
        }

        pre_render.tv_nsec += 1e9f * target_ft;
        while (pre_render.tv_nsec >= 1e9f)
        {
            pre_render.tv_nsec -= 1e9f;
            pre_render.tv_sec++;
        }

        while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &pre_render,
                               0) != 0)
            ;
    }

    scene_destroy(s);

    return 0;
}
