
#if !defined(__OS_H__)
#define __OS_H__

#include "os_system.h"
#include "os_io.h"
#include "os_memory.h"

#if OS_WINDOWS
#include "win32/win32_platform.h"
#else
#error Platform not supported
#endif // OS_WINDOWS

#endif //__OS_H__
