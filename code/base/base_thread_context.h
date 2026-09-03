#if !defined(BASE_THREAD_CONTEXT_H)
#define BASE_THREAD_CONTEXT_H

#include "base_defines.h"
#include "base_allocators.h"

typedef struct ThreadContext ThreadContext;
struct ThreadContext
{
    Arena *arenas[2];
};

fn ThreadContext *thread_context_alloc();
fn void thread_context_release(ThreadContext *thread_context);
fn void thread_context_select(ThreadContext *thread_context);
fn ThreadContext *thread_context_selected();

fn Arena *thread_context_get_scratch(Arena **conflicts, u64 count);

#define thread_context_scratch_begin(conflicts, count)                         \
    scratch_begin(thread_context_get_scratch((conflicts), (count)))
#define thread_context_scratch_end(scratch) scratch_end((scratch))

#endif //  BASE_THREAD_CONTEXT_H
