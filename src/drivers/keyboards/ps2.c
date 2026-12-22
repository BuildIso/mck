#include "drivers/keyboards/ps2.h"

static const char g_ps2_lower[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' ', 0
};

static const char g_ps2_upper[128] = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0, '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*', 0, ' ', 0
};

void mck_ps2_init(mck_ps2_state *state) {
    if (!state) return;
    state->shift = 0;
    state->caps_lock = 0;
}

char mck_ps2_decode(mck_ps2_state *state, mck_u8 scancode) {
    char c;
    int upper;
    if (!state) return 0;

    if (scancode == 0x2A || scancode == 0x36) {
        state->shift = 1;
        return 0;
    }
    if (scancode == 0xAA || scancode == 0xB6) {
        state->shift = 0;
        return 0;
    }
    if (scancode == 0x3A) {
        state->caps_lock = !state->caps_lock;
        return 0;
    }
    if (scancode & 0x80) {
        return 0;
    }

    c = g_ps2_lower[scancode];
    if (c >= 'a' && c <= 'z') {
        upper = state->shift ^ state->caps_lock;
        return upper ? g_ps2_upper[scancode] : c;
    }
    return state->shift ? g_ps2_upper[scancode] : c;
}
