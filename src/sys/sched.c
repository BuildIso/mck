#include "sys/sched.h"

static mck_task g_tasks[MCK_MAX_TASKS];
static mck_u32  g_current = (mck_u32)-1;

void mck_sched_init(void) {
    mck_u32 i;
    for (i = 0; i < MCK_MAX_TASKS; ++i) {
        g_tasks[i].id = i;
        g_tasks[i].state = MCK_TASK_UNUSED;
        g_tasks[i].entry = 0;
        g_tasks[i].arg = 0;
    }
    g_current = (mck_u32)-1;
}

mck_u32 mck_sched_add(mck_task_fn entry, void *arg) {
    mck_u32 i;
    if (!entry) return (mck_u32)-1;
    for (i = 0; i < MCK_MAX_TASKS; ++i) {
        if (g_tasks[i].state == MCK_TASK_UNUSED) {
            g_tasks[i].state = MCK_TASK_READY;
            g_tasks[i].entry = entry;
            g_tasks[i].arg = arg;
            return i;
        }
    }
    return (mck_u32)-1;
}

mck_result mck_sched_block(mck_u32 task_id) {
    if (task_id >= MCK_MAX_TASKS || g_tasks[task_id].state == MCK_TASK_UNUSED) {
        return MCK_INVALID_ARGUMENT;
    }
    g_tasks[task_id].state = MCK_TASK_BLOCKED;
    return MCK_OK;
}

mck_result mck_sched_unblock(mck_u32 task_id) {
    if (task_id >= MCK_MAX_TASKS || g_tasks[task_id].state == MCK_TASK_UNUSED) {
        return MCK_INVALID_ARGUMENT;
    }
    if (g_tasks[task_id].state == MCK_TASK_BLOCKED) {
        g_tasks[task_id].state = MCK_TASK_READY;
    }
    return MCK_OK;
}

void mck_sched_tick(void) {
    mck_u32 start;
    mck_u32 i;
    mck_u32 idx;

    start = (g_current == (mck_u32)-1) ? 0 : (g_current + 1) % MCK_MAX_TASKS;
    for (i = 0; i < MCK_MAX_TASKS; ++i) {
        idx = (start + i) % MCK_MAX_TASKS;
        if (g_tasks[idx].state == MCK_TASK_READY && g_tasks[idx].entry) {
            g_tasks[idx].state = MCK_TASK_RUNNING;
            g_current = idx;
            g_tasks[idx].entry(g_tasks[idx].arg);
            if (g_tasks[idx].state == MCK_TASK_RUNNING) {
                g_tasks[idx].state = MCK_TASK_READY;
            }
            return;
        }
    }
    g_current = (mck_u32)-1;
}

mck_u32 mck_sched_current(void) {
    return g_current;
}
