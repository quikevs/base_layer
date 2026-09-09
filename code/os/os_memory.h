#if !defined(__OS_MEMORY_H__)
#define __OS_MEMORY_H__

//~ qvs: OS Memory Funtions

fn void *
OSMemoryReserve(u64 size); /* Ask the OS to reserve some Virtual Memory */
fn b32 OSMemoryCommit(void *ptr, u64 size);    /* Commit the memory reserved */
fn void OSMemoryDecommit(void *ptr, u64 size); /* Decommit the memory block*/
fn void OSMemoryRelease(void *ptr, u64 size);  /* Release the memory */

fn void *OSMemoryAlloc(u64 size); /* Reserve and commit some block of memory */

#endif //__OS_MEMORY_H__
