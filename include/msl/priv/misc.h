#ifndef MSL_MISC_H
#define MSL_MISC_H

#include <stdarg.h>

char *vaprintf(const char fmt[static 1], va_list args);

char *aprintf(const char fmt[static 1], ...);

#endif
