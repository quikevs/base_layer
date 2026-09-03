//~ qvs: Implementation

#define STB_SPRINTF_DECORATE(name) stb_##name
#include <libs/stb/stb_sprintf.h>
#include <stdarg.h>

#include "base_defines.h"
#include "base_allocators.h"
#include "base_string.h"

global const u8 integer_symbol_lookup_table[128] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

//~ qvs: Constructor from literal
fn inline str STR(u8 *data, u64 size)
{
    str result = {data, size};
    return result;
}

fn inline str STRFV(Arena *arena, char *fmt, va_list args)
{
    va_list args_copy;
    va_copy(args_copy, args);
    u32 size = stb_vsnprintf(0, 0, fmt, args);
    str result = {0};
    result.data = arena_push_array(arena, u8, size);
    result.size = stb_vsnprintf((char *)result.data, size, fmt, args_copy);
    result.data[size] = 0;
    va_end(args_copy);
    return result;
}

fn inline str STRF(Arena *arena, char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    str result = STRFV(arena, fmt, args);
    va_end(args);
    return result;
}

fn inline wstr WSTR(u16 *data, u64 size)
{
    wstr result = {data, size};
    return result;
}

fn inline u64 cstr_len(char *str)
{
    u64 len = 0;
    if (str)
    {
        u8 *p = (u8 *)str;
        for (; *p != 0; ++p)
            ;
        len = (u64)(p - (u8 *)str);
    }
    return len;
};

fn inline u64 cwstr_len(u16 *str)
{
    u64 len = 0;
    if (str)
    {
        u16 *p = str;
        for (; *p != 0; ++p)
            ;
        len = (u64)(p - str);
    }
    return len;
};

fn inline str str_range(u8 *first, u8 *opl)
{
    str result = {first, (u64)(opl - first)};
    return result;
}

fn inline wstr wstr_range(u16 *first, u16 *opl)
{
    wstr result = {first, (u64)(opl - first)};
    return result;
}

//~ qvs: Empty String Constructor
fn inline str str_empty()
{
    str result = {0, 0};
    return result;
}

fn inline wstr wstr_empty()
{
    wstr result = {0, 0};
    return result;
}

//~ qvs: Constructor from C-String

fn inline str str_cstr(char *cstr)
{
    str result = {(u8 *)cstr, cstr_len(cstr)};
    return result;
}

fn inline wstr wstr_cstr(u16 *cstr)
{
    wstr result = {(u16 *)cstr, cwstr_len(cstr)};
    return result;
}

global u8 utf8_class[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                          0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 3, 3, 4, 5};

fn Codepoint utf8_decode(u8 *str, u64 cap)
{
    Codepoint result = {1, U32_MAX};
    u8 byte = str[0];
    u8 byte_class = utf8_class[byte >> 3];

    switch (byte_class)
    {
    case 1:
        result.codepoint = byte;
        break;
    case 2:
        if (1 < cap)
        {
            u8 cont_byte = str[1];
            if (utf8_class[cont_byte >> 3] == 0)
            {
                result.codepoint = (byte & bitmask5) << 6;
                result.codepoint |= (cont_byte & bitmask6);
                result.size = 2;
            }
        }
        break;
    case 3:
        if (2 < cap)
        {
            u8 cont_byte[2] = {str[1], str[2]};
            if (utf8_class[cont_byte[0] >> 3] == 0 &&
                utf8_class[cont_byte[1] >> 3] == 0)
            {
                result.codepoint = (byte & bitmask4) << 12;
                result.codepoint |= (cont_byte[0] & bitmask6) << 6;
                result.codepoint |= (cont_byte[1] & bitmask6);
                result.size = 3;
            }
        }
        break;
    case 4:
        if (3 < cap)
        {
            u8 cont_byte[3] = {str[1], str[2], str[3]};
            if (utf8_class[cont_byte[0] >> 3] == 0 &&
                utf8_class[cont_byte[1] >> 3] == 0 &&
                utf8_class[cont_byte[2] >> 3] == 0)
            {
                result.codepoint = (byte & bitmask3) << 18;
                result.codepoint |= (cont_byte[0] & bitmask6) << 12;
                result.codepoint |= (cont_byte[1] & bitmask6) << 6;
                result.codepoint |= (cont_byte[2] & bitmask6);
                result.size = 4;
            }
        }
        break;
    }
    return result;
}

fn Codepoint utf16_decode(u16 *str, u64 cap)
{
    Codepoint result = {1, U32_MAX};
    result.codepoint = str[0];
    result.size = 1;

    if (cap > 1 && 0xD800 <= str[0] && str[0] < 0xDC00 && 0xDC00 <= str[1] &&
        str[1] < 0xE000)
    {
        result.codepoint =
            ((str[0] - 0xD800) << 10) | ((str[1] - 0xDC00) + 0x10000);
        result.size = 2;
    }

    return result;
}

fn u32 utf8_encode(u32 codepoint, u8 *out_str)
{
    u32 size = 0;
    if (codepoint <= 0x7F)
    {
        out_str[0] = (u8)codepoint;
        size = 1;
    }
    else if (codepoint <= 0x7FF)
    {
        out_str[0] = (u8)((bitmask2 << 6) | ((codepoint >> 6) & bitmask5));
        out_str[1] = (u8)(bit8 | (codepoint & bitmask6));
        size = 2;
    }
    else if (codepoint <= 0xFFFF)
    {
        out_str[0] = (u8)((bitmask3 << 5) | ((codepoint >> 12) & bitmask4));
        out_str[1] = (u8)(bit8 | ((codepoint >> 6) & bitmask6));
        out_str[2] = (u8)(bit8 | (codepoint & bitmask6));
        size = 3;
    }
    else if (codepoint <= 0x10FFFF)
    {
        out_str[0] = (u8)((bitmask4 << 4) | ((codepoint >> 18) & bitmask3));
        out_str[1] = (u8)(bit8 | ((codepoint >> 12) & bitmask6));
        out_str[2] = (u8)(bit8 | ((codepoint >> 6) & bitmask6));
        out_str[3] = (u8)(bit8 | (codepoint & bitmask6));
        size = 4;
    }
    else
    {
        out_str[0] = '?';
        size = 1;
    }
    return size;
}

fn u32 utf16_encode(u32 codepoint, u16 *out_str)
{
    u32 size = 1;
    if (codepoint == U32_MAX)
    {
        out_str[0] = (u16)'?';
    }
    else if (codepoint < 10000)
    {
        out_str[0] = (u16)codepoint;
    }
    else
    {
        u32 v = codepoint - 0x10000;
        out_str[0] = safecast_u16(0xD800 + (v >> 10));
        out_str[1] = safecast_u16(0xDC00 + (v & bitmask10));
        size = 2;
    }
    return size;
}

fn str str_from_wstr(Arena *arena, wstr input)
{
    str result = {0, 0};
    if (input.size)
    {
        u64 capacity = input.size * 3;
        u8 *str = arena_push_array(arena, u8, capacity + 1);
        u16 *pointer = input.data;
        u16 *end = pointer + input.size;
        u64 size = 0;
        Codepoint decoder;
        for (; pointer < end; pointer += decoder.size)
        {
            decoder = utf16_decode(pointer, end - pointer);
            size += utf8_encode(decoder.codepoint, str + size);
        }
        str[size] = 0;
        arena_pop(arena, (capacity - size));
        result = STR(str, size);
    }
    return result;
}

fn wstr wstr_from_str(Arena *arena, str input)
{
    wstr result = WSTR(0, 0);
    if (input.size)
    {
        u64 capacity = input.size * 2;
        u16 *str = arena_push_array(arena, u16, capacity + 1);
        u8 *pointer = input.data;
        u8 *end = pointer + input.size;
        u64 size = 0;
        Codepoint decoder;
        for (; pointer <= end; pointer += decoder.size)
        {
            decoder = utf8_decode(pointer, end - pointer);
            size += utf16_encode(decoder.codepoint, str + size);
        }
        str[size] = 0;
        arena_pop(arena, (capacity - size) * 2);
        result = WSTR(str, size);
    }
    return result;
}

fn inline str str_copy(Arena *arena, str source)
{
    str str;
    str.size = source.size;
    str.data = arena_push_array(arena, u8, str.size + 1);
    memory_copy(str.data, source.data, str.size);
    return str;
}

fn inline wstr wstr_copy(Arena *arena, wstr source)
{
    wstr str;
    str.size = source.size;
    str.data = arena_push_array(arena, u16, str.size + 1);
    memory_copy(str.data, source.data, str.size);
    return str;
}

fn inline str str_slice(str s, u64 start, u64 end)
{
    start = clamp_top(s.size, start);
    end = clamp_top(s.size, end);

    s.data += start;
    s.size = end - start;
    return s;
}

fn inline wstr wstr_slice(wstr s, u64 start, u64 end)
{
    start = clamp_top(s.size, start);
    end = clamp_top(s.size, end);

    s.data += start;
    s.size = end - start;
    return s;
}

fn inline str str_cat(Arena *arena, str a, str b)
{
    str result = {0};
    result.size = a.size + b.size;
    result.data = arena_push_array(arena, u8, result.size);
    memory_copy(result.data, a.data, a.size);
    memory_copy(result.data + a.size, b.data, b.size);
    return result;
}

// Recurrent Slices..

fn inline str str_prefix(str s, u64 len)
{
    s.size = clamp_top(s.size, len);
    return s;
}

fn inline str str_suffix(str s, u64 len)
{
    len = clamp_top(len, s.size);
    s.data = (s.data + s.size) - len;
    s.size = len;
    return s;
}

fn inline str str_skip(str s, u64 len)
{
    len = clamp_top(s.size, len);
    s.data += len;
    s.size -= len;
    return s;
}

fn inline str str_chop(str s, u64 amt)
{
    amt = clamp_top(s.size, amt);
    s.size -= amt;
    return s;
}

fn inline str str_trim_(str s, char_is_fn compare)
{
    u8 *first = s.data;
    u8 *opl = s.data + s.size;
    // Forward pass
    for (; first < opl; ++first)
    {
        if (!compare(*first))
        {
            break;
        }
    }
    // Backward pass
    for (; opl > first;)
    {
        opl -= 1;
        if (!compare(*opl))
        {
            opl += 1;
            break;
        }
    }
    str result = str_range(first, opl);
    return result;
}

fn inline str str_trim(str s)
{
    str result = str_trim_(s, char_is_space);
    return result;
}

fn inline str str_trim_right(str s)
{
    u8 *first = s.data;
    u8 *opl = s.data + s.size;

    for (; opl > first;)
    {
        opl -= 1;
        if (!char_is_space(*opl))
        {
            opl += 1;
            break;
        }
    }
    str result = str_range(s.data, opl);
    return result;
}

fn inline str str_trim_left(str s)
{
    u8 *first = s.data;
    u8 *opl = s.data + s.size;

    for (; first < opl; ++first)
    {
        if (!char_is_space(*first))
        {
            break;
        }
    }

    str result = str_range(s.data, opl);
    return result;
}

//~ Helper Functions

fn inline b32 char_is_space(u8 c)
{
    return (c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == '\f' ||
            c == '\v');
}

fn inline b32 char_is_upper(u8 c)
{
    return ('A' <= c && c <= 'Z');
}

fn inline b32 char_is_lower(u8 c)
{
    return ('a' <= c && c <= 'z');
}

fn inline b32 char_is_alpha(u8 c)
{
    return (char_is_upper(c) || char_is_lower(c));
}

fn inline b32 char_is_slash(u8 c)
{
    return (c == '/' || c == '\\');
}
fn inline b32 char_is_dot(u8 c)
{
    return (c == '.');
}

fn inline b32 char_is_param(u8 c, u8 compare)
{
    return (c == compare);
}

fn inline b32 char_is_digit(u8 c, u32 base)
{
    b32 result = false;
    if (0 < base && base <= 16)
    {
        u8 val = integer_symbol_lookup_table[c];
        if (val < base)
        {
            result = 1;
        }
    }
    return result;
}

fn inline u8 lowerc(u8 c)
{
    if (char_is_upper(c))
    {
        c += ('a' - 'A');
    }
    return c;
}

fn inline u8 upperc(u8 c)
{
    if (char_is_lower(c))
    {
        c -= ('a' - 'A');
    }
    return c;
}

fn inline u8 fix_slashc(u8 c)
{
    if (char_is_slash(c))
    {
        c = '/';
    }
    return c;
}

fn inline str lowers(Arena *arena, str str)
{
    str = str_copy(arena, str);
    for (u64 i = 0; i < str.size; ++i)
    {
        str.data[i] = lowerc(str.data[i]);
    }
    return str;
}

fn inline str uppers(Arena *arena, str str)
{
    str = str_copy(arena, str);
    for (u64 i = 0; i < str.size; ++i)
    {
        str.data[i] = upperc(str.data[i]);
    }
    return str;
}

fn inline str fix_slashs(Arena *arena, str s)
{
    s = str_copy(arena, s);
    for (u64 i = 0; i < s.size; ++i)
    {
        s.data[i] = fix_slashc(s.data[i]);
    }
    return s;
}

fn b32 str_match(str a, str b, StringMatchFlags flags)
{
    b32 result = 0;
    if (a.size == b.size && flags == 0)
    {
        result = memory_match(a.data, b.data, a.size);
    }
    else
    {
        b32 case_insensitive = (flags & StringMatch_CaseInsensitive);
        b32 slash_insensitive = (flags & StringMatch_SlashInsensitive);
        result = 1;
        for (u64 i = 0; i < a.size; ++i)
        {
            u8 at = a.data[i];
            u8 bt = b.data[i];

            if (case_insensitive)
            {
                at = upperc(at);
                bt = upperc(bt);
            }
            if (slash_insensitive)
            {
                at = fix_slashc(at);
                bt = fix_slashc(bt);
            }
            if (at != bt)
            {
                result = 0;
                break;
            }
        }
    }
    return result;
}

//~ str list Methods

fn str_node *str_list_push_node(str_list *list, str_node *node)
{
    queue_append(list->first, list->last, node);
    list->node_count++;
    list->total_size += node->string.size;
    return node;
}

fn str_node *
str_list_push_node_set_string(str_list *list, str_node *node, str string)
{
    queue_append(list->first, list->last, node);
    list->node_count++;
    list->total_size += string.size;
    node->string = string;
    return node;
}

fn str_node *str_list_push_node_front(str_list *list, str_node *node)
{
    queue_push_front(list->first, list->last, node);
    list->node_count++;
    list->total_size += node->string.size;
    return node;
}

fn str_node *
str_list_push_node_front_set_string(str_list *list, str_node *node, str string)
{
    queue_push_front(list->first, list->last, node);
    list->node_count++;
    list->total_size += string.size;
    node->string = string;
    return node;
}

fn str_node *str_list_push(Arena *arena, str_list *list, str string)
{
    str_node *node = arena_push_array(arena, str_node, 1);
    str_list_push_node_set_string(list, node, string);
    return node;
}

fn str_node *str_list_pushf(Arena *arena, str_list *list, char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);

    str string = STRFV(arena, fmt, args);
    str_node *node = str_list_push(arena, list, string);
    va_end(args);
    return node;
}

fn str_node *str_list_push_front(Arena *arena, str_list *list, str string)
{
    str_node *node = arena_push_array(arena, str_node, 1);
    str_list_push_node_front_set_string(list, node, string);
    return node;
}

fn str_node *str_list_push_frontf(Arena *arena, str_list *list, char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    str string = STRFV(arena, fmt, args);
    str_node *node = str_list_push_front(arena, list, string);
    va_end(args);
    return node;
}

fn str_node *str_list_pop_front(str_list *list)
{
    str_node *node = 0;
    if (list->node_count)
    {
        node = list->first;
        assert(list->total_size >= list->first->string.size);
        list->node_count--;
        list->total_size -= list->first->string.size;
        queue_pop(list->first, list->last);
    }
    return node;
}

fn str_list str_list_copy(Arena *arena, str_list *list)
{
    str_list result = {0};
    for (str_node *node = list->first; node != 0; node = node->next)
    {
        str_node *new_node = arena_push_array(arena, str_node, 1);
        str new_string = str_copy(arena, node->string);
        str_list_push_node_set_string(&result, new_node, new_string);
    }
    return result;
}

fn str_list str_split(Arena *arena, str s, u64 delimiter_count, u8 *delimiters,
                      StringSplitFlags flags)
{
    str_list list = {0};
    b32 keep_empties = (flags & StringSplit_KeepEmpties);
    b32 split_once = (flags & StringSplit_SplitOnce);
    b32 split_at_right = (flags & StringSplit_SplitOnceRight);

    if (split_at_right)
    {
        u8 *ptr = s.data + s.size - 1;
        u8 *end = s.data;
        for (; ptr > end; ptr -= 1)
        {
            u8 c = *ptr;
            b32 is_delimiter = false;
            for (u64 i = 0; i < delimiter_count; ++i)
            {
                if (delimiters[i] == c)
                {
                    is_delimiter = true;
                    break;
                }
            }
            if (is_delimiter)
            {
                str string = str_range(end, ptr);
                if (keep_empties || string.size > 0)
                {
                    str_list_push(arena, &list, string);
                }
                string = str_range(ptr + 1, s.data + s.size);
                if (keep_empties || string.size > 0)
                {
                    str_list_push(arena, &list, string);
                }
                return list;
            }
        }
    }

    u8 *ptr = s.data;
    u8 *end = s.data + s.size;
    u64 splits = 0;
    for (; ptr < end;)
    {
        u8 *first = ptr;
        for (; ptr < end; ptr += 1)
        {
            u8 c = *ptr;
            b32 is_delimiter = 0;
            if (!(split_once && splits))
            {
                for (u64 i = 0; i < delimiter_count; ++i)
                {
                    if (delimiters[i] == c)
                    {
                        is_delimiter = true;
                        break;
                    }
                }
                if (is_delimiter)
                {
                    break;
                }
            }
        }
        splits++;
        str string = str_range(first, ptr);
        if (keep_empties || string.size > 0)
        {
            str_list_push(arena, &list, string);
        }
        ptr += 1;
    }
    return list;
}

fn str str_join(Arena *arena, str_list *list, StringJoin params)
{
    str prefix = str_copy(arena, params.pre);
    str separator = str_copy(arena, params.sep);
    str suffix = str_copy(arena, params.post);
    u64 sep_size = separator.size;

    if (separator.size != 0)
        sep_size = separator.size;

    u64 sep_count = 0;
    if (list->node_count > 0)
        sep_count = list->node_count - 1;

    str result = {0};
    result.size =
        sep_count * sep_size + list->total_size + prefix.size + suffix.size;

    u8 *ptr = result.data = arena_push_array(arena, u8, result.size + 1);
    if (prefix.size)
    {
        memory_copy(ptr, prefix.data, prefix.size);
        ptr += prefix.size;
    }
    for (str_node *node = list->first; node != 0; node = node->next)
    {
        memory_copy(ptr, node->string.data, node->string.size);
        ptr += node->string.size;

        if (node->next != 0)
        {
            // Need a separator
            memory_copy(ptr, separator.data, separator.size);
            ptr += separator.size;
        }
    }
    if (suffix.size)
    {
        memory_copy(ptr, suffix.data, suffix.size);
        ptr += suffix.size;
    }
    *ptr = 0;
    return result;
}

str str_chop_last_fun(str s, char_is_fn compare)
{
    str result = s;

    u64 p = s.size;
    for (; p > 0;)
    {
        --p;
        if (compare(s.data[p]))
        {
            result = str_prefix(s, p);
            break;
        }
    }
    return result;
}

fn str str_chop_last_slash(str s)
{
    return str_chop_last_fun(s, char_is_slash);
}

fn str str_chop_last_dot(str s)
{
    return str_chop_last_fun(s, char_is_dot);
}

fn str str_skip_last_fun(str s, char_is_fn compare)
{
    str result = s;
    u64 p = s.size;
    for (; p > 0;)
    {
        --p;
        if (compare(s.data[p]))
        {
            result = str_skip(s, p + 1);
            break;
        }
    }
    return result;
}

fn str str_skip_last_slash(str s)
{
    return str_skip_last_fun(s, char_is_slash);
}

fn str str_skip_last_dot(str s)
{
    return str_skip_last_fun(s, char_is_dot);
}

fn PathStyle path_style_from_str(str s)
{
    PathStyle result = PathStyle_Relative;
    if (s.size >= 1 && s.data[0] == '/')
    {
        return PathStyle_UnixAbsolute;
    }
    else if (s.size >= 2 && char_is_alpha(s.data[0]) && (s.data[1] == ':'))
    {
        if (s.size == 2 || char_is_slash(s.data[2]))
            return PathStyle_WindowsAbsolute;
    }
    return result;
}

fn str_list str_split_path(Arena *arena, str s)
{
    return str_split(arena, s, S_EXPAND(S("\\/")), 0);
}

fn str str_path_list_join_by_style(Arena *arena, str_list *path,
                                   PathStyle style)
{
    StringJoin params = {0};
    switch (style)
    {
    case PathStyle_Null:
        break;
    case PathStyle_Relative:
    case PathStyle_WindowsAbsolute:
        params.sep = S("/");
        break;
    case PathStyle_UnixAbsolute:
        params.pre = S("/");
        params.sep = S("/");
        break;
    }

    str result = str_join(arena, path, params);
    return result;
}