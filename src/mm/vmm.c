#include "mm/vmm.h"

#define MCK_VMM_ENTRIES 1024UL
#define MCK_VMM_ADDR_MASK (~0xFFFUL)

static void mck_vmm_zero_table(unsigned long *table) {
    unsigned long i;
    for (i = 0; i < MCK_VMM_ENTRIES; ++i) {
        table[i] = 0;
    }
}

mck_result mck_vmm_init(mck_vmm *vmm, unsigned long *root_table,
                        mck_vmm_alloc_frame_fn alloc_frame,
                        mck_vmm_free_frame_fn free_frame,
                        void *ctx) {
    if (!vmm || !root_table || !alloc_frame) {
        return MCK_INVALID_ARGUMENT;
    }
    vmm->root_table = root_table;
    vmm->alloc_frame = alloc_frame;
    vmm->free_frame = free_frame;
    vmm->ctx = ctx;
    mck_vmm_zero_table(root_table);
    return MCK_OK;
}

mck_result mck_vmm_map(mck_vmm *vmm, unsigned long virt, unsigned long phys, unsigned long flags) {
    unsigned long pd_idx;
    unsigned long pt_idx;
    unsigned long *pt;

    if (!vmm || !vmm->root_table || !vmm->alloc_frame) {
        return MCK_INVALID_ARGUMENT;
    }
    pd_idx = (virt >> 22) & 0x3FFUL;
    pt_idx = (virt >> 12) & 0x3FFUL;

    if ((vmm->root_table[pd_idx] & MCK_VMM_PRESENT) == 0) {
        pt = (unsigned long *)vmm->alloc_frame(vmm->ctx);
        if (!pt) {
            return MCK_OUT_OF_SPACE;
        }
        mck_vmm_zero_table(pt);
        vmm->root_table[pd_idx] = ((unsigned long)pt & MCK_VMM_ADDR_MASK) | MCK_VMM_PRESENT | MCK_VMM_WRITABLE | (flags & MCK_VMM_USER);
    } else {
        pt = (unsigned long *)(vmm->root_table[pd_idx] & MCK_VMM_ADDR_MASK);
    }

    pt[pt_idx] = (phys & MCK_VMM_ADDR_MASK) | (flags & 0xFFFUL) | MCK_VMM_PRESENT;
    return MCK_OK;
}

mck_result mck_vmm_unmap(mck_vmm *vmm, unsigned long virt) {
    unsigned long pd_idx;
    unsigned long pt_idx;
    unsigned long *pt;

    if (!vmm || !vmm->root_table) {
        return MCK_INVALID_ARGUMENT;
    }
    pd_idx = (virt >> 22) & 0x3FFUL;
    pt_idx = (virt >> 12) & 0x3FFUL;

    if ((vmm->root_table[pd_idx] & MCK_VMM_PRESENT) == 0) {
        return MCK_ERROR;
    }
    pt = (unsigned long *)(vmm->root_table[pd_idx] & MCK_VMM_ADDR_MASK);
    if ((pt[pt_idx] & MCK_VMM_PRESENT) == 0) {
        return MCK_ERROR;
    }
    pt[pt_idx] = 0;
    return MCK_OK;
}

int mck_vmm_translate(const mck_vmm *vmm, unsigned long virt, unsigned long *out_phys) {
    unsigned long pd_idx;
    unsigned long pt_idx;
    unsigned long *pt;

    if (!vmm || !vmm->root_table || !out_phys) {
        return 0;
    }
    pd_idx = (virt >> 22) & 0x3FFUL;
    pt_idx = (virt >> 12) & 0x3FFUL;

    if ((vmm->root_table[pd_idx] & MCK_VMM_PRESENT) == 0) {
        return 0;
    }
    pt = (unsigned long *)(vmm->root_table[pd_idx] & MCK_VMM_ADDR_MASK);
    if ((pt[pt_idx] & MCK_VMM_PRESENT) == 0) {
        return 0;
    }
    *out_phys = (pt[pt_idx] & MCK_VMM_ADDR_MASK) | (virt & 0xFFFUL);
    return 1;
}
