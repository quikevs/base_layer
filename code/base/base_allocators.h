#if !defined(BASE_ALLOCATORS_H)

/*
 *  Arena/Linear Allocator
 */

typedef struct ArenaParams ArenaParams;
struct ArenaParams
{
    u64 reserve_size;
    u64 commit_size;
    const char *source_file;
    i32 source_file_line;
    const char *name;
};

#define ARENA_HEADER_SIZE 128

typedef struct Arena Arena;
struct Arena
{
    Arena *prev;
    Arena *current;
    u64 res_size;
    u64 cmt_size;
    u64 base_pos;
    u64 res;
    u64 cmt;
    u64 pos;
    const char *source_file;
    int source_file_line;
    const char *name;
};

static_assert((sizeof(Arena) <= ARENA_HEADER_SIZE),
              "Expected Arena Header size of 128 Bytes or less.");

typedef struct Scratch Scratch;
struct Scratch
{
    Arena *arena;
    u64 pos;
};

global u64 arena_default_reserve_size = MB(64);
global u64 arena_default_commit_size = KB(64);

fn Arena *ArenaInit_(ArenaParams *params);

#if defined(__cplusplus)

fn Arena *ArenaInit_(u64 reserve_size, u64 commit_size, const char *source_file,
                     i32 source_file_line, const char *name = "")
{
    ArenaParams params = {};
    params.reserve_size = reserve_size;
    params.commit_size = commit_size;
    params.source_file = source_file;
    params.source_file_line = source_file_line;
    params.name = name;
    return ArenaInit_(&params);
}

#define ArenaInit(...)                                                         \
    ArenaInit_(arena_default_reserve_size, arena_default_commit_size,          \
               __FILE__, __LINE__ __VA_OPT__(,) __VA_ARGS__)

#else

#define ArenaInit(...)                                                         \
    ArenaInit_(&(ArenaParams){.reserve_size = arena_default_reserve_size,      \
                              .commit_size = arena_default_commit_size,        \
                              .source_file = __FILE__,                         \
                              .source_file_line = __LINE__ __VA_OPT__(,)                    \
                              __VA_ARGS__})

#endif

fn void ArenaRelease(Arena *arena);

fn void *ArenaPush(Arena *arena, u64 size, u64 align, b32 zero);

#define ArenaPush_struct(ARENA, T)                                             \
    (T *)ArenaPush((ARENA), sizeof(T), Max(8, AlignOf(T)), 0)

#define ArenaPush_array(ARENA, T, COUNT)                                       \
    (T *)ArenaPush((ARENA), sizeof(T) * (COUNT), Max(8, AlignOf(T)), 0)

fn u64 ArenaPosition(Arena *arena);

fn void ArenaPopTo(Arena *arena, u64 position);
fn void ArenaPop(Arena *arena, u64 amount);

fn void ArenaClear(Arena *arena);

fn Scratch ScratchBegin(Arena *arena);
fn void ScratchEnd(Scratch temp);

#define BASE_ALLOCATORS_H
#endif // BASE_ALLOCATORS_H
