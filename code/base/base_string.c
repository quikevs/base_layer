#define STB_SPRINTF_DECORATE(name) stb_##name
#include <libs/stb/stb_sprintf.h>
#include <stdarg.h>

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
    result.data = ArenaPush_array(arena, u8, size + 1);
    result.size = stb_vsnprintf((char *)result.data, size + 1, fmt, args_copy);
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

fn inline u64 Cstrlen(char *str)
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

fn inline u64 CwstrLen(u16 *str)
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

fn inline str StrRange(u8 *first, u8 *opl)
{
    str result = {first, (u64)(opl - first)};
    return result;
}

fn inline wstr WstrRange(u16 *first, u16 *opl)
{
    wstr result = {first, (u64)(opl - first)};
    return result;
}

//~ qvs: Empty String Constructor
fn inline str StrEmpty()
{
    str result = {0, 0};
    return result;
}

fn inline wstr WstrEmpty()
{
    wstr result = {0, 0};
    return result;
}

//~ qvs: Constructor from C-String

fn inline str StrCstr(char *cstr)
{
    str result = {(u8 *)cstr, Cstrlen(cstr)};
    return result;
}

fn inline wstr WstrCstr(u16 *cstr)
{
    wstr result = {(u16 *)cstr, CwstrLen(cstr)};
    return result;
}

global u8 utf8_class[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                          0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 3, 3, 4, 5};

fn Codepoint Utf8Decode(u8 *str, u64 cap)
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
                result.codepoint = (byte & BITMASK5) << 6;
                result.codepoint |= (cont_byte & BITMASK6);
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
                result.codepoint = (byte & BITMASK4) << 12;
                result.codepoint |= (cont_byte[0] & BITMASK6) << 6;
                result.codepoint |= (cont_byte[1] & BITMASK6);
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
                result.codepoint = (byte & BITMASK3) << 18;
                result.codepoint |= (cont_byte[0] & BITMASK6) << 12;
                result.codepoint |= (cont_byte[1] & BITMASK6) << 6;
                result.codepoint |= (cont_byte[2] & BITMASK6);
                result.size = 4;
            }
        }
        break;
    }
    return result;
}

fn Codepoint Utf16Decode(u16 *str, u64 cap)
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

fn u32 Utf8Encode(u32 codepoint, u8 *out_str)
{
    u32 size = 0;
    if (codepoint <= 0x7F)
    {
        out_str[0] = (u8)codepoint;
        size = 1;
    }
    else if (codepoint <= 0x7FF)
    {
        out_str[0] = (u8)((BITMASK2 << 6) | ((codepoint >> 6) & BITMASK5));
        out_str[1] = (u8)(BIT8 | (codepoint & BITMASK6));
        size = 2;
    }
    else if (codepoint <= 0xFFFF)
    {
        out_str[0] = (u8)((BITMASK3 << 5) | ((codepoint >> 12) & BITMASK4));
        out_str[1] = (u8)(BIT8 | ((codepoint >> 6) & BITMASK6));
        out_str[2] = (u8)(BIT8 | (codepoint & BITMASK6));
        size = 3;
    }
    else if (codepoint <= 0x10FFFF)
    {
        out_str[0] = (u8)((BITMASK4 << 4) | ((codepoint >> 18) & BITMASK3));
        out_str[1] = (u8)(BIT8 | ((codepoint >> 12) & BITMASK6));
        out_str[2] = (u8)(BIT8 | ((codepoint >> 6) & BITMASK6));
        out_str[3] = (u8)(BIT8 | (codepoint & BITMASK6));
        size = 4;
    }
    else
    {
        out_str[0] = '?';
        size = 1;
    }
    return size;
}

fn u32 Utf16Encode(u32 codepoint, u16 *out_str)
{
    u32 size = 1;
    if (codepoint == U32_MAX)
    {
        out_str[0] = (u16)'?';
    }
    else if (codepoint < 0x10000)
    {
        out_str[0] = (u16)codepoint;
    }
    else
    {
        u32 v = codepoint - 0x10000;
        out_str[0] = Safecast_u16(0xD800 + (v >> 10));
        out_str[1] = Safecast_u16(0xDC00 + (v & BITMASK10));
        size = 2;
    }
    return size;
}

fn str StrFromWstr(Arena *arena, wstr input)
{
    str result = {0, 0};
    if (input.size)
    {
        u64 capacity = input.size * 3;
        u8 *str = ArenaPush_array(arena, u8, capacity + 1);
        u16 *pointer = input.data;
        u16 *end = pointer + input.size;
        u64 size = 0;
        Codepoint decoder;
        for (; pointer < end; pointer += decoder.size)
        {
            decoder = Utf16Decode(pointer, end - pointer);
            size += Utf8Encode(decoder.codepoint, str + size);
        }
        str[size] = 0;
        ArenaPop(arena, (capacity - size));
        result = STR(str, size);
    }
    return result;
}

fn wstr WstrFromStr(Arena *arena, str input)
{
    wstr result = WSTR(0, 0);
    if (input.size)
    {
        u64 capacity = input.size * 2;
        u16 *str = ArenaPush_array(arena, u16, capacity + 1);
        u8 *pointer = input.data;
        u8 *end = pointer + input.size;
        u64 size = 0;
        Codepoint decoder;
        for (; pointer < end; pointer += decoder.size)
        {
            decoder = Utf8Decode(pointer, end - pointer);
            size += Utf16Encode(decoder.codepoint, str + size);
        }
        str[size] = 0;
        ArenaPop(arena, (capacity - size) * 2);
        result = WSTR(str, size);
    }
    return result;
}

fn inline str StrCopy(Arena *arena, str source)
{
    str str;
    str.size = source.size;
    str.data = ArenaPush_array(arena, u8, str.size + 1);
    MemoryCopy(str.data, source.data, str.size);
    return str;
}

fn inline wstr WstrCopy(Arena *arena, wstr source)
{
    wstr str;
    str.size = source.size;
    str.data = ArenaPush_array(arena, u16, str.size + 1);
    MemoryCopy(str.data, source.data, str.size);
    return str;
}

fn inline str StrSlice(str s, u64 start, u64 end)
{
    start = ClampTop(s.size, start);
    end = ClampTop(s.size, end);

    s.data += start;
    s.size = end - start;
    return s;
}

fn inline wstr WstrSlice(wstr s, u64 start, u64 end)
{
    start = ClampTop(s.size, start);
    end = ClampTop(s.size, end);

    s.data += start;
    s.size = end - start;
    return s;
}

fn inline str StrCat(Arena *arena, str a, str b)
{
    str result = {0};
    result.size = a.size + b.size;
    result.data = ArenaPush_array(arena, u8, result.size +1);
    MemoryCopy(result.data, a.data, a.size);
    MemoryCopy(result.data + a.size, b.data, b.size);
    return result;
}

// Recurrent Slices..

fn inline str StrPrefix(str s, u64 len)
{
    s.size = ClampTop(s.size, len);
    return s;
}

fn inline str StrSuffix(str s, u64 len)
{
    len = ClampTop(len, s.size);
    s.data = (s.data + s.size) - len;
    s.size = len;
    return s;
}

fn inline str StrSkip(str s, u64 len)
{
    len = ClampTop(s.size, len);
    s.data += len;
    s.size -= len;
    return s;
}

fn inline str StrChop(str s, u64 amt)
{
    amt = ClampTop(s.size, amt);
    s.size -= amt;
    return s;
}

fn inline str StrTrim_(str s, CharIs_fn compare)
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
    str result = StrRange(first, opl);
    return result;
}

fn inline str StrTrim(str s)
{
    str result = StrTrim_(s, CharIs_space);
    return result;
}

fn inline str StrTrimRight(str s)
{
    u8 *first = s.data;
    u8 *opl = s.data + s.size;

    for (; opl > first;)
    {
        opl -= 1;
        if (!CharIs_space(*opl))
        {
            opl += 1;
            break;
        }
    }
    str result = StrRange(s.data, opl);
    return result;
}

fn inline str StrTrimLeft(str s)
{
    u8 *first = s.data;
    u8 *opl = s.data + s.size;

    for (; first < opl; ++first)
    {
        if (!CharIs_space(*first))
        {
            break;
        }
    }

    str result = StrRange(first, opl);
    return result;
}

//~ Helper Functions

fn inline b32 CharIs_space(u8 c)
{
    return (c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == '\f' ||
            c == '\v');
}

fn inline b32 CharIs_upper(u8 c)
{
    return ('A' <= c && c <= 'Z');
}

fn inline b32 CharIs_lower(u8 c)
{
    return ('a' <= c && c <= 'z');
}

fn inline b32 CharIs_alpha(u8 c)
{
    return (CharIs_upper(c) || CharIs_lower(c));
}

fn inline b32 CharIs_slash(u8 c)
{
    return (c == '/' || c == '\\');
}
fn inline b32 CharIs_dot(u8 c)
{
    return (c == '.');
}

fn inline b32 CharIs_param(u8 c, u8 compare)
{
    return (c == compare);
}

fn inline b32 CharIs_digit(u8 c, u32 base)
{
    b32 result = false;
    if (0 < base && base <= 16 && c < ArrayCount(integer_symbol_lookup_table))
    {
        u8 val = integer_symbol_lookup_table[c];
        if (val < base)
        {
            result = 1;
        }
    }
    return result;
}

fn inline u8 LowerChar(u8 c)
{
    if (CharIs_upper(c))
    {
        c += ('a' - 'A');
    }
    return c;
}

fn inline u8 UpperChar(u8 c)
{
    if (CharIs_lower(c))
    {
        c -= ('a' - 'A');
    }
    return c;
}

fn inline u8 FixSlashChar(u8 c)
{
    if (CharIs_slash(c))
    {
        c = '/';
    }
    return c;
}

fn inline str LowerStr(Arena *arena, str str)
{
    str = StrCopy(arena, str);
    for (u64 i = 0; i < str.size; ++i)
    {
        str.data[i] = LowerChar(str.data[i]);
    }
    return str;
}

fn inline str UpperStr(Arena *arena, str str)
{
    str = StrCopy(arena, str);
    for (u64 i = 0; i < str.size; ++i)
    {
        str.data[i] = UpperChar(str.data[i]);
    }
    return str;
}

fn inline str FixSlashStr(Arena *arena, str s)
{
    s = StrCopy(arena, s);
    for (u64 i = 0; i < s.size; ++i)
    {
        s.data[i] = FixSlashChar(s.data[i]);
    }
    return s;
}

fn b32 StrMatch(str a, str b, StringMatchFlags flags)
{
    b32 result = 0;
    if (a.size == b.size && flags == 0)
    {
        result = MemoryMatch(a.data, b.data, a.size);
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
                at = UpperChar(at);
                bt = UpperChar(bt);
            }
            if (slash_insensitive)
            {
                at = FixSlashChar(at);
                bt = FixSlashChar(bt);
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

fn str_node *StrListPushNode(str_list *list, str_node *node)
{
    QueueAppend(list->first, list->last, node);
    list->node_count++;
    list->total_size += node->string.size;
    return node;
}

fn str_node *
StrListPushNodeSetString(str_list *list, str_node *node, str string)
{
    QueueAppend(list->first, list->last, node);
    list->node_count++;
    list->total_size += string.size;
    node->string = string;
    return node;
}

fn str_node *StrListPushNodeFront(str_list *list, str_node *node)
{
    QueuePushFront(list->first, list->last, node);
    list->node_count++;
    list->total_size += node->string.size;
    return node;
}

fn str_node *
StrListPushNodeFrontSetString(str_list *list, str_node *node, str string)
{
    QueuePushFront(list->first, list->last, node);
    list->node_count++;
    list->total_size += string.size;
    node->string = string;
    return node;
}

fn str_node *StrListPush(Arena *arena, str_list *list, str string)
{
    str_node *node = ArenaPush_array(arena, str_node, 1);
    StrListPushNodeSetString(list, node, string);
    return node;
}

fn str_node *StrListPushf(Arena *arena, str_list *list, char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);

    str string = STRFV(arena, fmt, args);
    str_node *node = StrListPush(arena, list, string);
    va_end(args);
    return node;
}

fn str_node *StrListPushFront(Arena *arena, str_list *list, str string)
{
    str_node *node = ArenaPush_array(arena, str_node, 1);
    StrListPushNodeFrontSetString(list, node, string);
    return node;
}

fn str_node *StrListPushFrontf(Arena *arena, str_list *list, char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    str string = STRFV(arena, fmt, args);
    str_node *node = StrListPushFront(arena, list, string);
    va_end(args);
    return node;
}

fn str_node *StrListPopFront(str_list *list)
{
    str_node *node = 0;
    if (list->node_count)
    {
        node = list->first;
        Assert(list->total_size >= list->first->string.size);
        list->node_count--;
        list->total_size -= list->first->string.size;
        QueuePop(list->first, list->last);
    }
    return node;
}

fn str_list StrListCopy(Arena *arena, str_list *list)
{
    str_list result = {0};
    for (str_node *node = list->first; node != 0; node = node->next)
    {
        str_node *new_node = ArenaPush_array(arena, str_node, 1);
        str new_string = StrCopy(arena, node->string);
        StrListPushNodeSetString(&result, new_node, new_string);
    }
    return result;
}

fn str_list StrSplit(Arena *arena, str s, u64 delimiter_count, u8 *delimiters,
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
                str string = StrRange(end, ptr);
                if (keep_empties || string.size > 0)
                {
                    StrListPush(arena, &list, string);
                }
                string = StrRange(ptr + 1, s.data + s.size);
                if (keep_empties || string.size > 0)
                {
                    StrListPush(arena, &list, string);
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
        str string = StrRange(first, ptr);
        if (keep_empties || string.size > 0)
        {
            StrListPush(arena, &list, string);
        }
        ptr += 1;
    }
    return list;
}

fn str StrJoin(Arena *arena, str_list *list, StringJoin params)
{
    str prefix = StrCopy(arena, params.pre);
    str separator = StrCopy(arena, params.sep);
    str suffix = StrCopy(arena, params.post);
    u64 sep_size = separator.size;

    if (separator.size != 0)
        sep_size = separator.size;

    u64 sep_count = 0;
    if (list->node_count > 0)
        sep_count = list->node_count - 1;

    str result = {0};
    result.size =
        sep_count * sep_size + list->total_size + prefix.size + suffix.size;

    u8 *ptr = result.data = ArenaPush_array(arena, u8, result.size + 1);
    if (prefix.size)
    {
        MemoryCopy(ptr, prefix.data, prefix.size);
        ptr += prefix.size;
    }
    for (str_node *node = list->first; node != 0; node = node->next)
    {
        MemoryCopy(ptr, node->string.data, node->string.size);
        ptr += node->string.size;

        if (node->next != 0)
        {
            // Need a separator
            MemoryCopy(ptr, separator.data, separator.size);
            ptr += separator.size;
        }
    }
    if (suffix.size)
    {
        MemoryCopy(ptr, suffix.data, suffix.size);
        ptr += suffix.size;
    }
    *ptr = 0;
    return result;
}

str StrChopLastFun(str s, CharIs_fn compare)
{
    str result = s;

    u64 p = s.size;
    for (; p > 0;)
    {
        --p;
        if (compare(s.data[p]))
        {
            result = StrPrefix(s, p);
            break;
        }
    }
    return result;
}

fn str StrChopLastSlash(str s)
{
    return StrChopLastFun(s, CharIs_slash);
}

fn str StrChopLastDot(str s)
{
    return StrChopLastFun(s, CharIs_dot);
}

fn str StrSkipLastFun(str s, CharIs_fn compare)
{
    str result = s;
    u64 p = s.size;
    for (; p > 0;)
    {
        --p;
        if (compare(s.data[p]))
        {
            result = StrSkip(s, p + 1);
            break;
        }
    }
    return result;
}

fn str StrSkipLastSlash(str s)
{
    return StrSkipLastFun(s, CharIs_slash);
}

fn str StrSkipLastDot(str s)
{
    return StrSkipLastFun(s, CharIs_dot);
}

fn PathStyle PathStyleFromStr(str s)
{
    PathStyle result = PathStyle_Relative;
    if (s.size >= 1 && s.data[0] == '/')
    {
        return PathStyle_UnixAbsolute;
    }
    else if (s.size >= 2 && CharIs_alpha(s.data[0]) && (s.data[1] == ':'))
    {
        if (s.size == 2 || CharIs_slash(s.data[2]))
            return PathStyle_WindowsAbsolute;
    }
    return result;
}

fn str_list StrSplitPath(Arena *arena, str s)
{
    return StrSplit(arena, s, S_EXPAND(S("\\/")), 0);
}

fn str StrPathListJoinByStyle(Arena *arena, str_list *path,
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

    str result = StrJoin(arena, path, params);
    return result;
}
