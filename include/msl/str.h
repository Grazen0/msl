#ifndef MSL_STR_H
#define MSL_STR_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef STR_INIT_CAPACITY
#define STR_INIT_CAPACITY 31
#endif

typedef struct str_t {
    char *data;
    size_t len;
    size_t capacity;
} str_t;

str_t str_init(void);

str_t str_from_cstr(const char src[static 1]);

void str_reserve(str_t s[static 1], size_t capacity);

void str_push(str_t s[static 1], char c);

void str_push_cstr(str_t s[static 1], const char src[static 1]);

void str_push_fmt(str_t s[static 1], const char fmt[static 1], ...);

void str_push_vfmt(str_t s[static 1], const char fmt[static 1], va_list args);

char str_pop(str_t s[static 1]);

#endif
