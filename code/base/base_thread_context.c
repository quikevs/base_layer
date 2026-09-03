
#include "base_defines.h"
#include "base_thread_context.h"

thread_static ThreadContext *thread_context_local;

fn ThreadContext *thread_context_alloc()
{
    Arena *arena0 = arena_init();
    Arena *arena1 = arena_init();

    ThreadContext *thread_context = arena_push_array(arena0, ThreadContext, 1);
    thread_context->arenas[0] = arena0;
    thread_context->arenas[1] = arena1;

    return thread_context;
};

fn void thread_context_release(ThreadContext *thread_context)
{
    arena_release(thread_context->arenas[1]);
    arena_release(thread_context->arenas[0]);
}

fn inline void thread_context_select(ThreadContext *thread_context)
{
    thread_context_local = thread_context;
}
fn inline ThreadContext *thread_context_selected()
{
    return thread_context_local;
}

//~ qvs: Scratch Arenas
fn Arena *thread_context_get_scratch(Arena **conflicts, u64 count)
{
    ThreadContext *tc = thread_context_selected();

    Arena *result = 0;
    Arena **arena_ptr = tc->arenas;

    for (u64 i = 0; i < array_count(tc->arenas); ++i, ++arena_ptr)
    {
        Arena **conflicts_ptr = conflicts;
        b32 has_conflict = false;

        for (u64 j = 0; j < count; ++j, ++conflicts_ptr)
        {
            if (*arena_ptr == *conflicts_ptr)
            {
                has_conflict = true;
                break;
            }
        }
        if (!has_conflict)
        {
            result = *arena_ptr;
            break;
        }
    }
    return result;
}
