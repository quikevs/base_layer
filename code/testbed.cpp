#include <stdio.h>

#include <base/base_include.h>
#include <os/os_include.h>

#include <base/base_include.c>
#include <os/os_include.c>

#define STB_SPRINTF_IMPLEMENTATION
#include <libs/stb/stb_sprintf.h>

int main()
{
    ThreadContext * context = thread_context_alloc();
    thread_context_select(context);

    Arena *arena = arena_init();

    
    
    printf("hello\n");
    return 1;
}
