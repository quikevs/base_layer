
thread_static ThreadContext *thread_context_local;

fn ThreadContext *ThreadContextAlloc()
{
    Arena *arena0 = ArenaInit();
    Arena *arena1 = ArenaInit();

    ThreadContext *thread_context = ArenaPush_array(arena0, ThreadContext, 1);
    thread_context->arenas[0] = arena0;
    thread_context->arenas[1] = arena1;

    return thread_context;
};

fn void ThreadContextRelease(ThreadContext *thread_context)
{
    ArenaRelease(thread_context->arenas[1]);
    ArenaRelease(thread_context->arenas[0]);
}

fn inline void ThreadContextSelect(ThreadContext *thread_context)
{
    thread_context_local = thread_context;
}
fn inline ThreadContext *ThreadContextSelected()
{
    return thread_context_local;
}

//~ qvs: Scratch Arenas
fn Arena *ThreadContextGetScratch(Arena **conflicts, u64 count)
{
    ThreadContext *tc = ThreadContextSelected();

    Arena *result = 0;
    Arena **arena_ptr = tc->arenas;

    for (u64 i = 0; i < ArrayCount(tc->arenas); ++i, ++arena_ptr)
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

