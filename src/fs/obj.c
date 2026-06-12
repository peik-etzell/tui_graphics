#include "obj.h"

#include "math/vec.h"
#include "util/buf.h"
#include "visual/color.h"
#include "visual/mesh.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int parse_vec3(const char *str, Vec3 *v)
{
    char *d;
    float x = strtof(str, &d);
    if (str == d)
        return 0;
    str = d;
    float y = strtof(str, &d);
    if (str == d)
        return 0;
    str = d;
    float z = strtof(str, &d);
    if (str == d)
        return 0;

    *v = (Vec3){ x, y, z };
    return 1;
}

Mesh obj_parse(FILE *f)
{
    char *line = 0;
    size_t size = 0;
    ssize_t nread;

    buf(Vec3) vertices = { 0 };
    buf(Vec3) normals = { 0 };
    buf(Tri) faces = { 0 };

    while ((nread = getline(&line, &size, f)) != -1)
    {
        char *c = line;
        // printf("read line: %s", line);
        int retry = 1;
        while (retry)
        {
            retry = 0;

            switch (c[0])
            {
                case 'v':
                {
                    switch (c[1])
                    {
                        // v: vertex
                        case ' ':
                        {
                            Vec3 v;
                            float w;
                            int nread = sscanf(c, "v %f %f %f %f", &v.x, &v.y,
                                               &v.z, &w);

                            if (nread >= 4)
                                v = vec_mul(v, 1.f / w);

                            buf_push(vertices, v);

                            break;
                        }

                        // vn: vertex normal
                        case 'n':
                        {
                            Vec3 n;
                            int nread =
                                sscanf(c, "vn %f %f %f", &n.x, &n.y, &n.z);

                            if (nread >= 3)
                                buf_push(normals, n);

                            break;
                        }
                    }

                    break;
                }

                case 'f':
                {
                    Tri face;
                    int nread =
                        sscanf(c, "f %d %d %d", &face.a, &face.b, &face.c);

                    face.a--;
                    face.b--;
                    face.c--;

                    if (nread == 3)
                    {
                        buf_push(faces, face);
                    }

                    break;
                }

                case '\n':
                case '\0':
                case '#':
                    break;

                case ' ':
                    retry = 1;
                    c++;
                    break;

                default:
                    break;
            }
        }
    }

    free(line);

    Mat *mats = malloc(sizeof(Mat));
    mats[0] = (Mat){
        .diffuse = COLOR_WHITE,
    };

    buf(Vert) mesh_verts = { 0 };
    buf(Tri) tris = { 0 };

    for (uint32_t i = 0; i < faces.size; ++i)
    {
        Tri f = faces.data[i];

        if (f.c >= vertices.size)
        {
            printf("f %d %d %d > %d\n", f.a, f.b, f.c, vertices.size);
            exit(1);
        }
        assert(f.a < vertices.size);
        assert(f.b < vertices.size);
        assert(f.c < vertices.size);

        Vec3 a = vertices.data[f.a];
        Vec3 b = vertices.data[f.b];
        Vec3 c = vertices.data[f.c];
        Vec3 normal = vec_normalize(vec_cross(vec_sub(b, a), vec_sub(c, a)));

        uint32_t vi = mesh_verts.size;

        buf_push(mesh_verts, ((Vert){
                                 .p = a,
                                 .n = normal,
                                 .mat = 0,
                             }));
        buf_push(mesh_verts, ((Vert){
                                 .p = b,
                                 .n = normal,
                                 .mat = 0,
                             }));
        buf_push(mesh_verts, ((Vert){
                                 .p = c,
                                 .n = normal,
                                 .mat = 0,
                             }));

        buf_push(tris, ((Tri){
                           vi + 0,
                           vi + 1,
                           vi + 2,
                       }));
    }

    free(vertices.data);
    free(faces.data);
    free(normals.data);

    return (Mesh){
        .mats_size = 1,
        .mats = mats,

        .verts_size = mesh_verts.size,
        .verts = mesh_verts.data,

        .tris_size = tris.size,
        .tris = tris.data,
    };
}
Mesh *obj_parse_f(const char *f)
{
    Mesh *m = malloc(sizeof(Mesh));

    FILE *file = fopen(f, "r");
    *m = obj_parse(file);
    fclose(file);

    return m;
}
