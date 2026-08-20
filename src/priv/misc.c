#include "msl/priv/misc.h"
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

char *vaprintf(const char fmt[static 1], va_list args)
{
    assert(fmt);

    va_list args_cpy;
    va_copy(args_cpy, args);
    int len = vsnprintf(NULL, 0, fmt, args_cpy);
    va_end(args_cpy);

    if (len < 0)
        return NULL;

    char *buf = malloc(len + 1);
    if (buf) {
        if (vsnprintf(buf, len + 1, fmt, args) < 0)
            goto err_cleanup;
    }

    return buf;

err_cleanup:
    free(buf);
    return NULL;
}

char *aprintf(const char fmt[static 1], ...)
{
    assert(fmt);

    va_list args;
    va_start(args, fmt);
    char *retval = vaprintf(fmt, args);
    va_end(args);

    return retval;
}
