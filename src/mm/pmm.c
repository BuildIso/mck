#include "mm/pmm.h"

void mck_pmm_init(mck_pmm *pmm, mck_u32 *bitmap, mck_u32 page_count) {
    mck_u32 words;
    mck_u32 i;
    if (!pmm) return;
    pmm->bitmap = bitmap;
    pmm->page_count = bitmap ? page_count : 0;
    pmm->free_pages = 0;
    if (!bitmap || page_count == 0) return;
    words = (page_count + 31U) / 32U;
    for (i = 0; i < words; ++i) {
        pmm->bitmap[i] = 0xFFFFFFFFUL;
    }
}

void mck_pmm_mark_free(mck_pmm *pmm, mck_u32 page_index) {
    mck_u32 word;
    mck_u32 bit;
    mck_u32 mask;
    if (!pmm || !pmm->bitmap || page_index >= pmm->page_count) return;
    word = page_index / 32U;
    bit = page_index % 32U;
    mask = 1UL << bit;
    if (pmm->bitmap[word] & mask) {
        pmm->bitmap[word] &= ~mask;
        pmm->free_pages++;
    }
}

void mck_pmm_mark_used(mck_pmm *pmm, mck_u32 page_index) {
    mck_u32 word;
    mck_u32 bit;
    mck_u32 mask;
    if (!pmm || !pmm->bitmap || page_index >= pmm->page_count) return;
    word = page_index / 32U;
    bit = page_index % 32U;
    mask = 1UL << bit;
    if ((pmm->bitmap[word] & mask) == 0) {
        pmm->bitmap[word] |= mask;
        if (pmm->free_pages > 0) {
            pmm->free_pages--;
        }
    }
}

mck_u32 mck_pmm_alloc_page(mck_pmm *pmm) {
    mck_u32 words;
    mck_u32 w;
    mck_u32 b;
    mck_u32 idx;
    if (!pmm || !pmm->bitmap || pmm->free_pages == 0) {
        return (mck_u32)-1;
    }
    words = (pmm->page_count + 31U) / 32U;
    for (w = 0; w < words; ++w) {
        if (pmm->bitmap[w] != 0xFFFFFFFFUL) {
            for (b = 0; b < 32U; ++b) {
                idx = w * 32U + b;
                if (idx >= pmm->page_count) {
                    return (mck_u32)-1;
                }
                if ((pmm->bitmap[w] & (1UL << b)) == 0) {
                    pmm->bitmap[w] |= (1UL << b);
                    pmm->free_pages--;
                    return idx;
                }
            }
        }
    }
    return (mck_u32)-1;
}

void mck_pmm_free_page(mck_pmm *pmm, mck_u32 page_index) {
    mck_pmm_mark_free(pmm, page_index);
}

mck_u32 mck_pmm_free_count(const mck_pmm *pmm) {
    return pmm ? pmm->free_pages : 0;
}
