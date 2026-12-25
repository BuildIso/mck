#ifndef MCK_SYS_IPC_H
#define MCK_SYS_IPC_H

#include "core.h"

typedef struct mck_ipc_msg {
    mck_u32       sender;
    mck_u32       receiver;
    mck_u32       type;
    unsigned long payload;
} mck_ipc_msg;

typedef struct mck_ipc_queue {
    mck_ipc_msg *items;
    mck_u32      capacity;
    mck_u32      head;
    mck_u32      tail;
    mck_u32      count;
} mck_ipc_queue;

/* Initializes an IPC message queue backed by a caller-provided array. */
void       mck_ipc_init(mck_ipc_queue *q, mck_ipc_msg *buffer, mck_u32 capacity);

/* Enqueues a message; returns MCK_OUT_OF_SPACE if the queue is full. */
mck_result mck_ipc_send(mck_ipc_queue *q, const mck_ipc_msg *msg);

/* Dequeues the oldest message into out; returns 1 if a message was received, 0 if empty. */
int        mck_ipc_recv(mck_ipc_queue *q, mck_ipc_msg *out);

#endif
