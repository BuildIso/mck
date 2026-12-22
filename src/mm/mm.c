#include "mm/mm.h"

void mck_bump_init(mck_bump *b, void *buffer, unsigned long size) {
    if (!b) return;
    b->base = (unsigned char *)buffer;
    b->size = buffer ? size : 0;
    b->offset = 0;
}

void *mck_bump_alloc(mck_bump *b, unsigned long size) {
    void *ptr;
    if (!b || !b->base || size == 0) {
        return 0;
    }
    if (size > b->size - b->offset) {
        return 0;
    }
    ptr = b->base + b->offset;
    b->offset += size;
    return ptr;
}
