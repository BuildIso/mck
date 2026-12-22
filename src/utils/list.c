#include "utils/list.h"

void mck_list_init(mck_list *list, void **buffer, mck_u32 capacity) {
    if (!list) return;
    list->items = buffer;
    list->capacity = buffer ? capacity : 0;
    list->count = 0;
}

mck_result mck_list_push(mck_list *list, void *item) {
    if (!list || !list->items) {
        return MCK_INVALID_ARGUMENT;
    }
    if (list->count >= list->capacity) {
        return MCK_OUT_OF_SPACE;
    }
    list->items[list->count++] = item;
    return MCK_OK;
}
