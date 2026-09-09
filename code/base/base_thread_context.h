#if !defined(BASE_THREAD_CONTEXT_H)
#define BASE_THREAD_CONTEXT_H

typedef struct ThreadContext ThreadContext;
struct ThreadContext
{
    Arena *arenas[2];
};

fn ThreadContext *ThreadContextAlloc();
fn void ThreadContextRelease(ThreadContext *thread_context);
fn void ThreadContextSelect(ThreadContext *thread_context);
fn ThreadContext *ThreadContextSelected();

fn Arena *ThreadContextGetScratch(Arena **conflicts, u64 count);

#define ThreadContextScratchBegin(conflicts, count)                            \
    ScratchBegin(ThreadContextGetScratch((conflicts), (count)))
#define ThreadContextScratchEnd(scratch) ScratchEnd((scratch))

#endif //  BASE_THREAD_CONTEXT_H
