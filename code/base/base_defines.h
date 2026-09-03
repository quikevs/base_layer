#include "base_context.h"

#if !defined(BASE_DEFINES_H)
#define BASE_DEFINES_H

#if COMPILER_MSVC
#define trap() __debugbreak()
#elif COMPILER_CLANG || COMPILER_GCC
#define trap() __builtin_debugtrap()
#else
#error Unknown trap intrinsic for this compiler.
#endif

#define assert_always(X)                                                       \
    do                                                                         \
    {                                                                          \
        if (!(X))                                                              \
        {                                                                      \
            trap();                                                            \
        }                                                                      \
    } while (0)

#if ASSERTS_ON
#define assert(X) assert_always(X)
#else
#define assert(X) (void)(X)
#endif

#define InvalidPath assert(!"Invalid Path!")
#define NotImplemented assert(!"Not Implemented!")
#define InvalidDefault                                                         \
    default: {                                                                 \
        InvalidPath;                                                           \
        break;                                                                 \
    }
#define NoOp ((void)0)

//~ qvs: Misc, Helper Tools

#define stringify_(S) #S
#define stringify(S) stringify_(S)

#define glue_(A, B) A##B
#define glue(A, B) glue_(A, B)

#define array_count(A) (sizeof(A) / sizeof(*(A)))

#define swap(T, A, B)                                                          \
    do                                                                         \
    {                                                                          \
        T t__ = A;                                                             \
        A = B;                                                                 \
        B = t__;                                                               \
    } while (0)

#if ARCH_64BIT
#define int_from_ptr(PTR) ((u64)(PTR))
#elif ARCH_32BIT
#define int_from_ptr(PTR) ((u32)(PTR))
#else
#error Missing pointer-to-integer cast for this architecture
#endif

// TODO(qvs): Not sure if this works for CPP
#define ptr_from_int(I) (void *)(I)

//~ qvs: Max, Min and Clamping macros

#define min_of(A, B) (((A) < (B)) ? (A) : (B))
#define max_of(A, B) (((A) > (B)) ? (A) : (B))
#define clamp(VALUE, MIN, MAX)                                                 \
    (((VALUE) <= (MIN)) ? (MIN) : ((VALUE) >= (MAX)) ? (MAX) : (VALUE))
#define clamp_top(VALUE, MAX) min_of((VALUE), (MAX))
#define clamp_bottom(VALUE, MIN) max_of((VALUE), (MIN))
#define clamp01(VALUE) clamp((VALUE), 0, 1)

//~ qvs: Branch predictor hints

#if COMPILER_CLANG
#define expect(EXPR, VAL) __builtin_expect((EXPR), (VAL))
#else
#define expect(EXPR, VAL) (EXPR)
#endif

#define likely(EXPR) expect((EXPR), 1)
#define unlinkely(EXPR) expect((EXPR), 0)

//~ qvs: Alignment

#if COMPILER_MSVC
#define align_of(T) __alignof(T)
#elif COMPILER_CLANG
#define align_of(T) __alignof(T)
#elif COMPILER_GCC
#define align_of(T) __alignof__(T)
#else
#error AlignOf not defined for this compiler.
#endif

#if COMPILER_MSVC
#define align_type(x) __declspec(align(x))
#elif COMPILER_CLANG || COMPILER_GCC
#define align_type(x) __attribute__((aligned(x)))
#else
#error AlignType not defined for this compiler.
#endif

#define align_forward(x, b) (((x) + (b) - 1) & (~((b) - 1)))
#define align_backward(x, b) ((x) & (~((b) - 1)))
#define align_power2(x, b) ((0 - (x)) & ((b) - 1))

#define is_power2(x) ((x) != 0 && ((x) & ((x) - 1)) == 0)
#define is_power2_or_zero(x) ((((x) - 1) & (x)) == 0)

//~ qvs: Units

#define KB(X) ((u64)(X) << 10)
#define MB(X) ((u64)(X) << 20)
#define GB(X) ((u64)(X) << 30)
#define TB(X) ((u64)(X) << 40llu)

#define thousand(X) ((X) * 1000)
#define million(X) ((X) * 1000000llu)
#define billion(X) ((X) * 1000000000llu)
#define trillion(X) ((X) * 1000000000000llu)

//~ qvs: Statics

#define global static
#define fn static
#define persist static

#if COMPILER_MSVC || (COMPILER_CLANG && OS_WINDOWS)
#pragma section(".rdata$", read)
#define read_only __declspec(allocate(".rdata$"))
#elif (COMPILER_CLANG && OS_LINUX)
#define read_only __attribute__((section(".rodata")))
#else
#define read_only
#endif

#if COMPILER_MSVC
#define thread_static __declspec(thread)
#elif COMPILER_CLANG || COMPILER_GCC
#define thread_static __thread
#else
#error thread_static not defined for this compiler.
#endif

#define link_function c_linkage
#define shared_function c_linkage shared_export

//~ qvs: Basic Types

#include <stdint.h>

// Unsigned int types.
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

// Signed int types.
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

// Floating point types
typedef float f32;
typedef double f64;

// Boolean types

typedef i8 b8;
typedef i16 b16;
typedef i32 b32;
typedef i64 b64;

typedef void void_func(void);

#define true 1
#define false 0

typedef struct Buffer Buffer;
struct Buffer
{
    u8 *data;
    u64 size;
};
typedef struct Buffer_node Buffer_node;
struct Buffer_node
{
    Buffer_node *next;
    Buffer buffer;
};

// String Views

typedef Buffer str;

typedef struct wstr wstr;
struct wstr
{
    u16 *data;
    u64 size;
};

// Ranges types
typedef union range32 range32;
union range32 {
    struct
    {
        u32 start, end;
    };
    u32 v[2];
};

typedef union range64 range64;
union range64 {
    struct
    {
        u64 start, end;
    };
    u64 v[2];
};

typedef range64 range;

typedef union srange32 srange32;
union srange32 {
    struct
    {
        i32 start, end;
    };
    i32 v[2];
};

typedef union srange64 srange64;
union srange64 {
    struct
    {
        i64 start, end;
    };
    i64 v[2];
};

typedef srange64 srange;

typedef union frange32 frange32;
union frange32 {
    struct
    {
        f32 start, end;
    };
    f32 v[2];
};

typedef frange32 frange;

typedef union frange64 frange64;
union frange64 {
    struct
    {
        f64 start, end;
    };
    f64 v[2];
};

fn range32 RANGE32(u32 start, u32 end);   /* range32 constructor */
fn range64 RANGE64(u64 start, u64 end);   /* range64 constructor */
fn srange32 SRANGE32(i32 start, i32 end); /* signed range32 constructor */
fn srange64 SRANGE64(i64 start, i64 end); /* signed range64 constructor */
fn frange32 FRANGE32(f32 start, f32 end); /* float range constructor */
fn frange64 FRANGE64(f64 start, f64 end); /* double range constructor */

// Constants

global const i8 I8_MIN = (i8)0x80;
global const i16 I16_MIN = (i16)0x8000;
global const i32 I32_MIN = (i32)0x80000000;
global const i64 I64_MIN = (i64)0x8000000000000000llu;

global const i8 I8_MAX = (i8)0x7f;
global const i16 I16_MAX = (i16)0x7fff;
global const i32 I32_MAX = (i32)0x7fffffff;
global const i64 I64_MAX = (i64)0x7fffffffffffffffllu;

global const u8 U8_MAX = 0xff;
global const u16 U16_MAX = 0xffff;
global const u32 U32_MAX = 0xffffffff;
global const u64 U64_MAX = 0xffffffffffffffffllu;

global const f32 EPSILON_F32 = 1.1920929e-7f;
global const f32 PI_F32 = 3.14159265359f;
global const f32 TAU_F32 = 6.28318530718f;
global const f32 E_F32 = 2.71828182846f;

global const f64 EPSILON_F64 = 2.220446e-16;
global const f64 PI_F64 = 3.14159265359;
global const f64 TAU_F64 = 6.28318530718;
global const f64 E_F64 = 2.71828182846;

//~ Bit aliases

global const u32 bitmask1 = 0x00000001;
global const u32 bitmask2 = 0x00000003;
global const u32 bitmask3 = 0x00000007;
global const u32 bitmask4 = 0x0000000F;
global const u32 bitmask5 = 0x0000001F;
global const u32 bitmask6 = 0x0000003F;
global const u32 bitmask7 = 0x0000007F;
global const u32 bitmask8 = 0x000000FF;
global const u32 bitmask9 = 0x000001FF;
global const u32 bitmask10 = 0x000003FF;
global const u32 bitmask11 = 0x000007FF;
global const u32 bitmask12 = 0x00000FFF;
global const u32 bitmask13 = 0x00001FFF;
global const u32 bitmask14 = 0x00003FFF;
global const u32 bitmask15 = 0x00007FFF;
global const u32 bitmask16 = 0x0000FFFF;
global const u32 bitmask17 = 0x0001FFFF;
global const u32 bitmask18 = 0x0003FFFF;
global const u32 bitmask19 = 0x0007FFFF;
global const u32 bitmask20 = 0x000FFFFF;
global const u32 bitmask21 = 0x001FFFFF;
global const u32 bitmask22 = 0x003FFFFF;
global const u32 bitmask23 = 0x007FFFFF;
global const u32 bitmask24 = 0x00FFFFFF;
global const u32 bitmask25 = 0x01FFFFFF;
global const u32 bitmask26 = 0x03FFFFFF;
global const u32 bitmask27 = 0x07FFFFFF;
global const u32 bitmask28 = 0x0FFFFFFF;
global const u32 bitmask29 = 0x1FFFFFFF;
global const u32 bitmask30 = 0x3FFFFFFF;
global const u32 bitmask31 = 0x7FFFFFFF;
global const u32 bitmask32 = 0xFFFFFFFF;

global const u64 bitmask33 = 0x00000001FFFFFFFFull;
global const u64 bitmask34 = 0x00000003FFFFFFFFull;
global const u64 bitmask35 = 0x00000007FFFFFFFFull;
global const u64 bitmask36 = 0x0000000FFFFFFFFFull;
global const u64 bitmask37 = 0x0000001FFFFFFFFFull;
global const u64 bitmask38 = 0x0000003FFFFFFFFFull;
global const u64 bitmask39 = 0x0000007FFFFFFFFFull;
global const u64 bitmask40 = 0x000000FFFFFFFFFFull;
global const u64 bitmask41 = 0x000001FFFFFFFFFFull;
global const u64 bitmask42 = 0x000003FFFFFFFFFFull;
global const u64 bitmask43 = 0x000007FFFFFFFFFFull;
global const u64 bitmask44 = 0x00000FFFFFFFFFFFull;
global const u64 bitmask45 = 0x00001FFFFFFFFFFFull;
global const u64 bitmask46 = 0x00003FFFFFFFFFFFull;
global const u64 bitmask47 = 0x00007FFFFFFFFFFFull;
global const u64 bitmask48 = 0x0000FFFFFFFFFFFFull;
global const u64 bitmask49 = 0x0001FFFFFFFFFFFFull;
global const u64 bitmask50 = 0x0003FFFFFFFFFFFFull;
global const u64 bitmask51 = 0x0007FFFFFFFFFFFFull;
global const u64 bitmask52 = 0x000FFFFFFFFFFFFFull;
global const u64 bitmask53 = 0x001FFFFFFFFFFFFFull;
global const u64 bitmask54 = 0x003FFFFFFFFFFFFFull;
global const u64 bitmask55 = 0x007FFFFFFFFFFFFFull;
global const u64 bitmask56 = 0x00FFFFFFFFFFFFFFull;
global const u64 bitmask57 = 0x01FFFFFFFFFFFFFFull;
global const u64 bitmask58 = 0x03FFFFFFFFFFFFFFull;
global const u64 bitmask59 = 0x07FFFFFFFFFFFFFFull;
global const u64 bitmask60 = 0x0FFFFFFFFFFFFFFFull;
global const u64 bitmask61 = 0x1FFFFFFFFFFFFFFFull;
global const u64 bitmask62 = 0x3FFFFFFFFFFFFFFFull;
global const u64 bitmask63 = 0x7FFFFFFFFFFFFFFFull;
global const u64 bitmask64 = 0xFFFFFFFFFFFFFFFFull;

//~ bitmasks
global const u32 bit1 = (1ul << 0);
global const u32 bit2 = (1ul << 1);
global const u32 bit3 = (1ul << 2);
global const u32 bit4 = (1ul << 3);
global const u32 bit5 = (1ul << 4);
global const u32 bit6 = (1ul << 5);
global const u32 bit7 = (1ul << 6);
global const u32 bit8 = (1ul << 7);
global const u32 bit9 = (1ul << 8);
global const u32 bit10 = (1ul << 9);
global const u32 bit11 = (1ul << 10);
global const u32 bit12 = (1ul << 11);
global const u32 bit13 = (1ul << 12);
global const u32 bit14 = (1ul << 13);
global const u32 bit15 = (1ul << 14);
global const u32 bit16 = (1ul << 15);
global const u32 bit17 = (1ul << 16);
global const u32 bit18 = (1ul << 17);
global const u32 bit19 = (1ul << 18);
global const u32 bit20 = (1ul << 19);
global const u32 bit21 = (1ul << 20);
global const u32 bit22 = (1ul << 21);
global const u32 bit23 = (1ul << 22);
global const u32 bit24 = (1ul << 23);
global const u32 bit25 = (1ul << 24);
global const u32 bit26 = (1ul << 25);
global const u32 bit27 = (1ul << 26);
global const u32 bit28 = (1ul << 27);
global const u32 bit29 = (1ul << 28);
global const u32 bit30 = (1ul << 29);
global const u32 bit31 = (1ul << 30);
global const u32 bit32 = (1ul << 31);

global const u64 bit33 = (1ull << 32);
global const u64 bit34 = (1ull << 33);
global const u64 bit35 = (1ull << 34);
global const u64 bit36 = (1ull << 35);
global const u64 bit37 = (1ull << 36);
global const u64 bit38 = (1ull << 37);
global const u64 bit39 = (1ull << 38);
global const u64 bit40 = (1ull << 39);
global const u64 bit41 = (1ull << 40);
global const u64 bit42 = (1ull << 41);
global const u64 bit43 = (1ull << 42);
global const u64 bit44 = (1ull << 43);
global const u64 bit45 = (1ull << 44);
global const u64 bit46 = (1ull << 45);
global const u64 bit47 = (1ull << 46);
global const u64 bit48 = (1ull << 47);
global const u64 bit49 = (1ull << 48);
global const u64 bit50 = (1ull << 49);
global const u64 bit51 = (1ull << 50);
global const u64 bit52 = (1ull << 51);
global const u64 bit53 = (1ull << 52);
global const u64 bit54 = (1ull << 53);
global const u64 bit55 = (1ull << 54);
global const u64 bit56 = (1ull << 55);
global const u64 bit57 = (1ull << 56);
global const u64 bit58 = (1ull << 57);
global const u64 bit59 = (1ull << 58);
global const u64 bit60 = (1ull << 59);
global const u64 bit61 = (1ull << 60);
global const u64 bit62 = (1ull << 61);
global const u64 bit63 = (1ull << 62);
global const u64 bit64 = (1ull << 63);

enum Month
{
    Month_Jan,
    Month_Feb,
    Month_Mar,
    Month_Apr,
    Month_May,
    Month_Jun,
    Month_Jul,
    Month_Ago,
    Month_Sep,
    Month_Oct,
    Month_Nov,
    Month_Dec,
};

enum DayOfWeek
{
    DayOfWeek_Sunday,
    DayOfWeek_Monday,
    DayOfWeek_Tuesday,
    DayOfWeek_Wednesday,
    DayOfWeek_Thursday,
    DayOfWeek_Friday,
    DayOfWeek_Saturday,
    DayOfWeek_COUNT,
} DayOfWeek;

typedef u64 Densetime;

typedef struct Datetime Datetime;
struct Datetime
{
    u16 msec;
    u8 sec;
    u8 min;
    u8 hour;
    u8 day;
    u8 month;
    i16 year;
};

fn Densetime
to_densetime(Datetime *datetime); /* Translate Datetime into Densetime */
fn Datetime
to_datetime(Densetime densetime); /* Translate Densetime into Datetime */

// Memory Macros
#include <string.h>

#define memory_compare(A, B, SIZE) memcmp((A), (B), (SIZE))
#define memory_match(A, B, SIZE) (memcmp((A), (B), (SIZE)) == 0)
#define memory_match_struct(A, B) memcmp((A), (B), sizeof(*(A)))
#define memory_match_array(A, B) memcmp((A), (B), sizeof((A)))

#define memory_set(BLOCK, VALUE, SIZE) memset((BLOCK), (VALUE), (SIZE))
#define memory_zero(BLOCK, SIZE) memset((BLOCK), 0, (SIZE))
#define memory_zero_struct(S) memset((S), 0, sizeof(*(S)))
#define memory_zero_array(A) memset((A), 0, sizeof(A))

#define memory_copy(TARGET, SOURCE, SIZE) memmove((TARGET), (SOURCE), (SIZE))
#define memory_copy_struct(TARGET, SOURCE)                                     \
    memmove((TARGET), (SOURCE), sizeof(*(TARGET)))
#define memory_copy_array(TARGET, SOURCE)                                      \
    memmove((TARGET), (SOURCE), sizeof((TARGET)))

#define memory_read(T, PTR, END)                                               \
    (((PTR) + sizeof(T) <= (END)) ? (*(T *)(PTR)) : (0))

#define memory_consume(T, PTR, END)                                            \
    (((PTR) + sizeof(T) <= (END))                                              \
         ? ((PTR) += sizeof(T), *(T *)((PTR) - sizeof(T)))                     \
         : ((PTR) = (END), 0))

#define check_nil(NIL, PTR) ((PTR) == 0 || (PTR) == NIL)
#define set_nil(NIL, PTR) ((PTR) = NIL)

//~ qvs: Doubly-linked Lists

#define list_insert_npz(NIL, FIRST, LAST, AFTER, NODE, NEXT, PREV)             \
    (                        /* Is the List  Empty ? */                        \
     check_nil(NIL, FIRST) ? /* Insert FIRST Node of the List */               \
         ((FIRST) = (LAST) = (NODE), set_nil(NIL, (NODE)->NEXT),               \
          set_nil(NIL, (NODE)->PREV))                                          \
                           : /* Insert at Front */                             \
         check_nil(NIL, AFTER)                                                 \
             ? ((NODE)->NEXT = (FIRST), (FIRST)->PREV = (NODE),                \
                (FIRST) = (NODE), set_nil(NIL, (NODE)->PREV))                  \
             : /* Insert at Back */                                            \
             ((AFTER) == (LAST))                                               \
             ? ((LAST)->NEXT = (NODE), (NODE)->PREV = (LAST), (LAST) = (NODE), \
                set_nil(NIL, (NODE)->NEXT))                                    \
             : /* Inser at middle */                                           \
             (((!check_nil(NIL, AFTER) && check_nil(NIL, (AFTER)->NEXT))       \
                   ? (0)                                                       \
                   : ((AFTER)->NEXT->PREV = (NODE))),                          \
              ((NODE)->NEXT = (AFTER)->NEXT), ((AFTER)->NEXT = (NODE)),        \
              ((NODE)->PREV = (AFTER))))

#define list_insert_np(FIRST, LAST, AFTER, NODE, NEXT, PREV)                   \
    list_insert_npz(0, FIRST, LAST, AFTER, NODE, NEXT, PREV)

#define list_insert(FIRST, LAST, AFTER, NODE)                                  \
    list_insert_npz(0, FIRST, LAST, AFTER, NODE, next, prev)

#define list_push_back_npz(Nil, FIRST, LAST, NODE, Next, PREV)                 \
    list_insert_npz(Nil, FIRST, LAST, LAST, NODE, NEXT, PREV)

#define list_push_back_np(FIRST, LAST, NODE, NEXT, PREV)                       \
    list_push_back_npz(0, FIRST, LAST, NODE, NEXT, PREV)

#define list_push_back(FIRST, LAST, NODE)                                      \
    list_push_back_npz(0, FIRST, LAST, NODE, next, prev)

#define list_push_front_npz(NIL, FIRST, LAST, NODE, NEXT, PREV)                \
    list_insert_npz(NIL, LAST, FIRST, FIRST, NODE, PREV, NEXT)

#define list_push_front_np(FIRST, LAST, NODE, NEXT, PREV)                      \
    list_push_front_npz(0, FIRST, LAST, NODE, NEXT, PREV)

#define list_push_front(FIRST, LAST, NODE)                                     \
    list_push_front_npz(0, FIRST, LAST, NODE, next, prev)

#define ListRemove_npz(NIL, FIRST, LAST, TARGET, NEXT, PREV)                   \
    (((TARGET) == (FIRST) ? (FIRST) = (TARGET)->NEXT : 0),                     \
     ((TARGET) == (LAST) ? (LAST) = (TARGET)->PREV : 0),                       \
     (check_nil(NIL, (TARGET)->PREV)                                           \
          ? 0                                                                  \
          : ((TARGET)->PREV->NEXT = (TARGET)->NEXT)),                          \
     (check_nil(NIL, (TARGET)->NEXT)                                           \
          ? 0                                                                  \
          : ((TARGET)->NEXT->PREV = (TARGET)->PREV)))

#define ListRemove_np(FIRST, LAST, TARGET, NEXT, PREV)                         \
    ListRemove_npz(0, FIRST, LAST, TARGET, NEXT, PREV)

#define ListRemove(FIRST, LAST, TARGET)                                        \
    ListRemove_npz(0, FIRST, LAST, TARGET, next, prev)

//~ qvs: Singly-linked Lists

#define queue_append_nz(NIL, FIRST, LAST, NODE, NEXT)                          \
    (check_nil(NIL, FIRST)                                                     \
         ? ((FIRST) = (LAST) = (NODE), set_nil(NIL, (NODE)->NEXT))             \
         : ((LAST)->NEXT = (NODE), (LAST) = (NODE),                            \
            set_nil(NIL, (NODE)->NEXT)))

#define queue_appendN(FIRST, LAST, NODE, NEXT)                                 \
    queue_append_nz(0, FIRST, LAST, NODE, NEXT)

#define queue_append(FIRST, LAST, NODE)                                        \
    queue_append_nz(0, FIRST, LAST, NODE, next)

#define queue_push_front_nz(NIL, FIRST, LAST, NODE, NEXT)                      \
    (check_nil(NIL, FIRST)                                                     \
         ? ((FIRST) = (LAST) = (NODE), set_nil(NIL, (NODE)->NEXT))             \
         : ((NODE)->NEXT = (FIRST), (FIRST) = (NODE)))

#define queue_push_front_n(FIRST, LAST, NODE, NEXT)                            \
    queue_push_front_nz(0, FIRST, LAST, NODE, NEXT)

#define queue_push_front(FIRST, LAST, NODE)                                    \
    queue_push_front_nz(0, FIRST, LAST, NODE, next)

#define queue_pop_nz(NIL, FIRST, LAST, NEXT)                                   \
    ((FIRST) == (LAST) ? (set_nil(NIL, FIRST), set_nil(NIL, LAST))             \
                       : ((FIRST) = (FIRST)->NEXT))

#define queue_pop_n(FIRST, LAST, NEXT) queue_pop_nz(0, FIRST, LAST, NEXT)

#define queue_pop(FIRST, LAST) queue_pop_nz(0, FIRST, LAST, next)

#define stack_push_n(FIRST, NODE, NEXT)                                        \
    ((NODE)->NEXT = (FIRST), (FIRST) = (NODE))

#define stack_push(FIRST, NODE) stack_push_n(FIRST, NODE, next)

#define stack_pop_n(FIRST, NEXT) ((FIRST) = (FIRST)->NEXT)

#define stack_pop(FIRST) stack_pop_n(FIRST, next)

//~ qvs: small functions

fn u16 safecast_u16(u32 x);
fn u32 safecast_u32(u64 x);

#endif // BASE_DEFINES_H