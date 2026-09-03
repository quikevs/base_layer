// #include "os_system.h"
#include "os_io.c"
// #include "os_memory.h"

#include <base/base_defines.h>

#if OS_WINDOWS
#include "win32/win32_platform.c"
#else
#error Platform not supported
#endif // OS_WINDOWS
