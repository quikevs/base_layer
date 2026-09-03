#if !defined(BASE_STRINGS_H)
#define BASE_STRINGS_H

#include "base_defines.h"
#include "base_allocators.h"

// String Lists structs:
//
typedef struct str_node str_node;
struct str_node
{
    str_node *next;
    str string;
};

typedef struct wstr_node wstr_node;
struct wstr_node
{
    wstr_node *next;
    wstr string;
};

typedef struct str_list str_list;
struct str_list
{
    str_node *first;
    str_node *last;
    u64 node_count;
    u64 total_size;
};

typedef struct wstr_list wstr_list;
struct wstr_list
{
    wstr_node *first;
    wstr_node *last;
    u64 node_count;
    u64 total_size;
};

// UTF Codepoints

typedef struct Codepoint Codepoint;
struct Codepoint
{
    u32 size;
    u32 codepoint;
};

// String Matching

typedef u32 StringMatchFlags;
enum
{
    StringMatch_CaseInsensitive = (1 << 0),
    StringMatch_SlashInsensitive = (1 << 1),
};

// String splits and joins

typedef u32 StringSplitFlags;
enum
{
    StringSplit_KeepEmpties = (1 << 0),
    StringSplit_SplitOnce = (1 << 1),
    StringSplit_SplitOnceRight = (1 << 2),
};

typedef struct StringJoin StringJoin;
struct StringJoin
{
    str pre;
    str sep;
    str post;
};

// Path Utility Functions and structs

typedef u16 PathStyle;
enum
{
    PathStyle_Null,
    PathStyle_Relative,
    PathStyle_WindowsAbsolute,
    PathStyle_UnixAbsolute,

#if OS_WINDOWS
    PathStyle_SystemAbsolute = PathStyle_WindowsAbsolute,
#else
    PathStyle_SystemAbsolute = PathStyle_UnixAbsolute,
#endif
};

fn str STR(u8 *data, u64 size); /* String Constructor */
fn str STRFV(Arena *arena, i8 *fmt,
             va_list args); /* String Constructor with VA format input*/
fn str STRF(Arena *arena, i8 *fmt,
            ...); /* String constructor with format input */

fn wstr WSTR(u16 *data, u64 size); /* 16 bit-String Constructor */

#define S(s) STR((u8 *)(s), sizeof(s) - 1)
#define S_LIT(s) {(u8 *)(s), sizeof(s) - 1}
#define WS(s) WSTR((u16 *)(s), sizeof(s) - 1)
#define S_EXPAND(s) (int)((s).size), ((s).data)
#define STR_FMT "%.*s"

fn u64 cstr_len(i8 *str);   /* Computes the Len of a C-string */
fn u64 cwstr_len(u16 *str); /* Computes the len of a wide C-string */

fn str str_range(u8 *first, u8 *opl);     /* Get a substring */
fn wstr wstr_range(u16 *first, u16 *opl); /* Get a w-substring */

fn str str_empty();   /* Creates an empty str */
fn wstr wstr_empty(); /* Creates an empty wstr */

fn str str_cstr(i8 *cstr);    /* Creates an str from a C-String*/
fn wstr wstr_cstr(u16 *cstr); /* Creates a wstr from a CW-String */

fn Codepoint utf8_decode(u8 *str,
                         u64 cap); /* Get a single codepoint of a utf8 string */
fn Codepoint utf16_decode(
    u16 *str, u64 cap); /* Get a single codepoint from a utf16 string */

fn u32 utf8_encode(u32 codepoint,
                   u8 *out_str); /* Encode a codepoint into a utf-8 rep */
fn u32 utf16_encode(u32 codepoint,
                    u16 *out_str); /* Encode a codepoint into a utf-16 rep */

fn str str_from_wstr(Arena *arena, wstr str); /* Convert a wstr into a str */
fn wstr wstr_from_str(Arena *arena, str str); /* Convert a str into a wstr */

fn str str_copy(Arena *arena, str source);    /* Copy a str */
fn wstr wstr_copy(Arena *arena, wstr source); /* Copy a wstr */

fn str str_slice(str str, u64 start,
                 u64 opl); /* Slice a str with a start and end positions */
fn wstr
wstr_slice(wstr str, u64 start,
           u64 opl); /* Slice a wstr with a strart and an end positions */

fn str str_cat(Arena *arena, str a, str b); /* Concatenate 2 strs */

#define slice(S, RANGE) str_slice((S), (RANGE))

fn str str_prefix(str s, u64 len); /* Get the prefix of a str */
fn str str_suffix(str s, u64 len); /* Get the suffic of a str */
fn str str_skip(str s, u64 len);   /* Skip an amount of chars in a str */
fn str str_chop(str s, u64 amt);   /* Chop an amount of chars from a str */

typedef b32 (*char_is_fn)(u8 c);

fn str str_trim(str s);       /* Trim a str */
fn str str_trim_right(str s); /* Trim right a str */
fn str str_trim_left(str s);  /* Trim left a str */

#define trim(s) str_trim((s))
#define trimr(s) str_trim_right((s))
#define triml(s) str_trim_left((s))
#define preffix(S, LEN) str_preffix((S), (LEN))
#define suffix(S, LEN) str_suffix((S), (LEN))
#define skip(S, LEN) str_skip((S), (LEN))
#define chop(S, LEN) str_chop((S), (LEN))

//~ Helper Functions

fn b32 char_is_space(u8 c);
fn b32 char_is_upper(u8 c);
fn b32 char_is_lower(u8 c);
fn b32 char_is_alpha(u8 c);
fn b32 char_is_slash(u8 c);
fn b32 char_is_digit(u8 c, u32 base);

fn b32 char_is_dot(u8 c);
fn b32 char_is_param(u8 c, u8 compare);

fn u8 lowerc(u8 c);
fn u8 upperc(u8 c);
fn u8 fix_slashc(u8 c);

fn str lowers(Arena *arena, str str);
fn str uppers(Arena *arena, str str);
fn str fix_slashs(Arena *arena, str s);

fn b32 str_match(str a, str b, StringMatchFlags flags);

//~ qvs: str_list methods
fn str_node *str_list_push_node(str_list *list, str_node *node);
fn str_node *
str_list_push_node_set_string(str_list *list, str_node *node, str string);

fn str_node *str_list_push_node_front(str_list *list, str_node *node);
fn str_node *
str_list_push_node_front_set_string(str_list *list, str_node *node, str string);

fn str_node *str_list_push(Arena *arena, str_list *list, str string);
fn str_node *str_list_pushf(Arena *arena, str_list *list, i8 *fmt, ...);
fn str_node *str_list_push_front(Arena *arena, str_list *list, str string);
fn str_node *str_list_push_frontf(Arena *arena, str_list *list, i8 *fmt, ...);

fn str_node *str_list_pop_front(str_list *list);

fn str_list str_list_copy(Arena *arena, str_list *list);

fn str_list str_split(Arena *arena, str s, u64 delimiter_count, u8 *delimiters,
                      StringSplitFlags flags);

fn str str_join(Arena *arena, str_list *list, StringJoin params);

//~ qvs: Helper function to deal with Paths

global read_only struct
{
    str string;
    PathStyle path_style;
} path_style_map[] = {
    {S_LIT(""), PathStyle_Null},
    {S_LIT("relative"), PathStyle_Relative},
    {S_LIT("windows"), PathStyle_WindowsAbsolute},
    {S_LIT("unix"), PathStyle_UnixAbsolute},
    {S_LIT("system"), PathStyle_SystemAbsolute},
};

fn str str_chop_last_slash(str s);
fn str str_skip_last_slash(str s);

fn str str_chop_last_dot(str s);
fn str str_skip_last_dot(str s);

fn PathStyle path_style_from_str(str s);

fn str_list str_split_path(Arena *arena, str s);

fn str str_path_list_join_by_style(Arena *arena, str_list *path,
                                   PathStyle style);

// TODO(qvs):
// - Paths
// - str <=> Integer
// - str <=> Floats

#endif // BASE_STRINGS_H
