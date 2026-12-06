#ifndef MOUSE_TYPES_H
#define MOUSE_TYPES_H

#include <stdint.h>

/**
 * @note unsupported detection:
 * + BX = BEEFh and CX = DEADh are preloaded before the call
 * + BEEFh is not valid BCD, DEh is not a mouse type, ADh is not an IRQ,
 *   so no driver can return them
 * + if unsupported the struct reads EF BE AD DE in memory,
 *   i.e. 0xDEADBEEF as a little-endian uint32_t
 */
#pragma pack(push, 1)
typedef struct {
    uint8_t minor;      // BCD
    uint8_t major;
    uint8_t irq;
    uint8_t type;
} mouse_driver_info_t;
#pragma pack(pop)

#endif
