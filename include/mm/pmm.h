#ifndef MCK_MM_PMM_H
#define MCK_MM_PMM_H

#include "core.h"

#define MCK_PAGE_SIZE 4096UL

typedef struct mck_pmm {
    mck_u32 *bitmap;
    mck_u32  page_count;
    mck_u32  free_pages;
} mck_pmm;

/* Initializes the physical page frame allocator with all pages marked used. */
void    mck_pmm_init(mck_pmm *pmm, mck_u32 *bitmap, mck_u32 page_count);

/* Marks a single page frame as free. */
void    mck_pmm_mark_free(mck_pmm *pmm, mck_u32 page_index);

/* Marks a single page frame as used. */
void    mck_pmm_mark_used(mck_pmm *pmm, mck_u32 page_index);

/* Allocates one free page frame and returns its index, or (mck_u32)-1 on failure. */
mck_u32 mck_pmm_alloc_page(mck_pmm *pmm);

/* Frees a previously allocated page frame. */
void    mck_pmm_free_page(mck_pmm *pmm, mck_u32 page_index);

/* Returns the number of currently free page frames. */
mck_u32 mck_pmm_free_count(const mck_pmm *pmm);

#endif
