#include "boot/multiboot2.h"

int mck_mb2_check_magic(mck_u32 magic) {
    return (magic == MCK_MB2_MAGIC) ? 1 : 0;
}

static unsigned long mck_mb2_align8(unsigned long v) {
    return (v + 7UL) & ~7UL;
}

mck_result mck_mb2_parse(const void *mbi_addr, mck_mb2_tag_fn callback, void *ctx) {
    const unsigned char *base;
    mck_u32 total_size;
    unsigned long offset;
    const mck_mb2_tag *tag;

    if (!mbi_addr || !callback) {
        return MCK_INVALID_ARGUMENT;
    }
    base = (const unsigned char *)mbi_addr;
    total_size = *(const mck_u32 *)base;
    if (total_size < 16UL) {
        return MCK_ERROR;
    }

    offset = 8UL;
    while (offset + sizeof(mck_mb2_tag) <= (unsigned long)total_size) {
        tag = (const mck_mb2_tag *)(base + offset);
        if (tag->type == MCK_MB2_TAG_END) {
            return MCK_OK;
        }
        callback(tag, ctx);
        if (tag->size < sizeof(mck_mb2_tag)) {
            return MCK_ERROR;
        }
        offset += mck_mb2_align8((unsigned long)tag->size);
    }
    return MCK_OK;
}

const mck_mb2_tag *mck_mb2_find_tag(const void *mbi_addr, mck_u32 tag_type) {
    const unsigned char *base;
    mck_u32 total_size;
    unsigned long offset;
    const mck_mb2_tag *tag;

    if (!mbi_addr) return 0;
    base = (const unsigned char *)mbi_addr;
    total_size = *(const mck_u32 *)base;
    if (total_size < 16UL) return 0;

    offset = 8UL;
    while (offset + sizeof(mck_mb2_tag) <= (unsigned long)total_size) {
        tag = (const mck_mb2_tag *)(base + offset);
        if (tag->type == MCK_MB2_TAG_END) {
            return 0;
        }
        if (tag->type == tag_type) {
            return tag;
        }
        if (tag->size < sizeof(mck_mb2_tag)) {
            return 0;
        }
        offset += mck_mb2_align8((unsigned long)tag->size);
    }
    return 0;
}
