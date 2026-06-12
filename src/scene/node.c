#include "scene/node.h"

#include "math/mat.h"
#include "util/buf.h"
#include "visual/mesh.h"

#include <stdint.h>
#include <stdlib.h>

Node *node_create()
{
    Node *n = malloc(sizeof(Node));
    *n = (Node){ 0 };
    n->tfm = MAT4_IDENTITY;
    return n;
}

void node_destroy(Node *node)
{
    if (!node)
        return;

    if (node->mesh)
    {
        mesh_destroy(*node->mesh);
        free(node->mesh);
    }
    for (uint32_t i = 0; i < node->children.size; ++i)
    {
        node_destroy(node->children.data[i]);
    }
    free(node->children.data);
    free(node);
}

Node *node_create_child(Node *node)
{
    Node *child = node_create();
    buf_push(node->children, child);
    return child;
}
