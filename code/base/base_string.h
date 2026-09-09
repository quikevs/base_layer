#if !defined(BASE_STRING_H)

#include <stdarg.h>

// String Views

typedef Buffer str;

/*

 Struct Buffer defined in base_defines.h as:

typedef struct Buffer Buffer;
struct Buffer
{
    u8 *data;
    u64 size;
};

 */

typedef struct wstr wstr;
struct wstr
{
    u16 *data;
    u64 size;
};

// String Lists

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

// String Functions

/* String Constructors */

fn str STR(u8 *data, u64 size);
fn str STRFV(Arena *arena, char *fmt, va_list args);
fn str STRF(Arena *arena, char *fmt, ...);

fn wstr WSTR(u16 *data, u64 size);

#define S(s) STR((u8 *)(s), sizeof(s) - 1)
#define S_LIT(s)                                                               \
    {                                                                          \
        (u8 *)(s), sizeof(s) - 1                                               \
    }
#define WS(s) WSTR((u16 *)(s), sizeof(s) - 1)

/* As Format Strings */

#define STR_FMT "%.*s"
#define S_EXPAND(s) (int)((s).size), ((s).data)

/* Len of a C-string */
fn u64 CstrLen(char *str);
fn u64 CwstrLen(u16 *str);

/* Get a substring */
fn str StrRange(u8 *first, u8 *opl);
fn wstr WstrRange(u16 *first, u16 *opl);

/* Creates an empty str */
fn str StrEmpty();
fn wstr WstrEmpty();

/* Creates an str from a C-String*/
fn str StrCstr(char *cstr);
fn wstr WstrCstr(u16 *cwstr);

/* Get single codepoint from utf8 string */
fn Codepoint Utf8Decode(u8 *str, u64 cap);

/* Get a single codepoint from a utf16 string */
fn Codepoint Utf16Decode(u16 *str, u64 cap);

/* Encode a codepoint into a utf-8 rep */
fn u32 Utf8Encode(u32 codepoint, u8 *out_str);

/* Encode a codepoint into a utf-16 rep */
fn u32 Utf16Encode(u32 codepoint, u16 *out_str);

/* Convert a wstr into a str */
fn str Strfrom_wstr(Arena *arena, wstr str);

/* Convert a str into a wstr */
fn wstr Wstrfrom_str(Arena *arena, str str);

/* String Copy */
fn str StrCopy(Arena *arena, str source);
fn wstr WstrCopy(Arena *arena, wstr source);

/* String Slicing */
fn str StrSlice(str str, u64 start, u64 opl);
fn wstr WstrSlice(wstr str, u64 start, u64 opl);

/* Concatenate 2 strs */
fn str StrCat(Arena *arena, str a, str b);

/* Get the prefix of a str */
fn str StrPrefix(str s, u64 len);

/* Get the suffix of a str */
fn str StrSuffix(str s, u64 len);

/* Skip an amount of chars in a str */
fn str StrSkip(str s, u64 len);

/* Chop an amount of chars from a str */
fn str StrChop(str s, u64 amt);

/* Trimmers a str */
fn str StrTrim(str s);
fn str StrTrimRight(str s);
fn str StrTrimLeft(str s);

#define Trim(s) StrTrim((s))
#define TrimR(s) StrTrimRight((s))
#define TrimL(s) StrTrimLeft((s))
#define Preffix(S, LEN) StrPreffix((S), (LEN))
#define Suffix(S, LEN) StrSuffix((S), (LEN))
#define Skip(S, LEN) StrSkip((S), (LEN))
#define Chop(S, LEN) StrChop((S), (LEN))

//~ Helper Functions
typedef b32 (*CharIs_fn)(u8 c);

fn b32 CharIs_space(u8 c);
fn b32 CharIs_upper(u8 c);
fn b32 CharIs_lower(u8 c);
fn b32 CharIs_alpha(u8 c);
fn b32 CharIs_slash(u8 c);
fn b32 CharIs_digit(u8 c, u32 base);

fn b32 CharIs_dot(u8 c);
fn b32 CharIs_param(u8 c, u8 compare);

fn u8 LowerChar(u8 c);
fn u8 UpperChar(u8 c);
fn u8 FixSlashChar(u8 c);

fn str LowerStr(Arena *arena, str str);
fn str UpperStr(Arena *arena, str str);
fn str FixSlashStr(Arena *arena, str s);

fn b32 StrMatch(str a, str b, StringMatchFlags flags);

// String List Methods

fn str_node *StrListPushNode(str_list *list, str_node *node);
fn str_node *
StrListPushNodeSetString(str_list *list, str_node *node, str string);

fn str_node *StrListPushNodeFront(str_list *list, str_node *node);
fn str_node *
StrListPushNodeFrontSetString(str_list *list, str_node *node, str string);

fn str_node *StrListPush(Arena *arena, str_list *list, str string);
fn str_node *StrListPushf(Arena *arena, str_list *list, char *fmt, ...);
fn str_node *StrListPushFront(Arena *arena, str_list *list, str string);
fn str_node *StrListPushFrontf(Arena *arena, str_list *list, char *fmt, ...);

fn str_node *StrListPopFront(str_list *list);

fn str_list StrListCopy(Arena *arena, str_list *list);

fn str_list StrSplit(Arena *arena, str s, u64 delimiter_count, u8 *delimiters,
                      StringSplitFlags flags);

fn str StrJoin(Arena *arena, str_list *list, StringJoin params);

//~ qvs: Helper function to deal with Paths

global struct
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

fn str StrChopLastSlash(str s);
fn str StrSkipLastSlash(str s);

fn str StrChopLastDot(str s);
fn str StrSkipLastDot(str s);

fn PathStyle PathStyleFromStr(str s);

fn str_list StrSplitPath(Arena *arena, str s);

fn str StrPathListJoinByStyle(Arena *arena, str_list *path,
                                   PathStyle style);

// TODO(qvs):
// - Paths
// - str <=> Integer
// - str <=> Floats

#define BASE_STRING_H
#endif
