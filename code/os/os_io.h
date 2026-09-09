
#if !defined(__OS_IO_H__)
#define __OS_IO_H__

typedef u32 OSFileAccessFlag;
enum
{
    FileAccessFlag_Read = (1 << 0),
    FileAccessFlag_Write = (1 << 1),
    FileAccessFlag_Execute = (1 << 2),
    FileAccessFlag_Append = (1 << 3),
    FileAccessFlag_ShareRead = (1 << 4),
    FileAccessFlag_ShareWrite = (1 << 5),
    FileAccessFlag_Inherited = (1 << 6),
};

typedef struct OSFileProperties OSFileProperties;
struct OSFileProperties
{
    u64 size;
    u64 modified;
    u64 created;
    u32 flags; // FilePropertiesFlag
};

typedef struct OSHandle OSHandle;
struct OSHandle
{
    u64 U64[1];
};

fn OSFileProperties
OSGetFileProperties(str file_name); /* Get File Properties */

fn OSHandle OSHandleZero();                   /* Get an Emopty Handle */
fn b32 OSHandleMatch(OSHandle a, OSHandle b); /* Compare two handles */

fn OSHandle OSFileOpen(
    str path,
    OSFileAccessFlag
        access_flags); /* Open a file using OS system calls, returns a handle */

fn u64 OSFileRead(
    OSHandle file, u8 *read_file,
    range read_range); /* Read a range of bytes from a file into a buffer */
fn b32 OSFileClose(OSHandle file); /* Close a file using its handle */

fn Buffer OSFileReadIntoArena(
    Arena *arena, str path); /* Read a file at once and drop it into an Arena */

#endif // __OS_IO_H__
