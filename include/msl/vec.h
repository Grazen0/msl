#include "priv/common.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "priv/template.h"

#ifndef VEC_INIT_CAPACITY
#define VEC_INIT_CAPACITY 32
#endif

// helpers
#define vec_t __MSL_CAT3(vec_, SUFFIX, _t)
#define vec_(NAME) __MSL_CAT4(vec_, SUFFIX, _, NAME)

#define vec_foreach(VEC, X) \
    for (T *X = (VEC).items; X < (VEC).items + (VEC).len; ++X)

typedef struct {
    T *items;
    size_t len;
    size_t capacity;
} vec_t;

vec_t(vec_(init))(void);
vec_t(vec_(with_capacity))(size_t init_capacity);
void(vec_(deinit))(vec_t *vec);
vec_t(vec_(clone))(const vec_t vec[static 1]);
bool(vec_(eq))(const vec_t vec[static 1], const vec_t other[static 1]);
vec_t(vec_(move))(vec_t vec[static 1]);
void(vec_(reserve))(vec_t vec[static 1], size_t capacity);
void(vec_(push))(vec_t vec[static 1], T val);
void(vec_(insert))(vec_t vec[static 1], size_t idx, T val);
void(vec_(pop))(vec_t vec[static 1]);

#ifdef MSL_IMPLEMENT

vec_t(vec_(init))(void)
{
    return (vec_t){
        .items = NULL,
        .len = 0,
        .capacity = 0,
    };
}

vec_t(vec_(with_capacity))(size_t init_capacity)
{
    init_capacity = round_up_pow2(init_capacity);

    vec_t vec = {0};
    vec.items = calloc(init_capacity, sizeof(*vec.items));
    assert(vec.items);
    vec.len = 0;
    vec.capacity = init_capacity;

    return vec;
}

void(vec_(deinit))(vec_t *vec)
{
    if (vec) {
        vec_foreach(*vec, x) T_deinit(x);
        free(vec->items);
        *vec = (vec_t){0};
    }
}

vec_t(vec_(clone))(const vec_t vec[static 1])
{
    assert(vec);

    size_t capacity = round_up_pow2(vec->len);
    T *items = calloc(capacity, sizeof(*items));

    for (size_t i = 0; i < vec->len; ++i)
        items[i] = T_clone(vec->items[i]);

    return (vec_t){
        .items = items,
        .len = vec->len,
        .capacity = capacity,
    };
}

bool(vec_(eq))(const vec_t vec[static 1], const vec_t other[static 1])
{
    if (vec->len != other->len)
        return false;

    for (size_t i = 0; i < vec->len; ++i) {
        if (!T_eq(vec->items[i], other->items[i]))
            return false;
    }

    return true;
}

vec_t(vec_(move))(vec_t vec[static 1])
{
    assert(vec);

    vec_t retval = *vec;
    *vec = vec_(init)();
    return retval;
}

void(vec_(reserve))(vec_t vec[static 1], size_t capacity)
{
    assert(vec);

    if (vec->capacity >= capacity)
        return;

    size_t new_capacity = capacity;
    if (new_capacity < VEC_INIT_CAPACITY)
        new_capacity = VEC_INIT_CAPACITY;

    new_capacity = round_up_pow2(new_capacity);

    T *new_items = realloc(vec->items, new_capacity * sizeof(*new_items));
    assert(new_items);

    vec->items = new_items;
    vec->capacity = new_capacity;
}

void(vec_(push))(vec_t vec[static 1], T val)
{
    assert(vec);

    vec_(reserve)(vec, vec->len + 1);
    vec->items[vec->len++] = val;
}

void(vec_(insert))(vec_t vec[static 1], size_t idx, T val)
{
    assert(vec);

    vec_(reserve)(vec, vec->len + 1);
    memmove(vec->items + idx + 1, vec->items + idx, vec->len - idx);
    vec->items[idx] = val;
}

void(vec_(pop))(vec_t vec[static 1])
{
    assert(vec);
    assert(vec->len);
    T_deinit(&vec->items[--vec->len]);
}

#endif

#undef vec_t
#include "priv/finalize.h"
