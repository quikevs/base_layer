#include "os_io.h"

OSHandle os_handle_zero()
{
    OSHandle handle = {};
    return handle;
}

b32 os_handle_match(OSHandle a, OSHandle b)
{
    return a.U64[0] == b.U64[0];
}
