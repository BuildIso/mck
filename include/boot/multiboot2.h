#ifndef MCK_BOOT_MULTIBOOT2_H
#define MCK_BOOT_MULTIBOOT2_H

#include "core.h"

#define MCK_MB2_MAGIC          0x36D76289UL
#define MCK_MB2_TAG_END        0UL
#define MCK_MB2_TAG_CMDLINE    1UL
#define MCK_MB2_TAG_MMAP       6UL
#define MCK_MB2_TAG_FRAMEBUF   8UL

typedef struct mck_mb2_tag {
    mck_u32 type;
    mck_u32 size;
} mck_mb2_tag;

typedef void (*mck_mb2_tag_fn)(const mck_mb2_tag *tag, void *ctx);

/* Validates the Multiboot2 bootloader magic value. */
int        mck_mb2_check_magic(mck_u32 magic);

/* Iterates over all tags in a Multiboot2 info structure and invokes callback for each. */
mck_result mck_mb2_parse(const void *mbi_addr, mck_mb2_tag_fn callback, void *ctx);

/* Finds the first Multiboot2 tag with the given type, or returns 0 if not found. */
const mck_mb2_tag *mck_mb2_find_tag(const void *mbi_addr, mck_u32 tag_type);

#endif
