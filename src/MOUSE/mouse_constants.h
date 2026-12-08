/**
* @author      Jeremy Simon Thornton
* @copyright   2026 Jeremy Simon Thornton
*
* @url https://stanislavs.org/helppc/int_33.html
*
* Microsoft INT 33h mouse driver functions only.
* @note 0x11 and 0x12 are omitted
* - they are vendor-specific extensions (e.g. PC Mouse) and not part of the Microsoft API
*/
#ifndef MOUSE_SERVICES_CONSTANTS_H
#define MOUSE_SERVICES_CONSTANTS_H

#define MOUSE_SERVICE                                       0x33

#define MOUSE_IVT_SEG                                       0x0000
#define MOUSE_IVT_OFF                                       0x00CC

#define MOUSE_NOT_INSTALLED                                 0x0000
#define MOUSE_INSTALLED                                     0xFFFF
#define MOUSE_SW_RESET_UNSUPPORTED                          0x0021
#define MOUSE_INFO_UNSUPPORTED                              0x0024

#define MOUSE_RESET_GET_INSTALLED_FLAG                      0x0000
#define MOUSE_SHOW_CURSOR                                   0x0001
#define MOUSE_HIDE_CURSOR                                   0x0002
#define MOUSE_GET_POSITION_AND_BUTTON_STATUS                0x0003
#define MOUSE_SET_CURSOR_POSITION                           0x0004
#define MOUSE_GET_BUTTON_PRESS_INFORMATION                  0x0005
#define MOUSE_GET_BUTTON_RELEASE_INFORMATION                0x0006
#define MOUSE_SET_HORIZONTAL_MIN_MAX_POSITION               0x0007
#define MOUSE_SET_VERTICAL_MIN_MAX_POSITION                 0x0008
#define MOUSE_SET_GRAPHICS_CURSOR                           0x0009
#define MOUSE_SET_TEXT_CURSOR                               0x000A
#define MOUSE_READ_MOTION_COUNTERS                          0x000B
#define MOUSE_SET_USER_SUBROUTINE_AND_INPUT_MASK            0x000C    // FAR CALL, RETURN WITH RETF
#define MOUSE_LIGHT_PEN_EMULATION_ON                        0x000D
#define MOUSE_LIGHT_PEN_EMULATION_OFF                       0x000E
#define MOUSE_SET_MICKEY_PIXEL_RATIO                        0x000F
#define MOUSE_CONDITIONAL_OFF                               0x0010
#define MOUSE_SET_DOUBLE_SPEED_THRESHOLD                    0x0013
#define MOUSE_SWAP_INTERRUPT_SUBROUTINES                    0x0014
#define MOUSE_GET_DRIVER_STATE_MEMORY_REQUIREMENTS          0x0015
#define MOUSE_SAVE_DRIVER_STATE                             0x0016
#define MOUSE_RESTORE_DRIVER_STATE                          0x0017
#define MOUSE_SET_ALTERNATE_SUBROUTINE_CALL_MASK_ADDRESS    0x0018
#define MOUSE_GET_USER_ALTERNATE_INTERRUPT_ADDRESS          0x0019
#define MOUSE_SET_SENSITIVITY                               0x001A
#define MOUSE_GET_SENSITIVITY                               0x001B
#define MOUSE_SET_INTERRUPT_RATE                            0x001C    // INPORT ONLY
#define MOUSE_SET_CRT_PAGE                                  0x001D
#define MOUSE_GET_CRT_PAGE                                  0x001E
#define MOUSE_DISABLE_DRIVER                                0x001F
#define MOUSE_ENABLE_DRIVER                                 0x0020
#define MOUSE_RESET_SOFTWARE                                0x0021
#define MOUSE_SET_LANGUAGE_FOR_MESSAGES                     0x0022
#define MOUSE_GET_LANGUAGE_NUMBER                           0x0023
#define MOUSE_GET_DRIVER_VERSION_TYPE_IRQ                   0x0024

// BUTTON MASKS BX
#define MOUSE_BUTTON_MASK_LEFT                                   0x0001
#define MOUSE_BUTTON_MASK_RIGHT                                  0x0002
#define MOUSE_BUTTON_MASK_MIDDLE                                 0x0004

// EVENT MASKS CX FOR 0x0C
#define MOUSE_EVENT_MOVED                                   0x0001
#define MOUSE_EVENT_LEFT_PRESSED                            0x0002
#define MOUSE_EVENT_LEFT_RELEASED                           0x0004
#define MOUSE_EVENT_RIGHT_PRESSED                           0x0008
#define MOUSE_EVENT_RIGHT_RELEASED                          0x0010
#define MOUSE_EVENT_MIDDLE_PRESSED                          0x0020
#define MOUSE_EVENT_MIDDLE_RELEASED                         0x0040
#define MOUSE_EVENT_ALL                                     0x007F

#endif
