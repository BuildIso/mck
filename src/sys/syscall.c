#include "sys/syscall.h"

static mck_syscall_fn g_syscalls[MCK_MAX_SYSCALLS];

void mck_syscall_init(void) {
    mck_u32 i;
    for (i = 0; i < MCK_MAX_SYSCALLS; ++i) {
        g_syscalls[i] = 0;
    }
}

mck_result mck_syscall_register(mck_u32 num, mck_syscall_fn fn) {
    if (num >= MCK_MAX_SYSCALLS || !fn) {
        return MCK_INVALID_ARGUMENT;
    }
    g_syscalls[num] = fn;
    return MCK_OK;
}

long mck_syscall_dispatch(mck_u32 num, unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3) {
    if (num >= MCK_MAX_SYSCALLS || !g_syscalls[num]) {
        return -1;
    }
    return g_syscalls[num](a0, a1, a2, a3);
}
