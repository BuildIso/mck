#ifndef MCK_MM_FREELIST_H
#define MCK_MM_FREELIST_H

#include "core.h"

typedef struct mck_fl_block {
    unsigned long        size;
    int                  free;
    struct mck_fl_block *next;
} mck_fl_block;

typedef struct mck_freelist {
    mck_fl_block  *head;
    unsigned long  total_size;
    unsigned long  free_size;
} mck_freelist;

/* Initializes a free-list allocator over a caller-provided memory buffer. */
mck_result    mck_freelist_init(mck_freelist *fl, void *buffer, unsigned long size);

/* Allocates an aligned memory block of the requested size, or returns 0 on failure. */
void         *mck_freelist_alloc(mck_freelist *fl, unsigned long size);

/* Frees a previously allocated block and coalesces adjacent free blocks. */
void          mck_freelist_free(mck_freelist *fl, void *ptr);

/* Returns the number of currently free bytes (excluding block headers). */
unsigned long mck_freelist_free_bytes(const mck_freelist *fl);

#endif
