// SPDX-License-Identifier: AGPL
// Copyright (c) 2026 Lucas Mior

#define CBASE_IMPLEMENT
#include "cbase.h"

#if defined(__INCLUDE_LEVEL__) && (__INCLUDE_LEVEL__ == 0)
#define TESTING_xstructs 1
#elif !defined(TESTING_xstructs)
#define TESTING_xstructs 0
#endif

#if !defined(XSTRUCT_UTILS)
#define XSTRUCT_UTILS

typedef struct StructFormat {
    char *struct_name;
    int32 struct_name_len;
    int32 num_members;
    int32 struct_size;
    int32 packed_size;
    int32 *offsets;
    int32 *sizes;
    int32 *array_lens;
    char **names;
    char **types;
    enum Type *type_ids;
} StructFormat;

static void
print_buffer(uchar *buffer, int64 size) {
    for (int64 j = 0; j < size; j += 1) {
        fmt_printf(" %02x", buffer[j]);
    }
    return;
}

static void
dispatch_print(void *pointer, enum Type type, char *type_name,
               char *name, int32 nested);

static void
print_primitive(void *pointer, enum Type type) {
    switch (type) {
    case TYPE_BOOL:
        fmt_printf("%s\n",     *(bool *)pointer ? "true" : "false"); break;
    case TYPE_CHAR:
        fmt_printf("'%c'\n",   *(char *)pointer);                    break;
    case TYPE_SCHAR:
        fmt_printf("%d\n",     *(schar *)pointer);                   break;
    case TYPE_UCHAR:
        fmt_printf("%u\n",     *(uchar *)pointer);                   break;
    case TYPE_SHORT:
        fmt_printf("%d\n",     *(short *)pointer);                   break;
    case TYPE_USHORT:
        fmt_printf("%u\n",     *(ushort *)pointer);                  break;
    case TYPE_INT:
        fmt_printf("%d\n",     *(int *)pointer);                     break;
    case TYPE_UINT:
        fmt_printf("%u\n",     *(uint *)pointer);                    break;
    case TYPE_LONG:
        fmt_printf("%lld\n",   (llong)*(long *)pointer);             break;
    case TYPE_ULONG:
        fmt_printf("%llu\n",    (ullong)*(ulong *)pointer);          break;
    case TYPE_LLONG:
        fmt_printf("%lld\n",   *(llong *)pointer);                   break;
    case TYPE_ULLONG:
        fmt_printf("%llu\n",   *(ullong *)pointer);                  break;
    case TYPE_FLOAT:
        fmt_printf("%f\n",     (double)*(float *)pointer);           break;
    case TYPE_DOUBLE:
        fmt_printf("%f\n",     *(double *)pointer);                  break;
    case TYPE_CHARP:
        fmt_printf("\"%s\"\n", *(char **)pointer);                   break;
    case TYPE_VOIDP:
        fmt_printf("%p\n",     *(void **)pointer);                   break;
    case TYPE_OTHER:
    default:
        error("Unhandled primitive type ID.\n");
        exit(EXIT_FAILURE);
    }
    return;
}
#endif

#if TESTING_xstructs
#define STRUCT_NAME ExampleStruct
#define STRUCT_FIELDS                                                          \
    XX(char, ic)                                                               \
    XX(uchar, uc)                                                              \
    XX(signed short, is)                                                       \
    XX(ushort, us)                                                             \
    XX(int, ii)                                                                \
    XX(uint, ui)                                                               \
    XX(long, il)                                                               \
    XX(ulong, ul)                                                              \
    XX(float, f, 10)                                                           \
    XX(double, d)
#endif

#define X_STRUCT_2(L, R)    L R;
#define X_STRUCT_3(L, R, N) L R[N];

#define X_OFF_2(L, R)     offsetof(STRUCT_NAME, R),
#define X_OFF_3(L, R, N)  offsetof(STRUCT_NAME, R),

#define X_SIZE_2(L, R)      SIZEOF(((STRUCT_NAME*)0)->R),
#define X_SIZE_3(L, R, N)   SIZEOF(((STRUCT_NAME*)0)->R),

#define X_ALEN_2(L, R)      0,
#define X_ALEN_3(L, R, N)   N,

#define X_NAME_2(L, R)      #R,
#define X_NAME_3(L, R, N)   #R,

#define X_TYPE_2(L, R)      #L,
#define X_TYPE_3(L, R, N)   #L,

#define X_TID_2(L, R)       TYPEID(((STRUCT_NAME*)0)->R),
#define X_TID_3(L, R, N)    TYPEID(((STRUCT_NAME*)0)->R[0]),

typedef struct STRUCT_NAME {
    #define XX(...) SELECT_ON_NUM_ARGS(X_STRUCT_, __VA_ARGS__)
    STRUCT_FIELDS
    #undef XX
} STRUCT_NAME;

static const StructFormat CAT(STRUCT_NAME, _fmt) = {
    .struct_name = QUOTE(STRUCT_NAME),
    .struct_name_len = STRLIT_LEN(QUOTE(STRUCT_NAME)),
    .num_members = (
        #define X_C2(L, R) 1 +
        #define X_C3(L, R, N) 1 +
        #define XX(...) SELECT_ON_NUM_ARGS(X_C, __VA_ARGS__)
        STRUCT_FIELDS
        #undef XX
        #undef X_C2
        #undef X_C3
        0),
    .struct_size = SIZEOF(STRUCT_NAME),
    .packed_size = (
        #define X_P2(L, R) SIZEOF(((STRUCT_NAME*)0)->R) +
        #define X_P3(L, R, N) SIZEOF(((STRUCT_NAME*)0)->R) +
        #define XX(...) SELECT_ON_NUM_ARGS(X_P, __VA_ARGS__)
        STRUCT_FIELDS
        #undef XX
        #undef X_P2
        #undef X_P3
        0),
    .offsets = (int32[]){
        #define XX(...) SELECT_ON_NUM_ARGS(X_OFF_, __VA_ARGS__)
        STRUCT_FIELDS
        #undef XX
    },
    .sizes = (int32[]){
        #define XX(...) SELECT_ON_NUM_ARGS(X_SIZE_, __VA_ARGS__)
        STRUCT_FIELDS
        #undef XX
    },
    .array_lens = (int32[]){
        #define XX(...) SELECT_ON_NUM_ARGS(X_ALEN_, __VA_ARGS__)
        STRUCT_FIELDS
        #undef XX
    },
    .names = (char *[]){
        #define XX(...) SELECT_ON_NUM_ARGS(X_NAME_, __VA_ARGS__)
        STRUCT_FIELDS
        #undef XX
    },
    .types = (char *[]){
        #define XX(...) SELECT_ON_NUM_ARGS(X_TYPE_, __VA_ARGS__)
        STRUCT_FIELDS
        #undef XX
    },
    .type_ids = (enum Type []){
        #define XX(...) SELECT_ON_NUM_ARGS(X_TID_, __VA_ARGS__)
        STRUCT_FIELDS
        #undef XX
    },
};

static void UNUSED
CAT(STRUCT_NAME, _print)(STRUCT_NAME *structure, char *name, int32 nested) {
    if (structure == NULL) {
        fmt_printf("NULL\n");
        return;
    }
    if (nested == 0) {
        fmt_printf(GREEN(QUOTE(STRUCT_NAME))" %s = ", name);
    }
    fmt_printf("{\n");

    #define X_PR2(L, R)                                                        \
        for (int32 j = 0; j <= nested; j += 1) {                               \
            fmt_printf("\t");                                                  \
        }                                                                      \
        fmt_printf(GREEN(#L)" " #R " = ");                                     \
        dispatch_print(&structure->R, TYPEID(structure->R), #L, #R, nested + 1);

    #define X_PR3(L, R, N)                                                     \
        for (int32 i = 0; i < N; i += 1) {                                     \
            char buf[128];                                                     \
            for (int32 j = 0; j <= nested; j += 1) {                           \
                fmt_printf("\t");                                              \
            }                                                                  \
            fmt_snprintf(buf, SIZEOF(buf), "%s[%d]", #R, i);                   \
            fmt_printf(GREEN(#L)" " #R "[%d] = ", i);                          \
            dispatch_print(&structure->R[i], TYPEID(structure->R[0]), #L,      \
                           buf, nested + 1);                                   \
        }

    #define XX(...) SELECT_ON_NUM_ARGS(X_PR, __VA_ARGS__)
    STRUCT_FIELDS
    #undef XX
    #undef X_PR2
    #undef X_PR3

    for (int32 j = 0; j < nested; j += 1) {
        fmt_printf("\t");
    }
    fmt_printf("}\n");

    if (nested == 0) {
        fmt_printf("\n");
    }
    return;
}

static int64 UNUSED
CAT(STRUCT_NAME, _pack)(STRUCT_NAME *structure, uchar *buffer) {
    int64 pos = 0;

    #define X_PK2(L, R)                                                        \
        memcpy64(buffer + pos, &structure->R, SIZEOF(structure->R));           \
        pos += SIZEOF(structure->R);
    #define X_PK3(L, R, N)                                                     \
        memcpy64(buffer + pos, structure->R, SIZEOF(structure->R));            \
        pos += SIZEOF(structure->R);
    #define XX(...) SELECT_ON_NUM_ARGS(X_PK, __VA_ARGS__)

    STRUCT_FIELDS

    #undef XX
    #undef X_PK2
    #undef X_PK3
    return pos;
}

static int64 UNUSED
CAT(STRUCT_NAME, _unpack)(uchar *buffer, STRUCT_NAME *structure) {
    int64 pos = 0;

    #define X_UP2(L, R)                                                        \
        memcpy64(&structure->R, buffer + pos, SIZEOF(structure->R));           \
        pos += SIZEOF(structure->R);
    #define X_UP3(L, R, N)                                                     \
        memcpy64(structure->R, buffer + pos, SIZEOF(structure->R));            \
        pos += SIZEOF(structure->R);
    #define XX(...) SELECT_ON_NUM_ARGS(X_UP, __VA_ARGS__)

    STRUCT_FIELDS

    #undef XX
    #undef X_UP2
    #undef X_UP3
    return pos;
}

#undef STRUCT_FIELDS
#undef STRUCT_NAME

#if TESTING_xstructs
#define CBASE_IMPLEMENT
#include "cbase.h"
#define EXPAND_STRUCTS                                                         \
    STRUCT(ExampleStruct)
#include "fmt_functions.h"

int main(void) {
    ExampleStruct original;
    ExampleStruct restored;
    uchar *buffer;
    int64 packed_size;

    original.ic = 'c';
    original.uc = 'd';
    original.is = SHRT_MAX;
    original.us = USHRT_MAX;
    original.ii = INT_MAX;
    original.ui = UINT_MAX;
    original.il = LONG_MAX;
    original.ul = ULONG_MAX;
    for (int32 i = 0; i < LENGTH(original.f); i += 1) {
        original.f[i] = 0.5f;
    }
    original.d = 0.5;

    ASSERT_EQ(ExampleStruct_fmt.struct_name, ExampleStruct_fmt.struct_name_len,
              "ExampleStruct");

    buffer = xmalloc(ExampleStruct_fmt.packed_size, 0);
    packed_size = ExampleStruct_pack(&original, buffer);
    ASSERT(packed_size == ExampleStruct_fmt.packed_size);

    ExampleStruct_unpack(buffer, &restored);
    print_buffer(buffer, ExampleStruct_fmt.packed_size);

    STRUCT_PRINT(&original);
    STRUCT_PRINT(&restored);

    ASSERT_EQ(original.ic, restored.ic);
    ASSERT_EQ(original.uc, restored.uc);
    ASSERT_EQ(original.is, restored.is);
    ASSERT_EQ(original.us, restored.us);
    ASSERT_EQ(original.ii, restored.ii);
    ASSERT_EQ(original.ui, restored.ui);
    ASSERT_EQ(original.il, restored.il);
    ASSERT_EQ(original.ul, restored.ul);
    ASSERT_EQ(original.d,  restored.d);

    free2(buffer, ExampleStruct_fmt.packed_size);

    exit(EXIT_SUCCESS);
}
#endif
