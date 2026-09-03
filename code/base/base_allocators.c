#include "base_defines.h"
#include "base_allocators.h"
#include <os/os_memory.h>
#include <os/os_system.h>

fn Arena *arena_init_(ArenaParams *params)
{
    u64 res_size = params->reserve_size;
    u64 com_size = params->commit_size;

    void *base = 0;

    //~ qvs: Memory alignment to system page size.

    res_size = align_forward(res_size, os_get_system_info()->page_size);
    com_size = align_forward(com_size, os_get_system_info()->page_size);

    base = os_memory_reserve(res_size);
    os_memory_commit(base, com_size);

    //~ TODO(qvs): Logging (annotations)

    Arena *arena = (Arena *)base;
    arena->current = arena;
    arena->cmt_size = params->commit_size;
    arena->res_size = params->reserve_size;
    arena->base_pos = 0;
    arena->pos = ARENA_HEADER_SIZE;
    arena->cmt = com_size;
    arena->res = res_size;
    arena->source_file = params->source_file;
    arena->source_file_line = params->source_file_line;
    arena->name = params->name;

    return arena;
}

fn void arena_release(Arena *arena)
{
    for (Arena *n = arena->current, *prev = 0; n != 0; n = prev)
    {
        prev = n->prev;
        os_memory_release(n, n->res);
    }
};

fn void *arena_push(Arena *arena, u64 size, u64 align, b32 zero)
{
    assert(is_power2(align));

    // Determine position pre and post push
    Arena *current = arena->current;
    u64 pre_pos = align_forward(current->pos, align);
    u64 post_pos = pre_pos + size;

    u64 size_to_zero = 0;
    if (zero)
    {
        size_to_zero = min(current->cmt, post_pos) - pre_pos;
    }

    // If we try to go beyond the reserved size for this arena, we either fail
    // or chain it, deppending on the flag ArenaFlag::NoChain
    if (current->res < post_pos)
    {
        Arena *new_block = 0;
        u64 reserve_size = current->res_size;
        u64 commit_size = current->cmt_size;

        if (size + ARENA_HEADER_SIZE > reserve_size)
        {
            reserve_size = align_forward(size + ARENA_HEADER_SIZE, align);
            commit_size = align_forward(size + ARENA_HEADER_SIZE, align);
        }
        ArenaParams params = {reserve_size, commit_size, current->source_file,
                              current->source_file_line, 0};
        new_block = arena_init_(&params);

        size_to_zero =
            0; // We dont need to zero the memory as this is a new block

        new_block->base_pos = current->base_pos + current->res;
        stack_push_n(arena->current, new_block, prev);

        current = new_block;
        pre_pos = align_forward(current->pos, align);
        post_pos = pre_pos + size;
    }

    //~ qvs: commit new pages if needed
    if (current->cmt < post_pos)
    {
        u64 commit_post_aling = post_pos + current->cmt_size - 1;
        commit_post_aling -= commit_post_aling & current->cmt_size;

        u64 commit_clamped = clamp_top(commit_post_aling, current->res);

        u64 commit_size = commit_clamped - current->cmt;
        u8 *cmt_ptr = (u8 *)current + current->cmt;
        os_memory_commit(cmt_ptr, commit_size);
        current->cmt = commit_clamped;
    }
    // We have enough memory now, push the element

    void *result = 0;
    if (current->cmt >= post_pos)
    {
        result = (u8 *)current + pre_pos;
        current->pos = post_pos;
        memory_zero(result, size_to_zero);
    }
    return result;
}

fn u64 arena_position(Arena *arena)
{
    Arena *current = arena;
    u64 pos = current->base_pos + current->pos;
    return pos;
}

fn void arena_pop_to(Arena *arena, u64 position)
{
    u64 big_pos = clamp_bottom(ARENA_HEADER_SIZE, position);
    Arena *current = arena->current;
    for (Arena *prev = 0; current->base_pos >= big_pos; current = prev)
    {
        prev = current->prev;
        os_memory_release(current, current->res);
    }

    arena->current = current;
    u64 new_pos = big_pos - current->base_pos;
    assert_always(new_pos <= current->pos);
    current->pos = new_pos;
}

fn inline void arena_clear(Arena *arena)
{
    arena_pop_to(arena, 0);
}

fn inline void arena_pop(Arena *arena, u64 amount)
{
    u64 pos_old = arena_position(arena);
    u64 pos_new = pos_old;
    if (amount < pos_old)
        pos_new = pos_old - amount;
    arena_pop_to(arena, pos_new);
}

fn inline Scratch scratch_begin(Arena *arena)
{
    u64 pos = arena_position(arena);
    Scratch temp = {arena, pos};
    return temp;
}

fn inline void scratch_end(Scratch scratch)
{
    arena_pop_to(scratch.arena, scratch.pos);
}
