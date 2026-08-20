#include "msl/str.h"
#include "msl/priv/common.h"
#include "msl/priv/misc.h"
#include <assert.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

str_t str_init(void)
{
    char *data = calloc(STR_INIT_CAPACITY + 1, sizeof(*data));
    assert(data);

    return (str_t){
        .data = data,
        .len = 0,
        .capacity = STR_INIT_CAPACITY,
    };
}

str_t str_from_cstr(const char src[static 1])
{
    assert(src);

    size_t len = strlen(src);
    size_t init_capacity = round_up_pow2(len + 1) - 1;

    char *data = malloc(init_capacity + 1);
    assert(data);

    memcpy(data, src, len + 1);

    return (str_t){
        .data = data,
        .len = len,
        .capacity = init_capacity,
    };
}

void str_deinit(str_t *s)
{
    if (s) {
        free(s->data);
        *s = (str_t){0};
    }
}

static void str_assert_valid(const str_t *s)
{
    assert(s);
    assert(s->len <= s->capacity);
    assert(s->data[s->len] == 0);
}

str_t str_clone(const str_t s[static 1])
{
    str_assert_valid(s);

    size_t capacity = round_up_pow2(s->len + 1) - 1;
    char *data = malloc(capacity + 1);
    assert(data);

    memcpy(data, s->data, s->len + 1);
    return (str_t){
        .data = data,
        .len = s->len,
        .capacity = capacity,
    };
}

void str_reserve(str_t s[static 1], size_t capacity)
{
    str_assert_valid(s);

    if (s->capacity >= capacity)
        return;

    capacity = round_up_pow2(capacity + 1) - 1;
    char *new_data = realloc(s->data, capacity + 1);
    assert(new_data);

    s->data = new_data;
    s->capacity = capacity;
}

static inline void str_ensure_terminator(str_t s[static 1])
{
    assert(s);
    assert(s->len <= s->capacity);

    s->data[s->len] = 0;
}

void str_push(str_t s[static 1], char c)
{
    str_assert_valid(s);

    str_reserve(s, s->len);
    s->data[s->len++] = c;
    str_ensure_terminator(s);
}

void str_push_cstr(str_t s[static 1], const char src[static 1])
{
    str_assert_valid(s);

    size_t len = strlen(src);
    str_reserve(s, s->len + len);

    memcpy(s->data + s->len, src, len);
    str_ensure_terminator(s);
}

void str_push_fmt(str_t s[static 1], const char fmt[static 1], ...)
{
    va_list args;
    va_start(args, fmt);
    str_push_vfmt(s, fmt, args);
    va_end(args);
}

void str_push_vfmt(str_t s[static 1], const char fmt[static 1], va_list args)
{
    str_assert_valid(s);

    char *buf = vaprintf(fmt, args);
    assert(buf);

    str_push_cstr(s, buf);
    free(buf);
}

char str_pop(str_t s[static 1])
{
    str_reserve(s, s->len);
    assert(s->len > 0);

    char retval = s->data[--s->len];
    str_ensure_terminator(s);
    return retval;
}
