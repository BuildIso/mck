#ifndef MCK_SYS_SCHED_H
#define MCK_SYS_SCHED_H

#include "core.h"

#define MCK_MAX_TASKS 32

typedef enum mck_task_state {
    MCK_TASK_UNUSED = 0,
    MCK_TASK_READY = 1,
    MCK_TASK_RUNNING = 2,
    MCK_TASK_BLOCKED = 3
} mck_task_state;

typedef void (*mck_task_fn)(void *arg);

typedef struct mck_task {
    mck_u32        id;
    mck_task_state state;
    mck_task_fn    entry;
    void          *arg;
} mck_task;

/* Initializes the cooperative round-robin task scheduler. */
void       mck_sched_init(void);

/* Registers a new task and returns its task ID, or (mck_u32)-1 if full. */
mck_u32    mck_sched_add(mck_task_fn entry, void *arg);

/* Blocks the task with the given ID. */
mck_result mck_sched_block(mck_u32 task_id);

/* Unblocks a previously blocked task. */
mck_result mck_sched_unblock(mck_u32 task_id);

/* Runs the next ready task in round-robin order. */
void       mck_sched_tick(void);

/* Returns the currently running task ID, or (mck_u32)-1 if none. */
mck_u32    mck_sched_current(void);

#endif
