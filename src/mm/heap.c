#include "mm/heap.h"

static unsigned long mck_heap_align_up(unsigned long v, unsigned long align) {
    unsigned long m = align - 1;
    if (v > (unsigned long)-1 - m) {
        return (unsigned long)-1;
    }
    return (v + m) & ~m;
}

void mck_heap_init(mck_heap *h, void *buffer, unsigned long size) {
    if (!h) return;
    h->base = (unsigned char *)buffer;
    h->size = buffer ? size : 0;
    h->used = 0;
}

void *mck_heap_alloc(mck_heap *h, unsigned long size, unsigned long align) {
    unsigned long a;
    unsigned long offset;
    if (!h || !h->base || size == 0) {
        return 0;
    }
    a = align ? align : 1;
    if ((a & (a - 1)) != 0) {
        return 0;
    }
    offset = mck_heap_align_up(h->used, a);
    if (offset > h->size || size > h->size - offset) {
        return 0;
    }
    h->used = offset + size;
    return h->base + offset;
}

void mck_heap_reset(mck_heap *h) {
    if (!h) return;
    h->used = 0;
}
