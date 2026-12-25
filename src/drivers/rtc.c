#include "drivers/rtc.h"

extern void outb(unsigned short port, unsigned char value);
extern unsigned char inb(unsigned short port);

#define CMOS_ADDR 0x70
#define CMOS_DATA 0x71

static mck_u8 mck_rtc_reg(mck_u8 reg) {
    outb(CMOS_ADDR, reg);
    return inb(CMOS_DATA);
}

static int mck_rtc_updating(void) {
    outb(CMOS_ADDR, 0x0A);
    return (inb(CMOS_DATA) & 0x80) ? 1 : 0;
}

static mck_u8 mck_bcd_to_bin(mck_u8 bcd) {
    return (mck_u8)((bcd & 0x0FU) + ((bcd / 16U) * 10U));
}

void mck_rtc_read(mck_rtc_time *out) {
    mck_u8 status_b;
    mck_u8 year;
    if (!out) return;

    while (mck_rtc_updating()) {
    }

    out->second = mck_rtc_reg(0x00);
    out->minute = mck_rtc_reg(0x02);
    out->hour = mck_rtc_reg(0x04);
    out->day = mck_rtc_reg(0x07);
    out->month = mck_rtc_reg(0x08);
    year = mck_rtc_reg(0x09);

    status_b = mck_rtc_reg(0x0B);
    if ((status_b & 0x04) == 0) {
        out->second = mck_bcd_to_bin(out->second);
        out->minute = mck_bcd_to_bin(out->minute);
        out->hour = mck_bcd_to_bin((mck_u8)(out->hour & 0x7F));
        out->day = mck_bcd_to_bin(out->day);
        out->month = mck_bcd_to_bin(out->month);
        year = mck_bcd_to_bin(year);
    }

    out->year = (mck_u16)(2000U + year);
}
