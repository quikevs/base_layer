#include "win32_platform.h"
#include <os/os_system.h>
#include <os/os_io.h>

#include <base/base_thread_context.h>
#include <base/base_allocators.h>
#include <base/base_string.h>

//~ qvs: System Info
fn OSSystemInfo *os_get_system_info()
{
    //~ TODO(qvs): I'm not sure if i want to check this flag every time I need
    // system info.Maybe enforcing initialization at the start of the programm
    // and assume (and assert) we have the system infor in that global variable
    if (!os_system_info.initialized)
    {
        SYSTEM_INFO sysinfo;
        GetSystemInfo(&sysinfo);

        os_system_info.page_size = sysinfo.dwPageSize;
        os_system_info.processors_count = sysinfo.dwNumberOfProcessors;

        //~ NOTE(qvs): Fill as Needed
        // DWORD     dwPageSize;
        // LPVOID    lpMinimumApplicationAddress;
        // LPVOID    lpMaximumApplicationAddress;
        // DWORD_PTR dwActiveProcessorMask;
        // DWORD     dwNumberOfProcessors;
        // DWORD     dwProcessorType;
        // DWORD     dwAllocationGranularity;
        // WORD      wProcessorLevel;
        // WORD      wProcessorRevision;

        os_system_info.initialized = true;
    }
    return &os_system_info;
}

//~ qvs: Memory Functions

fn inline void *os_memory_reserve(u64 size)
{
    void *result = VirtualAlloc(0, size, MEM_RESERVE, PAGE_READWRITE);
    return result;
}

fn inline b32 os_memory_commit(void *ptr, u64 size)
{
    b32 result = (VirtualAlloc(ptr, size, MEM_COMMIT, PAGE_READWRITE) != 0);
    return result;
}

fn inline void os_memory_decommit(void *ptr, u64 size)
{
    VirtualFree(ptr, size, MEM_DECOMMIT);
}

fn inline void os_memory_release(void *ptr, u64 size)
{
    VirtualFree(ptr, 0, MEM_RELEASE);
}

//~ qvs: File Handlign

fn OSHandle os_file_open(str path, OSFileAccessFlag flags)
{
    OSHandle result = {0};
    Scratch scratch = thread_context_scratch_begin(0, 0);

    wstr path_w = wstr_from_str(scratch.arena, path);

    DWORD access_flags = 0;
    DWORD share_mode = 0;
    DWORD creation_disposition = OPEN_EXISTING;

    SECURITY_ATTRIBUTES sec_attr = {sizeof(sec_attr), 0, 0};
    if (flags & FileAccessFlag_Read)
    {
        access_flags |= GENERIC_READ;
    }
    if (flags & FileAccessFlag_Write)
    {
        access_flags |= GENERIC_WRITE;
        creation_disposition = CREATE_ALWAYS;
    }

    if (flags & FileAccessFlag_Execute)
    {
        access_flags |= GENERIC_EXECUTE;
    }

    if (flags & FileAccessFlag_Append)
    {
        access_flags |= FILE_APPEND_DATA;
        creation_disposition = OPEN_ALWAYS;
    }

    if (flags & FileAccessFlag_ShareRead)
    {
        share_mode |= FILE_SHARE_READ;
    }
    if (flags & FileAccessFlag_ShareWrite)
    {
        share_mode |= FILE_SHARE_WRITE | FILE_SHARE_DELETE;
    }

    if (flags & FileAccessFlag_Inherited)
    {
        sec_attr.bInheritHandle = true;
    }

    HANDLE file =
        CreateFileW((WCHAR *)path_w.data, access_flags, share_mode, &sec_attr,
                    creation_disposition, FILE_ATTRIBUTE_NORMAL, 0);

    if (file != INVALID_HANDLE_VALUE)
    {
        result.U64[0] = (u64)file;
    }
    else
    {
        DWORD err = GetLastError();
        (void)err;
    }
    thread_context_scratch_end(scratch);
    return result;
}

fn inline b32 os_file_close(OSHandle file)
{
    if (os_handle_match(file, os_handle_zero()))
    {
        return true;
    }
    HANDLE handle = (HANDLE)file.U64[0];
    BOOL result = CloseHandle(handle);
    return (b32)result;
}

fn u64 os_file_read(OSHandle file, u8 *buffer, range read_range)
{
    if (os_handle_match(file, os_handle_zero()))
    {
        return 0;
    }
    HANDLE handle = (HANDLE)file.U64[0];
    u8 *ptr = buffer;
    u64 offset = read_range.start;

    while (offset != read_range.end)
    {
        u64 total_to_read = read_range.end - offset;
        u32 to_read = (u32)min(U32_MAX, total_to_read);
        DWORD bytes_read = 0;
        OVERLAPPED overlapped = {0};
        overlapped.Offset = (u32)offset;
        overlapped.OffsetHigh = (u32)(offset >> 32);

        if (!ReadFile(handle, ptr, to_read, &bytes_read, &overlapped))
        {
            break;
        }
        ptr += bytes_read;
        offset += bytes_read;
    }

    u64 total_read_size = offset - read_range.start;
    return total_read_size;
}

fn Buffer os_file_read_into_arena(Arena *arena, str path8)
{
    Buffer result = {0};
    OSHandle handle = os_file_open(path8, FileAccessFlag_Read);

    if ((HANDLE)handle.U64[0] != INVALID_HANDLE_VALUE)
    {
        // Get Size of the File and allocate buffer

        LARGE_INTEGER size;
        if (GetFileSizeEx((HANDLE)handle.U64[0], &size) != 0)
        {
            Scratch restore_point = scratch_begin(
                arena); // Creates a roollback point in case read fails
            u8 *memory_buffer = arena_push_array(arena, u8, size.QuadPart);

            u64 bytes_read = os_file_read(handle, memory_buffer,
                                          RANGE64(0, (u64)size.QuadPart));

            if (bytes_read != 0)
            {
                result.data = memory_buffer;
                result.size = size.QuadPart;
            }
            else
            {
                // Free allocated resouces
                scratch_end(restore_point);
            }
        }
        CloseHandle((HANDLE)handle.U64[0]);
    }

    return result;
}
