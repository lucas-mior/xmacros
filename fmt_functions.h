// SPDX-License-Identifier: AGPL
// Copyright (c) 2026 Lucas Mior

#include "cbase.h"

#if !defined(__INCLUDE_LEVEL__) || (__INCLUDE_LEVEL__ >= 1)
#if !defined(EXPAND_STRUCTS)
#error "EXPAND_STRUCTS is undefined"
#endif
#endif

static void print_primitive(void *pointer, enum Type type);

static void
dispatch_print(void *pointer,
               enum Type type, char *type_name,
               char *field_name, int32 nested) {
    if (type != TYPE_OTHER) {
        print_primitive(pointer, type);
        return;
    }

#undef STRUCT
#define STRUCT(TYPE)                                                 \
    if (strequal(type_name, #TYPE)) {                                \
        CAT(TYPE, _print)((TYPE *)pointer, field_name, nested);      \
        return;                                                      \
    }                                                                \
    if (strequal(type_name, #TYPE " *")) {                           \
        TYPE **ptr = (TYPE **)pointer;                               \
        CAT(TYPE, _print)(*ptr, field_name, nested);                 \
        return;                                                      \
    }

    EXPAND_STRUCTS
#undef STRUCT

    fprintf(stderr, "Unknown struct type: %s\n", type_name);
    exit(EXIT_FAILURE);
}

#define STRUCT(TYPE) TYPE *: CAT(TYPE, _print)((TYPE *)_v, _n, 0),

#define STRUCT_PRINT(VAR) do {                                       \
    void *_v = (VAR);                                                \
    char *_n = #VAR;                                                 \
    _Generic((VAR),                                                  \
        EXPAND_STRUCTS                                               \
        default: (void)0                                             \
    );                                                               \
} while (0)
