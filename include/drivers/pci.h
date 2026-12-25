#ifndef MCK_DRIVERS_PCI_H
#define MCK_DRIVERS_PCI_H

#include "core.h"

/* Reads a 32-bit value from PCI configuration space. */
mck_u32 mck_pci_read32(mck_u8 bus, mck_u8 slot, mck_u8 func, mck_u8 offset);

/* Reads the 16-bit vendor ID for the specified PCI device (0xFFFF if absent). */
mck_u16 mck_pci_vendor_id(mck_u8 bus, mck_u8 slot, mck_u8 func);

/* Reads the 16-bit device ID for the specified PCI device. */
mck_u16 mck_pci_device_id(mck_u8 bus, mck_u8 slot, mck_u8 func);

#endif
