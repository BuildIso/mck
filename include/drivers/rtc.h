#ifndef MCK_DRIVERS_RTC_H
#define MCK_DRIVERS_RTC_H

#include "core.h"

typedef struct mck_rtc_time {
    mck_u8 second;
    mck_u8 minute;
    mck_u8 hour;
    mck_u8 day;
    mck_u8 month;
    mck_u16 year;
} mck_rtc_time;

/* Reads the current date and time from the x86 CMOS Real-Time Clock. */
void mck_rtc_read(mck_rtc_time *out);

#endif
