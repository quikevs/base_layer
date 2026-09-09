#include <stdio.h>

#include <base/base_include.h>
#include <os/os_include.h>

#include <base/base_include.c>
#include <os/os_include.c>

#define STB_SPRINTF_IMPLEMENTATION
#include <libs/stb/stb_sprintf.h>

global int tests_run;
global int tests_failed;

#define CHECK(cond, desc)                                                      \
    do                                                                         \
    {                                                                          \
        tests_run++;                                                           \
        if (!(cond))                                                           \
        {                                                                      \
            tests_failed++;                                                    \
            printf("[FAIL] %s  (%s:%d)\n", (desc), __FILE__, __LINE__);        \
        }                                                                      \
        else                                                                   \
        {                                                                      \
            printf("[PASS] %s\n", (desc));                                     \
        }                                                                      \
    } while (0)

#define SECTION(name) printf("\n-- %s --\n", (name))

//~ qvs: base_defines.h

fn void TestDefines(void)
{
    SECTION("base_defines");

    CHECK(Min(3, 5) == 3, "Min picks smaller value");
    CHECK(Max(3, 5) == 5, "Max picks larger value");
    CHECK(Clamp(10, 0, 5) == 5, "Clamp caps to max");
    CHECK(Clamp(-10, 0, 5) == 0, "Clamp floors to min");
    CHECK(Clamp01(1.5f) == 1.0f, "Clamp01 caps to 1.0");

    CHECK(IsPower2(64) == 1, "IsPower2(64)");
    CHECK(IsPower2(0) == 0, "IsPower2(0) is false");
    CHECK(IsPower2(100) == 0, "IsPower2(100) is false");

    CHECK(AlignForward(1, 8) == 8, "AlignForward(1,8)");
    CHECK(AlignForward(8, 8) == 8, "AlignForward(8,8) stays put");
    CHECK(AlignBackward(9, 8) == 8, "AlignBackward(9,8)");

    CHECK(KB(1) == 1024, "KB(1)");
    CHECK(MB(1) == 1024 * 1024, "MB(1)");

    CHECK(BIT1 == 1, "BIT1");
    CHECK(BIT32 == 0x80000000, "BIT32");
    CHECK(BITMASK8 == 0xFF, "BITMASK8");

    {
        int arr[7];
        CHECK(ArrayCount(arr) == 7, "ArrayCount");
    }

    {
        int a = 1, b = 2;
        Swap(int, a, b);
        CHECK(a == 2 && b == 1, "Swap(T,A,B) exchanges values");
    }

    CHECK(Safecast_u16(1000) == 1000, "Safecast_u16 in range");
    CHECK(Safecast_u32(70000) == 70000, "Safecast_u32 in range");
}
fn void TestRangesAndDatetime(void)
{
    SECTION("ranges & datetime");

    Range32 r32 = RANGE32(10, 3);
    CHECK(r32.start == 3 && r32.end == 10, "RANGE32 normalizes start<=end");

    srange sr = SRANGE64(-5, -100);
    CHECK(sr.start == -100 && sr.end == -5, "SRANGE64 normalizes start<=end");

    frange fr = FRANGE32(2.0f, 1.0f);
    CHECK(fr.start == 1.0f && fr.end == 2.0f, "FRANGE32 normalizes start<=end");

    Datetime dt = {0};
    dt.year = 2025;
    dt.month = 6;
    dt.day = 15;
    dt.hour = 13;
    dt.min = 45;
    dt.sec = 30;
    dt.msec = 123;

    Densetime dense = ToDensetime(&dt);
    Datetime back = ToDatetime(dense);

    CHECK(back.year == dt.year, "datetime roundtrip: year");
    CHECK(back.month == dt.month, "datetime roundtrip: month");
    CHECK(back.day == dt.day, "datetime roundtrip: day");
    CHECK(back.hour == dt.hour, "datetime roundtrip: hour");
    CHECK(back.min == dt.min, "datetime roundtrip: min");
    CHECK(back.sec == dt.sec, "datetime roundtrip: sec");
    CHECK(back.msec == dt.msec, "datetime roundtrip: msec");
}

fn void TestAllocators(void)
{
    SECTION("base_allocators");

    Arena *arena = ArenaInit("test_allocators_arena");
    CHECK(arena != 0, "ArenaInit returns non-null");

    u64 pos0 = ArenaPosition(arena);
    CHECK(pos0 == ARENA_HEADER_SIZE, "fresh arena position == header size");

    int *scalar = ArenaPush_struct(arena, int);
    *scalar = 42;
    CHECK(*scalar == 42, "ArenaPush_struct is writable");

    u32 *array = ArenaPush_array(arena, u32, 16);
    for (u32 i = 0; i < 16; ++i)
    {
        array[i] = i * i;
    }
    CHECK(array[15] == 225, "ArenaPush_array is writable/indexable");

    void *zeroed = ArenaPush(arena, 64, 8, 1);
    {
        u8 *bytes = (u8 *)zeroed;
        b32 all_zero = 1;
        for (int i = 0; i < 64; ++i)
        {
            if (bytes[i] != 0)
            {
                all_zero = 0;
                break;
            }
        }
        CHECK(all_zero, "ArenaPush(zero=1) returns zeroed memory");
    }

    u64 pos_before_pop = ArenaPosition(arena);
    ArenaPop(arena, 64);
    CHECK(ArenaPosition(arena) == pos_before_pop - 64,
          "arena_pop rewinds position");

    ArenaPopTo(arena, pos0);
    CHECK(ArenaPosition(arena) == pos0,
          "arena_pop_to rewinds to saved position");

    {
        Scratch scratch = ScratchBegin(arena);
        ArenaPush_array(arena, u8, 4096);
        CHECK(ArenaPosition(arena) != scratch.pos,
              "scratch: arena advanced under scratch");
        ScratchEnd(scratch);
        CHECK(ArenaPosition(arena) == scratch.pos,
              "scratch_end restores position");
    }

    {
        Arena *small_arena = ArenaInit_(&(ArenaParams){
            .reserve_size = KB(4), .commit_size = KB(4), .name = "chain_test"});
        u64 total = 0;
        // Odd, alignment-hostile sizes on purpose.
        u64 sizes[] = {1, 3, 5, 7, 9, 11, 13, 17, 4000, 1, 4000, 1, 4000};
        for (u64 i = 0; i < ArrayCount(sizes); ++i)
        {
            void *p = ArenaPush(small_arena, sizes[i], 16, 1);
            CHECK(p != 0, "chained arena_push returns non-null");
            total += sizes[i];
        }
        CHECK(small_arena->current != small_arena,
              "arena chained into a new block");
        ArenaRelease(small_arena);
    }

    ArenaRelease(arena);
}

fn void TestStrings(void)
{
    SECTION("base_string");

    Arena *arena = ArenaInit("test_strings_arena");

    str hello = S("hello");
    CHECK(hello.size == 5, "S() macro captures literal length (no NUL)");

    str copy = StrCopy(arena, hello);
    CHECK(StrMatch(copy, hello, 0) == true , "str_copy round-trips through str_match");

    {
        str cat = StrCat(arena, S("foo"), S("bar"));
        CHECK(cat.size == 6, "str_cat: combined size");
        CHECK(StrMatch(cat, S("foobar"), 0) == true, "str_cat: combined content");
        // KNOWN BUG: str_cat allocates exactly `a.size + b.size` bytes,
        // unlike str_copy/STRFV which allocate `size + 1` for a NUL. Any
        // code that treats a `str` as a C-string after str_cat() will
        // read one byte past the allocation. This CHECK documents the
        // inconsistency; it may read arena scratch bytes rather than 0.
        CHECK(cat.data[cat.size] == 0, "StrCat result is NUL-terminated (currently not guaranteed)");
    }

    {
        str s = StrSlice(S("hello world"), 6, 11);
        CHECK(StrMatch(s, S("world"), 0) == 1, "StrSlice");
    }

    CHECK(StrMatch(StrPrefix(S("hello"), 3), S("hel"), 0), "StrPrefix");
    CHECK(StrMatch(StrSuffix(S("hello"), 3), S("llo"), 0), "StrSuffix");
    CHECK(StrMatch(StrSkip(S("hello"), 2), S("llo"), 0), "StrSkip");
    CHECK(StrMatch(StrChop(S("hello"), 2), S("hel"), 0), "StrChop");

    CHECK(StrMatch(StrTrim(S("  hi  ")), S("hi"), 0), "StrTrim both sides");
    CHECK(StrMatch(StrTrimLeft(S("  hi")), S("hi"), 0), "StrTrimLeft");
    CHECK(StrMatch(StrTrimRight(S("hi  ")), S("hi"), 0), "StrTrimRight");

    CHECK(StrMatch(UpperStr(arena, S("MiXeD")), S("MIXED"), 0), "UpperStr");
    CHECK(StrMatch(LowerStr(arena, S("MiXeD")), S("mixed"), 0), "LowerStr");
    CHECK(StrMatch(FixSlashStr(arena, S("a\\b\\c")), S("a/b/c"), 0), "FixSlashStr");

    CHECK(StrMatch(S("HELLO"), S("hello"), StringMatch_CaseInsensitive) == 1,
          "StrMatch: case-insensitive");
    CHECK(StrMatch(S("a\\b"), S("a/b"), StringMatch_SlashInsensitive) == 1,
          "StrMatch: slash-insensitive");

    {
        str_list list = StrSplit(arena, S("a,b,,c"), 1, (u8 *)",",
                                   StringSplit_KeepEmpties);
        CHECK(list.node_count == 4, "StrSplit KeepEmpties keeps empty fields");

        str_list list2 = StrSplit(arena, S("a,b,,c"), 1, (u8 *)",", 0);
        CHECK(list2.node_count == 3, "StrSplit drops empty fields by default");

        StringJoin join_params = {0};
        join_params.sep = S("-");
        str joined = StrJoin(arena, &list2, join_params);
        CHECK(StrMatch(joined, S("a-b-c"), 0), "StrSplit -> StrJoin round trip");
    }

    {
        str_list list = {0};
        StrListPush(arena, &list, S("first"));
        StrListPush(arena, &list, S("second"));
        CHECK(list.node_count == 2, "StrListPush tracks node_count");
        CHECK(list.total_size == 11, "StrListPush tracks total_size");

        str_node *popped = StrListPopFront(&list);
        CHECK(StrMatch(popped->string, S("first"), 0), "StrListPopFront order (FIFO)");
        CHECK(list.node_count == 1, "StrListPopFront decrements node_count");
    }

    {
        str formatted = STRF(arena, "%d-%s", 7, "widgets");
        // "7-widgets" is 9 characters.
        CHECK(formatted.size == 9, "STRF: reported size matches formatted length");
        CHECK(StrMatch(formatted, S("7-widgets"), 0),
              "STRF: content matches (currently truncated by 1 char - see "
              "STRFV review notes)");
    }

    CHECK(StrMatch(StrChopLastSlash(S("a/b/c.txt")), S("a/b"), 0),
          "StrChopLastSlash");
    CHECK(StrMatch(StrSkipLastSlash(S("a/b/c.txt")), S("c.txt"), 0),
          "StrSkipLastSlash");
    CHECK(StrMatch(StrChopLastDot(S("file.tar.gz")), S("file.tar"), 0),
          "StrChopLastDot");
    CHECK(StrMatch(StrSkipLastDot(S("file.tar.gz")), S("gz"), 0),
          "StrSkipLastDot");

    CHECK(PathStyleFromStr(S("/usr/bin")) == PathStyle_UnixAbsolute,
          "PathStyleFromStr: unix absolute");
    CHECK(PathStyleFromStr(S("C:/Windows")) == PathStyle_WindowsAbsolute,
          "PathStyleFromStr: windows absolute");
    CHECK(PathStyleFromStr(S("relative/path")) == PathStyle_Relative,
          "PathStyleFromStr: relative");

    ArenaRelease(arena);
}

fn void TestCharClassification(void)
{
    SECTION("char classification");

    CHECK(CharIs_space(' ') && CharIs_space('\t') && !CharIs_space('a'),
          "CharIs_space");
    CHECK(CharIs_upper('A') && !CharIs_upper('a'), "CharIs_upper");
    CHECK(CharIs_lower('a') && !CharIs_lower('A'), "CharIs_lower");
    CHECK(CharIs_alpha('z') && !CharIs_alpha('9'), "CharIs_alpha");
    CHECK(CharIs_digit('7', 10) && !CharIs_digit('a', 10), "CharIs_digit base 10");
    CHECK(CharIs_digit('f', 16) && !CharIs_digit('g', 16), "CharIs_digit base 16");

    {
        u32 i;
        for (i = 128; i < 256; ++i)
        {
            CharIs_digit((u8)i, 16); 
        }
    }
}

fn void TestUtf(void)
{
    SECTION("UTF-8 / UTF-16");

    {
        Codepoint cp = Utf8Decode((u8 *)"$", 1);
        CHECK(cp.codepoint == '$' && cp.size == 1, "Utf8Decode: 1-byte ASCII");
    }
    {
        // U+00A2 CENT SIGN, UTF-8: 0xC2 0xA2
        u8 bytes[2] = {0xC2, 0xA2};
        Codepoint cp = Utf8Decode(bytes, 2);
        CHECK(cp.codepoint == 0x00A2 && cp.size == 2, "Utf8Decode: 2-byte");
    }
    {
        // U+20AC EURO SIGN, UTF-8: 0xE2 0x82 0xAC
        u8 bytes[3] = {0xE2, 0x82, 0xAC};
        Codepoint cp = Utf8Decode(bytes, 3);
        CHECK(cp.codepoint == 0x20AC && cp.size == 3, "Utf8Decode: 3-byte");
    }
    {
        // U+1F600 GRINNING FACE, UTF-8: 0xF0 0x9F 0x98 0x80
        u8 bytes[4] = {0xF0, 0x9F, 0x98, 0x80};
        Codepoint cp = Utf8Decode(bytes, 4);
        CHECK(cp.codepoint == 0x1F600 && cp.size == 4, "Utf8Decode: 4-byte");
    }

    {
        u8 out[4] = {0};
        u32 n = Utf8Encode(0x20AC, out);
        CHECK(n == 3 && out[0] == 0xE2 && out[1] == 0x82 && out[2] == 0xAC,
              "Utf8Encode: 3-byte round trip");
    }

    {
        u16 out[2] = {0};
        u32 n = Utf16Encode(0x48, out); // 'H'
        CHECK(n == 1 && out[0] == 0x48, "Utf16Encode: ASCII passthrough");
    }

    {
        u16 out[2] = {0};
        u32 n = Utf16Encode(20000, out); // U+4E20, decimal 20000
        CHECK(n == 1 && out[0] == 0x4E20,
              "Utf16Encode: BMP codepoint >= 10000 (magic-number bug)");
    }

    {
        Arena *arena = ArenaInit("test_utf_arena");

        wstr w = WstrFromStr(arena, S("Hi"));
        CHECK(w.size == 2, "wstr_from_str: size matches input length "
                            "(currently off-by-one, see review notes)");

        str back = StrFromWstr(arena, w);
        CHECK(StrMatch(StrPrefix(back, 2), S("Hi"), 0),
              "StrFromWstr: recovers original text (ignoring any "
              "trailing phantom character)");

        ArenaRelease(arena);
    }
}

fn void TestThreadContext(void)
{
    SECTION("thread_context");

    ThreadContext *tc = ThreadContextAlloc();
    CHECK(tc != 0, "ThreadContextAlloc returns non-null");
    CHECK(tc->arenas[0] != 0 && tc->arenas[1] != 0,
          "ThreadContextAlloc initializes both scratch arenas");

    ThreadContextSelect(tc);
    CHECK(ThreadContextSelected() == tc, "ThreadContextSelect/selected round trip");

    Arena *scratch0 = ThreadContextGetScratch(0, 0);
    CHECK(scratch0 == tc->arenas[0], "ThreadContextGetScratch with no conflicts picks arena 0");

    Arena *conflicts[1] = {scratch0};
    Arena *scratch1 = ThreadContextGetScratch(conflicts, 1);
    CHECK(scratch1 == tc->arenas[1] && scratch1 != scratch0,
          "ThreadContextGetScratch avoids the conflicting arena");

    {
        Scratch s = ThreadContextScratchBegin(0, 0);
        ArenaPush_array(s.arena, u8, 128);
        ThreadContextScratchEnd(s);
    }

    ThreadContextRelease(tc);
}

int main()
{
    printf("base_layer testbed\n");
    printf("Language: %s\n", LANG_CPP ? "C++" : "C");

#if COMPILER_MSVC
    printf("Compiler: MSVC\n");
#elif COMPILER_CLANG
    printf("Compiler: Clang\n");
#elif COMPILER_GCC
    printf("Compiler: GCC\n");
#else
    printf("Compiler: unknown\n");
#endif

    TestDefines();
    TestRangesAndDatetime();
    TestAllocators();
    TestStrings();
    TestCharClassification();
    TestUtf();
    TestThreadContext();

    printf("\n%d/%d checks passed", tests_run - tests_failed, tests_run);
    if (tests_failed)
    {
        printf(" (%d FAILED)\n", tests_failed);
    }
    else
    {
        printf("\n");
    }

    return tests_failed != 0;
}
