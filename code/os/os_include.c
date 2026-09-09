#include "os_io.c"

#if OS_WINDOWS
#include "win32/win32_platform.c"
#else
#error Platform not supported
#endif // OS_WINDOWS
