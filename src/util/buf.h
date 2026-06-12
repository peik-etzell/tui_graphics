#pragma once

#include <assert.h>

#define buf(T)                                                                 \
    struct                                                                     \
    {                                                                          \
        uint32_t size, capacity;                                               \
        T *data;                                                               \
    }

#define buf_resize(BUF, n)                                                     \
    do                                                                         \
    {                                                                          \
        assert((BUF).size <= n);                                               \
        (BUF).capacity = n;                                                    \
        (BUF).data = realloc((BUF).data, n * sizeof(*(BUF).data));             \
        assert((BUF).data);                                                    \
    } while (0)

#define buf_ensure_capacity(BUF, n)                                            \
    do                                                                         \
    {                                                                          \
        if ((BUF).capacity < n)                                                \
        {                                                                      \
            if ((BUF).capacity < 1)                                            \
                (BUF).capacity = 1;                                            \
            do                                                                 \
            {                                                                  \
                (BUF).capacity *= 2;                                           \
            } while ((BUF).capacity < n);                                      \
            buf_resize((BUF), (BUF).capacity);                                 \
        }                                                                      \
    } while (0)

#define buf_push(BUF, e)                                                       \
    do                                                                         \
    {                                                                          \
        buf_ensure_capacity((BUF), (BUF).size + 1);                            \
        (BUF).data[(BUF).size++] = (e);                                        \
    } while (0)

#define buf_pop(BUF) (BUF).data[--(BUF).size]
#define buf_clear(BUF)                                                         \
    do                                                                         \
    {                                                                          \
        (BUF).size = 0;                                                        \
    } while (0)
