#ifndef MCK_SYS_SYSCALL_H
#define MCK_SYS_SYSCALL_H

#include "core.h"

#define MCK_MAX_SYSCALLS 64

typedef long (*mck_syscall_fn)(unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3);

/* Initializes the system call dispatch table. */
void       mck_syscall_init(void);

/* Registers a handler for the given system call number. */
mck_result mck_syscall_register(mck_u32 num, mck_syscall_fn fn);

/* Dispatches a system call by number, returning -1 if unregistered. */
long       mck_syscall_dispatch(mck_u32 num, unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3);

#endif
