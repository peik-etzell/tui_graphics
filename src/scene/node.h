#pragma once

#include "math/mat.h"
#include "visual/mesh.h"
#include "util/buf.h"

typedef struct Node Node;
struct Node
{
    Mat4 tfm;
    Mesh *mesh;
    buf(Node *) children;
};

Node *node_create();
Node *node_create_child(Node *node);
void node_destroy(Node *node);
