#ifndef MOUSE_TYPES_H
#define MOUSE_TYPES_H

#include <stdint.h>

#pragma pack(push, 1)
typedef struct {
    uint8_t minor;      // BCD
    uint8_t major;
    uint8_t irq;
    uint8_t type;
} mouse_driver_info_t;
#pragma pack(pop)

#endif
