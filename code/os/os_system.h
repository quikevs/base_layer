#if !defined(__OS_SYSTEM_H__)
#define __OS_SYSTEM_H__

typedef struct OSSystemInfo OSSystemInfo;
struct OSSystemInfo
{
    b32 initialized;
    u64 page_size;
    u64 processors_count;
};

global OSSystemInfo os_system_info = {0};

fn OSSystemInfo *OSGetSystemInfo();

#endif // __OS_SYSTEM_H__
