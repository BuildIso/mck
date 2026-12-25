#include "mm/freelist.h"

#define MCK_FL_ALIGN 8UL

static unsigned long mck_fl_align_up(unsigned long n) {
    unsigned long mask = MCK_FL_ALIGN - 1UL;
    if (n > (unsigned long)-1 - mask) return (unsigned long)-1;
    return (n + mask) & ~mask;
}

static void mck_fl_coalesce(mck_freelist *fl) {
    mck_fl_block *cur = fl->head;
    while (cur && cur->next) {
        if (cur->free && cur->next->free) {
            cur->size += sizeof(mck_fl_block) + cur->next->size;
            cur->next = cur->next->next;
            fl->free_size += sizeof(mck_fl_block);
        } else {
            cur = cur->next;
        }
    }
}

mck_result mck_freelist_init(mck_freelist *fl, void *buffer, unsigned long size) {
    mck_fl_block *block;
    if (!fl || !buffer || size <= sizeof(mck_fl_block) + MCK_FL_ALIGN) {
        return MCK_INVALID_ARGUMENT;
    }
    block = (mck_fl_block *)buffer;
    block->size = size - sizeof(mck_fl_block);
    block->free = 1;
    block->next = 0;

    fl->head = block;
    fl->total_size = size;
    fl->free_size = block->size;
    return MCK_OK;
}

void *mck_freelist_alloc(mck_freelist *fl, unsigned long size) {
    unsigned long aligned;
    mck_fl_block *cur;
    mck_fl_block *split;

    if (!fl || !fl->head || size == 0) return 0;
    aligned = mck_fl_align_up(size);
    if (aligned == (unsigned long)-1) return 0;

    cur = fl->head;
    while (cur) {
        if (cur->free && cur->size >= aligned) {
            if (cur->size >= aligned + sizeof(mck_fl_block) + MCK_FL_ALIGN) {
                split = (mck_fl_block *)((unsigned char *)cur + sizeof(mck_fl_block) + aligned);
                split->size = cur->size - aligned - sizeof(mck_fl_block);
                split->free = 1;
                split->next = cur->next;

                cur->size = aligned;
                cur->next = split;
                fl->free_size -= sizeof(mck_fl_block);
            }
            cur->free = 0;
            fl->free_size -= cur->size;
            return (void *)((unsigned char *)cur + sizeof(mck_fl_block));
        }
        cur = cur->next;
    }
    return 0;
}

void mck_freelist_free(mck_freelist *fl, void *ptr) {
    mck_fl_block *block;
    if (!fl || !ptr) return;
    block = (mck_fl_block *)((unsigned char *)ptr - sizeof(mck_fl_block));
    if (block->free) return;
    block->free = 1;
    fl->free_size += block->size;
    mck_fl_coalesce(fl);
}

unsigned long mck_freelist_free_bytes(const mck_freelist *fl) {
    return fl ? fl->free_size : 0;
}
