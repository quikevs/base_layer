#if !defined(BASE_ALLOCATORS_H)
#define BASE_ALLOCATORS_H

#include "base_defines.h"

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
    i32 source_file_line;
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

fn Arena *arena_init_(ArenaParams *params);

#if defined(__cplusplus)

fn Arena *
arena_init_(u64 reserve_size, u64 commit_size, const char *source_file,
            i32 source_file_line, const char *name = "")
{
    ArenaParams params = {};
    params.reserve_size = reserve_size;
    params.commit_size = commit_size;
    params.source_file = source_file;
    params.source_file_line = source_file_line;
    params.name = name;
    return arena_init_(&params);
}

#define arena_init(...)                                                        \
    arena_init_(arena_default_reserve_size, arena_default_commit_size,         \
                __FILE__, __LINE__, __VA_ARGS__)

#else

#define arena_init(...)                                                        \
    arena_init_(&(ArenaParams){.reserve_size = arena_default_reserve_size,     \
                               .commit_size = arena_default_commit_size,       \
                               .source_file = __FILE__,                        \
                               .source_file_line = __LINE__,                   \
                               __VA_ARGS__})

#endif

fn void arena_release(Arena *arena);

fn void *arena_push(Arena *arena, u64 size, u64 align, b32 zero);

#define arena_push_struct(ARENA, T)                                            \
    (T *)arena_push((ARENA), sizeof(T), max_of(8, align_of(T)), 0)

#define arena_push_array(ARENA, T, COUNT)                                      \
    (T *)arena_push((ARENA), sizeof(T) * (COUNT), max_of(8, align_of(T)), 0)

fn u64 arena_position(Arena *arena);

fn void arena_pop_to(Arena *arena, u64 position);
fn void arena_pop(Arena *arena, u64 amount);

fn void arena_clear(Arena *arena);

fn Scratch scratch_begin(Arena *arena);
fn void scratch_end(Scratch temp);

#endif // BASE_ALLOCATORS_H
