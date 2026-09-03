#if !defined(__OS_MEMORY_H__)
#define __OS_MEMORY_H__

#include <base/base_defines.h>

//~ qvs: OS Memory Funtions

fn void *
os_memory_reserve(u64 size); /* Ask the OS to reserve some Virtual Memory */
fn b32 os_memory_commit(void *ptr, u64 size); /* Commit the memory reserved */
fn void os_memory_decommit(void *ptr, u64 size); /* Decommit the memory block*/
fn void os_memory_release(void *ptr, u64 size);  /* Release the memory */

fn void *
os_memory_alloc(u64 size); /* Reserve and commit some block of memory */

#endif //__OS_MEMORY_H__
