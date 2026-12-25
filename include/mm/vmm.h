#ifndef MCK_MM_VMM_H
#define MCK_MM_VMM_H

#include "core.h"

#define MCK_VMM_PRESENT  (1UL << 0)
#define MCK_VMM_WRITABLE (1UL << 1)
#define MCK_VMM_USER     (1UL << 2)
#define MCK_VMM_WT       (1UL << 3)
#define MCK_VMM_NOCACHE  (1UL << 4)
#define MCK_VMM_PAGE_SIZE 4096UL

typedef void *(*mck_vmm_alloc_frame_fn)(void *ctx);
typedef void  (*mck_vmm_free_frame_fn)(void *ctx, void *phys_addr);

typedef struct mck_vmm {
    unsigned long         *root_table;
    mck_vmm_alloc_frame_fn alloc_frame;
    mck_vmm_free_frame_fn  free_frame;
    void                  *ctx;
} mck_vmm;

/* Initializes a portable 2-level page table manager (1024 entries per level). */
mck_result mck_vmm_init(mck_vmm *vmm, unsigned long *root_table,
                        mck_vmm_alloc_frame_fn alloc_frame,
                        mck_vmm_free_frame_fn free_frame,
                        void *ctx);

/* Maps a virtual page address to a physical page address with the given flags. */
mck_result mck_vmm_map(mck_vmm *vmm, unsigned long virt, unsigned long phys, unsigned long flags);

/* Unmaps a virtual page address and returns MCK_OK on success. */
mck_result mck_vmm_unmap(mck_vmm *vmm, unsigned long virt);

/* Translates a virtual address to its mapped physical address, returning 0 if unmapped. */
int        mck_vmm_translate(const mck_vmm *vmm, unsigned long virt, unsigned long *out_phys);

#endif
