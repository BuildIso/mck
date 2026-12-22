#include "utils/string.h"

mck_u32 mck_str_len(const char *s) {
    mck_u32 len = 0;
    if (!s) return 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

int mck_str_cmp(const char *a, const char *b) {
    const unsigned char *ua;
    const unsigned char *ub;
    if (a == b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    ua = (const unsigned char *)a;
    ub = (const unsigned char *)b;
    while (*ua && *ub) {
        if (*ua != *ub) {
            return (*ua < *ub) ? -1 : 1;
        }
        ua++;
        ub++;
    }
    if (*ua == *ub) return 0;
    return (*ua < *ub) ? -1 : 1;
}
