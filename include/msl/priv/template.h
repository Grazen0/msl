#ifndef T
#error you need to define T
#endif

#ifndef SUFFIX
#define SUFFIX T
#endif

#ifndef T_deinit
#define T_deinit(X) \
    do {            \
    } while (0)
#endif

#ifndef T_clone
#define T_clone(X) X
#endif

#ifndef T_eq
#define T_eq(A, B) ((A) == (B))
#endif

#ifndef T_lt
#define T_lt(A, B) ((A) < (B))
#endif

#ifndef T_hash
#include <stddef.h>
#define T_hash(X) ((size_t)(X))
#endif
