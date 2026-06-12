#pragma once

#include <stdio.h>

#define arrlen(a) (sizeof a / sizeof a[0])
#define DIE(msg)                                                               \
    {                                                                          \
        fprintf(stderr, "FATAL: %s\n", msg);                                   \
    }
