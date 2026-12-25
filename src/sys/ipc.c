#include "sys/ipc.h"

void mck_ipc_init(mck_ipc_queue *q, mck_ipc_msg *buffer, mck_u32 capacity) {
    if (!q) return;
    q->items = buffer;
    q->capacity = buffer ? capacity : 0;
    q->head = 0;
    q->tail = 0;
    q->count = 0;
}

mck_result mck_ipc_send(mck_ipc_queue *q, const mck_ipc_msg *msg) {
    if (!q || !q->items || !msg || q->capacity == 0) {
        return MCK_INVALID_ARGUMENT;
    }
    if (q->count >= q->capacity) {
        return MCK_OUT_OF_SPACE;
    }
    q->items[q->head] = *msg;
    q->head = (q->head + 1) % q->capacity;
    q->count++;
    return MCK_OK;
}

int mck_ipc_recv(mck_ipc_queue *q, mck_ipc_msg *out) {
    if (!q || !q->items || !out || q->capacity == 0 || q->count == 0) {
        return 0;
    }
    *out = q->items[q->tail];
    q->tail = (q->tail + 1) % q->capacity;
    q->count--;
    return 1;
}
