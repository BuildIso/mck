#include "sys/pit.h"

extern void outb(unsigned short port, unsigned char value);

#define PIT_BASE_FREQ 1193182UL
#define PIT_CH0_DATA  0x40
#define PIT_CMD       0x43

void mck_pit_init(mck_u32 frequency_hz) {
    mck_u32 divisor;
    if (frequency_hz == 0) return;
    divisor = PIT_BASE_FREQ / frequency_hz;
    if (divisor == 0) divisor = 1;
    if (divisor > 65535UL) divisor = 65535UL;

    outb(PIT_CMD, 0x36);
    outb(PIT_CH0_DATA, (mck_u8)(divisor & 0xFFU));
    outb(PIT_CH0_DATA, (mck_u8)((divisor >> 8) & 0xFFU));
}
