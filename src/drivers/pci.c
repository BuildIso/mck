#include "drivers/pci.h"

extern void outl(unsigned short port, unsigned int value);
extern unsigned int inl(unsigned short port);

#define PCI_CONFIG_ADDR 0xCF8
#define PCI_CONFIG_DATA 0xCFC

mck_u32 mck_pci_read32(mck_u8 bus, mck_u8 slot, mck_u8 func, mck_u8 offset) {
    unsigned int address;
    address = (unsigned int)((((unsigned int)bus) << 16) |
                             (((unsigned int)slot & 0x1FU) << 11) |
                             (((unsigned int)func & 0x07U) << 8) |
                             ((unsigned int)offset & 0xFCU) |
                             0x80000000U);
    outl(PCI_CONFIG_ADDR, address);
    return (mck_u32)inl(PCI_CONFIG_DATA);
}

mck_u16 mck_pci_vendor_id(mck_u8 bus, mck_u8 slot, mck_u8 func) {
    return (mck_u16)(mck_pci_read32(bus, slot, func, 0x00) & 0xFFFFUL);
}

mck_u16 mck_pci_device_id(mck_u8 bus, mck_u8 slot, mck_u8 func) {
    return (mck_u16)((mck_pci_read32(bus, slot, func, 0x00) >> 16) & 0xFFFFUL);
}
