#include "sys/pic.h"

extern void outb(unsigned short port, unsigned char value);
extern unsigned char inb(unsigned short port);

#define PIC1_CMD  0x20
#define PIC1_DATA 0x21
#define PIC2_CMD  0xA0
#define PIC2_DATA 0xA1

void mck_pic_remap(mck_u8 offset1, mck_u8 offset2) {
    mck_u8 a1 = inb(PIC1_DATA);
    mck_u8 a2 = inb(PIC2_DATA);

    outb(PIC1_CMD, 0x11);
    outb(PIC2_CMD, 0x11);
    outb(PIC1_DATA, offset1);
    outb(PIC2_DATA, offset2);
    outb(PIC1_DATA, 0x04);
    outb(PIC2_DATA, 0x02);
    outb(PIC1_DATA, 0x01);
    outb(PIC2_DATA, 0x01);

    outb(PIC1_DATA, a1);
    outb(PIC2_DATA, a2);
}

void mck_pic_eoi(mck_u8 irq) {
    if (irq >= 8) {
        outb(PIC2_CMD, 0x20);
    }
    outb(PIC1_CMD, 0x20);
}

void mck_pic_mask(mck_u8 irq) {
    unsigned short port;
    mck_u8 value;
    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }
    value = (mck_u8)(inb(port) | (1U << irq));
    outb(port, value);
}

void mck_pic_unmask(mck_u8 irq) {
    unsigned short port;
    mck_u8 value;
    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }
    value = (mck_u8)(inb(port) & ~(1U << irq));
    outb(port, value);
}
