#ifndef MOUSE_TYPES_H
#define MOUSE_TYPES_H

#include <stdint.h>

#pragma pack(1)
typedef struct {
    uint8_t minor;      // BCD
    uint8_t major;
    uint8_t irq;
    uint8_t type;
} mouse_driver_info_t;
#pragma pack()

#pragma pack(1)
typedef struct {
    uint16_t x;         // horizontal (X) position  (0..639)
    uint16_t y;         // vertical (Y) position  (0..199)
    uint16_t button;    // button status
} mouse_position_and_button_status_t;
#pragma pack()

#endif
