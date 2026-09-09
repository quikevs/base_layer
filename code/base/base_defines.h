#include "base_context.h"

#if !defined(BASE_DEFINES_H)
#define BASE_DEFINES_H

#if COMPILER_MSVC
#define Trap() __debugbreak()
#elif COMPILER_CLANG
#define Trap() __builtin_debugtrap()
#elif COMPILER_GCC
#define Trap() __builtin_trap()
#else
#error Unknown trap intrinsic for this compiler.
#endif

#define AssertAlways(X)                                                        \
    do                                                                         \
    {                                                                          \
        if (!(X))                                                              \
        {                                                                      \
            Trap();                                                            \
        }                                                                      \
    } while (0)

#if ASSERTS_ON
#define Assert(X) AssertAlways(X)
#else
#define Assert(X) (void)(X)
#endif

#define InvalidPath Assert(!"Invalid Path!")
#define NotImplemented Assert(!"Not Implemented!")
#define InvalidDefault                                                         \
    default: {                                                                 \
        InvalidPath;                                                           \
        break;                                                                 \
    }
#define NoOp ((void)0)

//~ qvs: Misc, Helper Tools

#define Stringify_(S) #S
#define Stringify(S) Stringify_(S)

#define Glue_(A, B) A##B
#define Glue(A, B) Glue_(A, B)

#define ArrayCount(A) (sizeof(A) / sizeof(*(A)))

#define Swap(T, A, B)                                                          \
    do                                                                         \
    {                                                                          \
        T t__ = A;                                                             \
        A = B;                                                                 \
        B = t__;                                                               \
    } while (0)

#if ARCH_64BIT
#define IntFromPtr(PTR) ((u64)(PTR))
#elif ARCH_32BIT
#define IntFromPtr(PTR) ((u32)(PTR))
#else
#error Missing pointer-to-integer cast for this architecture
#endif

// TODO(qvs): Not sure if this works for CPP
#define PtrFomInt(I) (void *)(I)

//~ qvs: Max, Min and Clamping macros

#define Min(A, B) (((A) < (B)) ? (A) : (B))
#define Max(A, B) (((A) > (B)) ? (A) : (B))
#define Clamp(VALUE, MIN, MAX)                                                 \
    (((VALUE) <= (MIN)) ? (MIN) : ((VALUE) >= (MAX)) ? (MAX) : (VALUE))
#define ClampTop(VALUE, MAX) Min((VALUE), (MAX))
#define ClampBottom(VALUE, MIN) Max((VALUE), (MIN))
#define Clamp01(VALUE) Clamp((VALUE), 0, 1)

//~ qvs: Branch predictor hints

#if COMPILER_CLANG
#define Expect(EXPR, VAL) __builtin_expect((EXPR), (VAL))
#else
#define Expect(EXPR, VAL) (EXPR)
#endif

#define Likely(EXPR) Expect((EXPR), 1)
#define Unlinkely(EXPR) Expect((EXPR), 0)

//~ qvs: Alignment

#if COMPILER_MSVC
#define AlignOf(T) __alignof(T)
#elif COMPILER_CLANG
#define AlignOf(T) __alignof(T)
#elif COMPILER_GCC
#define AlignOf(T) __alignof__(T)
#else
#error AlignOf not defined for this compiler.
#endif

#if COMPILER_MSVC
#define AlignType(x) __declspec(align(x))
#elif COMPILER_CLANG || COMPILER_GCC
#define AlignType(x) __attribute__((aligned(x)))
#else
#error AlignType not defined for this compiler.
#endif

#define AlignForward(x, b) (((x) + (b)-1) & (~((b)-1)))
#define AlignBackward(x, b) ((x) & (~((b)-1)))
#define AlignPower2(x, b) ((0 - (x)) & ((b)-1))

#define IsPower2(x) ((x) != 0 && ((x) & ((x)-1)) == 0)
#define IsPower2OrZero(x) ((((x)-1) & (x)) == 0)

//~ qvs: Units

#define KB(X) ((u64)(X) << 10)
#define MB(X) ((u64)(X) << 20)
#define GB(X) ((u64)(X) << 30)
#define TB(X) ((u64)(X) << 40llu)

#define Thousand(X) ((X) * 1000)
#define Million(X) ((X) * 1000000llu)
#define Billion(X) ((X) * 1000000000llu)
#define Trillion(X) ((X) * 1000000000000llu)

//~ qvs: Statics

#define global static
#define fn static
#define persist static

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

typedef void VoidFunc(void);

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

// Ranges types
typedef union Range32 Range32;
union Range32 {
    struct
    {
        u32 start, end;
    };
    u32 v[2];
};

typedef union Range64 Range64;
union Range64 {
    struct
    {
        u64 start, end;
    };
    u64 v[2];
};

typedef Range64 range;

typedef union Srange32 Srange32;
union Srange32 {
    struct
    {
        i32 start, end;
    };
    i32 v[2];
};

typedef union Srange64 Srange64;
union Srange64 {
    struct
    {
        i64 start, end;
    };
    i64 v[2];
};

typedef Srange64 srange;

typedef union Frange32 Frange32;
union Frange32 {
    struct
    {
        f32 start, end;
    };
    f32 v[2];
};

typedef Frange32 frange;

typedef union Frange64 Frange64;
union Frange64 {
    struct
    {
        f64 start, end;
    };
    f64 v[2];
};

fn Range32 RANGE32(u32 start, u32 end);   /* range32 constructor */
fn Range64 RANGE64(u64 start, u64 end);   /* range64 constructor */
fn Srange32 SRANGE32(i32 start, i32 end); /* signed range32 constructor */
fn Srange64 SRANGE64(i64 start, i64 end); /* signed range64 constructor */
fn Frange32 FRANGE32(f32 start, f32 end); /* float range constructor */
fn Frange64 FRANGE64(f64 start, f64 end); /* double range constructor */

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

global const u32 BITMASK1 = 0x00000001;
global const u32 BITMASK2 = 0x00000003;
global const u32 BITMASK3 = 0x00000007;
global const u32 BITMASK4 = 0x0000000F;
global const u32 BITMASK5 = 0x0000001F;
global const u32 BITMASK6 = 0x0000003F;
global const u32 BITMASK7 = 0x0000007F;
global const u32 BITMASK8 = 0x000000FF;
global const u32 BITMASK9 = 0x000001FF;
global const u32 BITMASK10 = 0x000003FF;
global const u32 BITMASK11 = 0x000007FF;
global const u32 BITMASK12 = 0x00000FFF;
global const u32 BITMASK13 = 0x00001FFF;
global const u32 BITMASK14 = 0x00003FFF;
global const u32 BITMASK15 = 0x00007FFF;
global const u32 BITMASK16 = 0x0000FFFF;
global const u32 BITMASK17 = 0x0001FFFF;
global const u32 BITMASK18 = 0x0003FFFF;
global const u32 BITMASK19 = 0x0007FFFF;
global const u32 BITMASK20 = 0x000FFFFF;
global const u32 BITMASK21 = 0x001FFFFF;
global const u32 BITMASK22 = 0x003FFFFF;
global const u32 BITMASK23 = 0x007FFFFF;
global const u32 BITMASK24 = 0x00FFFFFF;
global const u32 BITMASK25 = 0x01FFFFFF;
global const u32 BITMASK26 = 0x03FFFFFF;
global const u32 BITMASK27 = 0x07FFFFFF;
global const u32 BITMASK28 = 0x0FFFFFFF;
global const u32 BITMASK29 = 0x1FFFFFFF;
global const u32 BITMASK30 = 0x3FFFFFFF;
global const u32 BITMASK31 = 0x7FFFFFFF;
global const u32 BITMASK32 = 0xFFFFFFFF;

global const u64 BITMASK33 = 0x00000001FFFFFFFFull;
global const u64 BITMASK34 = 0x00000003FFFFFFFFull;
global const u64 BITMASK35 = 0x00000007FFFFFFFFull;
global const u64 BITMASK36 = 0x0000000FFFFFFFFFull;
global const u64 BITMASK37 = 0x0000001FFFFFFFFFull;
global const u64 BITMASK38 = 0x0000003FFFFFFFFFull;
global const u64 BITMASK39 = 0x0000007FFFFFFFFFull;
global const u64 BITMASK40 = 0x000000FFFFFFFFFFull;
global const u64 BITMASK41 = 0x000001FFFFFFFFFFull;
global const u64 BITMASK42 = 0x000003FFFFFFFFFFull;
global const u64 BITMASK43 = 0x000007FFFFFFFFFFull;
global const u64 BITMASK44 = 0x00000FFFFFFFFFFFull;
global const u64 BITMASK45 = 0x00001FFFFFFFFFFFull;
global const u64 BITMASK46 = 0x00003FFFFFFFFFFFull;
global const u64 BITMASK47 = 0x00007FFFFFFFFFFFull;
global const u64 BITMASK48 = 0x0000FFFFFFFFFFFFull;
global const u64 BITMASK49 = 0x0001FFFFFFFFFFFFull;
global const u64 BITMASK50 = 0x0003FFFFFFFFFFFFull;
global const u64 BITMASK51 = 0x0007FFFFFFFFFFFFull;
global const u64 BITMASK52 = 0x000FFFFFFFFFFFFFull;
global const u64 BITMASK53 = 0x001FFFFFFFFFFFFFull;
global const u64 BITMASK54 = 0x003FFFFFFFFFFFFFull;
global const u64 BITMASK55 = 0x007FFFFFFFFFFFFFull;
global const u64 BITMASK56 = 0x00FFFFFFFFFFFFFFull;
global const u64 BITMASK57 = 0x01FFFFFFFFFFFFFFull;
global const u64 BITMASK58 = 0x03FFFFFFFFFFFFFFull;
global const u64 BITMASK59 = 0x07FFFFFFFFFFFFFFull;
global const u64 BITMASK60 = 0x0FFFFFFFFFFFFFFFull;
global const u64 BITMASK61 = 0x1FFFFFFFFFFFFFFFull;
global const u64 BITMASK62 = 0x3FFFFFFFFFFFFFFFull;
global const u64 BITMASK63 = 0x7FFFFFFFFFFFFFFFull;
global const u64 BITMASK64 = 0xFFFFFFFFFFFFFFFFull;

//~ bitmasks
global const u32 BIT1 = (1ul << 0);
global const u32 BIT2 = (1ul << 1);
global const u32 BIT3 = (1ul << 2);
global const u32 BIT4 = (1ul << 3);
global const u32 BIT5 = (1ul << 4);
global const u32 BIT6 = (1ul << 5);
global const u32 BIT7 = (1ul << 6);
global const u32 BIT8 = (1ul << 7);
global const u32 BIT9 = (1ul << 8);
global const u32 BIT10 = (1ul << 9);
global const u32 BIT11 = (1ul << 10);
global const u32 BIT12 = (1ul << 11);
global const u32 BIT13 = (1ul << 12);
global const u32 BIT14 = (1ul << 13);
global const u32 BIT15 = (1ul << 14);
global const u32 BIT16 = (1ul << 15);
global const u32 BIT17 = (1ul << 16);
global const u32 BIT18 = (1ul << 17);
global const u32 BIT19 = (1ul << 18);
global const u32 BIT20 = (1ul << 19);
global const u32 BIT21 = (1ul << 20);
global const u32 BIT22 = (1ul << 21);
global const u32 BIT23 = (1ul << 22);
global const u32 BIT24 = (1ul << 23);
global const u32 BIT25 = (1ul << 24);
global const u32 BIT26 = (1ul << 25);
global const u32 BIT27 = (1ul << 26);
global const u32 BIT28 = (1ul << 27);
global const u32 BIT29 = (1ul << 28);
global const u32 BIT30 = (1ul << 29);
global const u32 BIT31 = (1ul << 30);
global const u32 BIT32 = (1ul << 31);

global const u64 BIT33 = (1ull << 32);
global const u64 BIT34 = (1ull << 33);
global const u64 BIT35 = (1ull << 34);
global const u64 BIT36 = (1ull << 35);
global const u64 BIT37 = (1ull << 36);
global const u64 BIT38 = (1ull << 37);
global const u64 BIT39 = (1ull << 38);
global const u64 BIT40 = (1ull << 39);
global const u64 BIT41 = (1ull << 40);
global const u64 BIT42 = (1ull << 41);
global const u64 BIT43 = (1ull << 42);
global const u64 BIT44 = (1ull << 43);
global const u64 BIT45 = (1ull << 44);
global const u64 BIT46 = (1ull << 45);
global const u64 BIT47 = (1ull << 46);
global const u64 BIT48 = (1ull << 47);
global const u64 BIT49 = (1ull << 48);
global const u64 BIT50 = (1ull << 49);
global const u64 BIT51 = (1ull << 50);
global const u64 BIT52 = (1ull << 51);
global const u64 BIT53 = (1ull << 52);
global const u64 BIT54 = (1ull << 53);
global const u64 BIT55 = (1ull << 54);
global const u64 BIT56 = (1ull << 55);
global const u64 BIT57 = (1ull << 56);
global const u64 BIT58 = (1ull << 57);
global const u64 BIT59 = (1ull << 58);
global const u64 BIT60 = (1ull << 59);
global const u64 BIT61 = (1ull << 60);
global const u64 BIT62 = (1ull << 61);
global const u64 BIT63 = (1ull << 62);
global const u64 BIT64 = (1ull << 63);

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
ToDensetime(Datetime *datetime); /* Translate Datetime into Densetime */
fn Datetime
ToDatetime(Densetime densetime); /* Translate Densetime into Datetime */

// Memory Macros
#include <string.h>

#define MemoryCompare(A, B, SIZE) memcmp((A), (B), (SIZE))
#define MemoryMatch(A, B, SIZE) (memcmp((A), (B), (SIZE)) == 0)
#define MemoryMatch_struct(A, B) memcmp((A), (B), sizeof(*(A)))
#define MemoryMatch_array(A, B) memcmp((A), (B), sizeof((A)))

#define MemorySet(BLOCK, VALUE, SIZE) memset((BLOCK), (VALUE), (SIZE))
#define MemoryZero(BLOCK, SIZE) memset((BLOCK), 0, (SIZE))
#define MemoryZero_struct(S) memset((S), 0, sizeof(*(S)))
#define MemoryZero_array(A) memset((A), 0, sizeof(A))

#define MemoryCopy(TARGET, SOURCE, SIZE) memmove((TARGET), (SOURCE), (SIZE))
#define MemoryCopy_Struct(TARGET, SOURCE)                                      \
    memmove((TARGET), (SOURCE), sizeof(*(TARGET)))
#define MemoryCopy_Array(TARGET, SOURCE)                                       \
    memmove((TARGET), (SOURCE), sizeof((TARGET)))

#define MemoryRead(T, PTR, END)                                                \
    (((PTR) + sizeof(T) <= (END)) ? (*(T *)(PTR)) : (0))

#define MemoryCnsume(T, PTR, END)                                              \
    (((PTR) + sizeof(T) <= (END))                                              \
         ? ((PTR) += sizeof(T), *(T *)((PTR) - sizeof(T)))                     \
         : ((PTR) = (END), 0))

//~ qvs: Doubly-linked Lists

#define CheckNIL(NIL, PTR) ((PTR) == 0 || (PTR) == NIL)
#define SetNIL(NIL, PTR) ((PTR) = NIL)

#define ListInsert_NPZ(NIL, FIRST, LAST, AFTER, NODE, NEXT, PREV)              \
    (                       /* Is the List  Empty ? */                         \
     CheckNIL(NIL, FIRST) ? /* Insert FIRST Node of the List */                \
         ((FIRST) = (LAST) = (NODE), SetNIL(NIL, (NODE)->NEXT),                \
          SetNIL(NIL, (NODE)->PREV))                                           \
                          : /* Insert at Front */                              \
         CheckNIL(NIL, AFTER)                                                  \
             ? ((NODE)->NEXT = (FIRST), (FIRST)->PREV = (NODE),                \
                (FIRST) = (NODE), SetNIL(NIL, (NODE)->PREV))                   \
             : /* Insert at Back */                                            \
             ((AFTER) == (LAST))                                               \
             ? ((LAST)->NEXT = (NODE), (NODE)->PREV = (LAST), (LAST) = (NODE), \
                SetNIL(NIL, (NODE)->NEXT))                                     \
             : /* Inser at middle */                                           \
             (((!CheckNIL(NIL, AFTER) && CheckNIL(NIL, (AFTER)->NEXT))         \
                   ? (0)                                                       \
                   : ((AFTER)->NEXT->PREV = (NODE))),                          \
              ((NODE)->NEXT = (AFTER)->NEXT), ((AFTER)->NEXT = (NODE)),        \
              ((NODE)->PREV = (AFTER))))

#define ListInsert_NP(FIRST, LAST, AFTER, NODE, NEXT, PREV)                    \
    ListInsert_NPZ(0, FIRST, LAST, AFTER, NODE, NEXT, PREV)

#define ListInsert(FIRST, LAST, AFTER, NODE)                                   \
    ListInsert_NPZ(0, FIRST, LAST, AFTER, NODE, next, prev)

#define ListPushBack_NPZ(Nil, FIRST, LAST, NODE, Next, PREV)                   \
    ListInsert_NPZ(Nil, FIRST, LAST, LAST, NODE, NEXT, PREV)

#define ListPushBack_NP(FIRST, LAST, NODE, NEXT, PREV)                         \
    ListPushBack_NPZ(0, FIRST, LAST, NODE, NEXT, PREV)

#define ListPushBack(FIRST, LAST, NODE)                                        \
    ListPushBack_NPZ(0, FIRST, LAST, NODE, next, prev)

#define ListPushFront_NPZ(NIL, FIRST, LAST, NODE, NEXT, PREV)                  \
    ListInsert_NPZ(NIL, LAST, FIRST, FIRST, NODE, PREV, NEXT)

#define ListPushFront_NP(FIRST, LAST, NODE, NEXT, PREV)                        \
    ListPushFront_NPZ(0, FIRST, LAST, NODE, NEXT, PREV)

#define ListPushFront(FIRST, LAST, NODE)                                       \
    ListPushFront_NPZ(0, FIRST, LAST, NODE, next, prev)

#define ListRemove_NPZ(NIL, FIRST, LAST, TARGET, NEXT, PREV)                   \
    (((TARGET) == (FIRST) ? (FIRST) = (TARGET)->NEXT : 0),                     \
     ((TARGET) == (LAST) ? (LAST) = (TARGET)->PREV : 0),                       \
     (CheckNIL(NIL, (TARGET)->PREV)                                            \
          ? 0                                                                  \
          : ((TARGET)->PREV->NEXT = (TARGET)->NEXT)),                          \
     (CheckNIL(NIL, (TARGET)->NEXT)                                            \
          ? 0                                                                  \
          : ((TARGET)->NEXT->PREV = (TARGET)->PREV)))

#define ListRemove_NP(FIRST, LAST, TARGET, NEXT, PREV)                         \
    ListRemove_NPZ(0, FIRST, LAST, TARGET, NEXT, PREV)

#define ListRemove(FIRST, LAST, TARGET)                                        \
    ListRemove_NPZ(0, FIRST, LAST, TARGET, next, prev)

//~ qvs: Singly-linked Lists

#define QueueAppend_NZ(NIL, FIRST, LAST, NODE, NEXT)                           \
    (CheckNIL(NIL, FIRST)                                                      \
         ? ((FIRST) = (LAST) = (NODE), SetNIL(NIL, (NODE)->NEXT))              \
         : ((LAST)->NEXT = (NODE), (LAST) = (NODE),                            \
            SetNIL(NIL, (NODE)->NEXT)))

#define QueueAppend_n(FIRST, LAST, NODE, NEXT)                                 \
    QueueAppend_NZ(0, FIRST, LAST, NODE, NEXT)

#define QueueAppend(FIRST, LAST, NODE)                                         \
    QueueAppend_NZ(0, FIRST, LAST, NODE, next)

#define QueuePushFront_NZ(NIL, FIRST, LAST, NODE, NEXT)                        \
    (CheckNIL(NIL, FIRST)                                                      \
         ? ((FIRST) = (LAST) = (NODE), SetNIL(NIL, (NODE)->NEXT))              \
         : ((NODE)->NEXT = (FIRST), (FIRST) = (NODE)))

#define QueuePushFront_N(FIRST, LAST, NODE, NEXT)                              \
    QueuePushFront_NZ(0, FIRST, LAST, NODE, NEXT)

#define QueuePushFront(FIRST, LAST, NODE)                                      \
    QueuePushFront_NZ(0, FIRST, LAST, NODE, next)

#define QueuePop_NZ(NIL, FIRST, LAST, NEXT)                                    \
    ((FIRST) == (LAST) ? (SetNIL(NIL, FIRST), SetNIL(NIL, LAST))               \
                       : ((FIRST) = (FIRST)->NEXT))

#define QueuePop_N(FIRST, LAST, NEXT) QueuePop_NZ(0, FIRST, LAST, NEXT)

#define QueuePop(FIRST, LAST) QueuePop_NZ(0, FIRST, LAST, next)

#define StackPush_N(FIRST, NODE, NEXT)                                         \
    ((NODE)->NEXT = (FIRST), (FIRST) = (NODE))

#define StackPush(FIRST, NODE) StackPush_N(FIRST, NODE, next)

#define StackPop_N(FIRST, NEXT) ((FIRST) = (FIRST)->NEXT)

#define StackPop(FIRST) stack_pop_N(FIRST, next)

//~ qvs: small functions

fn u16 Safecast_u16(u32 x);
fn u32 Safecast_u32(u64 x);

#endif // BASE_DEFINES_H
