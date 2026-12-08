/**
* @author      Jeremy Simon Thornton
* @copyright   2026 Jeremy Simon Thornton
*
* @url https://stanislavs.org/helppc/int_33.html
*
* INT 33h - Mouse Function Calls
* + provided by a resident mouse driver (MOUSE.COM / MOUSE.SYS), i.e. not by DOS or the BIOS
* + API defined by the Microsoft Mouse driver (1983), copied by Logitech, Mouse Systems, CuteMouse et al. as the de facto standard
* + function number occupies all of AX rather than AH
* + a mickey is nominally 1/200 inch; the real value depends on the mouse and the driver's sensitivity settings
* + in 320x200 modes the driver reports X in a 0..639 virtual range
* + for additional information see vendor documentation
*/
#ifndef MOUSE_SERVICES_H
#define MOUSE_SERVICES_H

#include <stdint.h>

#include "mouse_types.h"

// 0   Mouse Reset/Get Mouse Installed Flag
uint16_t mouse_reset_get_installed_flag(uint16_t* button_count);

// 1   Show Mouse Cursor
void mouse_show_cursor();

// 2   Hide Mouse Cursor
void mouse_hide_cursor();

// 3   Get Mouse Position and Button Status
void mouse_get_position_and_button_status(mouse_position_and_button_status_t* status);

// 4   Set Mouse Cursor Position
void mouse_set_cursor_position(uint16_t min, uint16_t max);

// 5   Get Mouse Button Press Information
void mouse_get_button_press_info(mouse_action_info_t* info, uint16_t button);

// 6   Get Mouse Button Release Information
void mouse_get_button_release_info(mouse_action_info_t* info, uint16_t button);

// 7   Set Mouse Horizontal Min/Max Position
void mouse_set_horizontal_range(uint16_t min, uint16_t max);

// 8   Set Mouse Vertical Min/Max Position
void mouse_set_vertical_range(uint16_t min, uint16_t max);

// 9   Set Mouse Graphics Cursor
// A   Set Mouse Text Cursor
// B   Read Mouse Motion Counters
// C   Set Mouse User Defined Subroutine and Input Mask
// D   Mouse Light Pen Emulation On
// E   Mouse Light Pen Emulation Off
// F   Set Mouse Mickey Pixel Ratio
// 10  Mouse Conditional OFF
// 13  Set Mouse Double Speed Threshold
// 14  Swap interrupt subroutines
// 15  Get mouse driver state and memory requirements
// 16  Save mouse driver state
// 17  Restore mouse driver state
// 18  Set alternate subroutine call mask and address
// 19  Get user alternate interrupt address
// 1A  Set mouse sensitivity
// 1B  Get mouse sensitivity
// 1C  Set mouse interrupt rate (InPort only)
// 1D  Set mouse CRT page
// 1E  Get mouse CRT page
// 1F  Disable mouse driver
// 20  Enable mouse driver

// 21  Reset mouse software
uint16_t mouse_reset_software(uint16_t* button_count);

// 22  Set language for messages
// 23  Get language number

// 24  Get driver version, mouse type & IRQ number
uint16_t mouse_get_driver_info(mouse_driver_info_t* info);

#endif
