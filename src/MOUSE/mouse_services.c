/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "mouse_services.h"

#include "mouse_constants.h"
#include "mouse_types.h"
#include <stdint.h>
#include <assert.h>

/**
 * INT 33,0 - Mouse Reset/Get Mouse Installed Flag
 * @note A full hardware reset is slow - it can take a second or more on some drivers
 * AX = 0000h
 * on return:
 *  AX = 0000h  mouse driver not installed
 *       FFFFh  mouse driver installed
 *  BX = button count, but not reliably a plain number:
 *       FFFFh  two buttons (Microsoft driver)
 *       0000h  other than two buttons (Microsoft driver)
 *       0002h  two buttons (some later/compatible drivers)
 *       0003h  three buttons (Mouse Systems, Logitech, CuteMouse with 3-button mouse)
 *
 * @note history:
 * + 1982: Mouse Systems PC Mouse, the first PC mouse; 3 buttons, optical, own protocol
 * + 1983: Microsoft Mouse and MOUSE.COM, which defined the INT 33h API
 * + Logitech and Mouse Systems drivers emulate the MS API but report 3 buttons in BX
 *
 * @note resets mouse to default driver values ():
 * + mouse is positioned to screen center
 * + mouse cursor is reset and hidden
 * + no interrupts are enabled (mask = 0)
 * + double speed threshold set to 64 mickeys per second
 * + horizontal mickey to pixel ratio (8 to 8)
 * + vertical mickey to pixel ratio (16 to 8)
 * + max width and height are set to maximum for video mode
 */
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
uint16_t mouse_reset_get_installed_flag(uint16_t* button_count) {
    // __watcall returns AX
    assert(button_count);
    __asm{
        .8086
        mov     ax, MOUSE_NOT_INSTALLED             ; default return value
        mov     si, MOUSE_IVT_SEG                   ; interrupt vector table mouse handler address
        mov     ds, si
        mov     si, MOUSE_IVT_OFF                   ; first defined by microsoft 1982
        mov     cx, [si]                            ; handler offset
        mov     dx, [si + 2]                        ; handler segment
        or      cx, dx
        jz      NOVEC
        mov     ax, MOUSE_RESET_GET_INSTALLED_FLAG
        int     MOUSE_SERVICE                       ; safe to call
        test    ax, ax
        jz      END                                 ; no mouse driver installed
        lds     si, button_count
        cmp     ax, MOUSE_INSTALLED
        jne     NMS                                 ; not a microsoft 2 button mouse
        mov     bx, 2
NMS:    mov     [si], bx                            ; logitech and others return actual button count
        jmp     END
NOVEC:  xor     ax, ax
END:
    }
}
#pragma enable_message(107)

/**
 * INT 33,1 - Show Mouse Cursor
 * AX = 01
 * returns nothing
 * @note increments the cursor flag;  the cursor is displayed if flag is zero;  default flag value is -1
 */
void mouse_show_cursor() {
    __asm {
        .8086
        mov     ax, MOUSE_SHOW_CURSOR
        int     MOUSE_SERVICE
    }
}

/**
 * INT 33,2 - Hide Mouse Cursor
 * AX = 02
 * returns nothing
 * @note decrements cursor flag; hides cursor if flag is not zero
 */
void mouse_hide_cursor() {
    __asm {
        .8086
        mov     ax, MOUSE_HIDE_CURSOR
        int     MOUSE_SERVICE
    }
}

/**
 * INT 33,3 - Get Mouse Position and Button Status
 * AX = 03
 * on return:
 * CX = horizontal (X) position  (0..639)
 * DX = vertical (Y) position  (0..199)
 * BX = button status:
 *
 *  |F-8|7|6|5|4|3|2|1|0|  Button Status
 *  |   | | | | | | | `---- left button (1 = pressed)
 *  |   | | | | | | `----- right button (1 = pressed)
 *  `------------------- unused
 *
 * @ values returned in CX, DX are the same regardless of video mode
 */
void mouse_get_position_and_button_status(mouse_position_and_button_status_t* status) {
    assert(status);
    __asm {
        .8086
        mov     ax, MOUSE_GET_POSITION_AND_BUTTON_STATUS
        int     MOUSE_SERVICE
        les     di, status
        mov     ax, cx
        stosw
        mov     ax, dx
        stosw
        mov     ax, bx
        stosw
    }
}

/**
 * INT 33,4 - Set Mouse Cursor Position
 *  AX = 4
 *  CX = horizontal position
 *  DX = vertical position
 *
 *  + default cursor position is at the screen center
 *  + the position must be within the range of the current video mode
 *  + the position may be rounded to fit screen mode resolution
 */
void mouse_set_cursor_position(uint16_t x, uint16_t y) {
    __asm {
        .8086
        mov     cx, x
        mov     dx, y
        mov     ax, MOUSE_SET_CURSOR_POSITION
        int     MOUSE_SERVICE
    }
}

/**
 * INT 33,5 - Get Mouse Button Press Information
 * AX = 5
 * BX = 0   left button
 *      1   right button
 * on return:
 * BX = count of button presses (0-32767), set to zero after call
 *  CX = horizontal position at last press
 *  DX = vertical position at last press
 *  AX = status:
 *
 *      |F-8|7|6|5|4|3|2|1|0|  Button Status
 *      |   | | | | | | | `---- left button (1 = pressed)
 *      |   | | | | | | `----- right button (1 = pressed)
 *      `------------------- unused
 */
void mouse_get_button_press_info(mouse_action_info_t* info, uint16_t button) {
    assert(info);
    __asm {
        .8086
        mov     ax, MOUSE_GET_BUTTON_PRESS_INFORMATION
        mov     bx, button
        int     MOUSE_SERVICE
        les     di, info
        push    ax
        mov     ax, bx
        stosw
        mov     ax, cx
        stosw
        mov     ax, dx
        stosw
        pop     ax
        stosw
    }
}

/**
 * INT 33,6 - Get Mouse Button Release Information
 *  AX = 6
 *  BX = 0  left button
 *       1  right button
 *
 *  on return:
 *  BX = count of button releases (0-32767), set to zero after call
 *  CX = horizontal position at last release
 *  DX = vertical position at last release
 *  AX = status
 */
void mouse_get_button_release_info(mouse_action_info_t* info, uint16_t button) {
    assert(info);
    __asm {
        .8086
        mov     ax, MOUSE_GET_BUTTON_RELEASE_INFORMATION
        mov     bx, button
        int     MOUSE_SERVICE
        les     di, info
        push    ax
        mov     ax, bx
        stosw
        mov     ax, cx
        stosw
        mov     ax, dx
        stosw
        pop     ax
        stosw
    }
}

/**
 * INT 33,7 - Set Mouse Horizontal Min/Max Position
 *  AX = 7
 *  CX = minimum horizontal position
 *  DX = maximum horizontal position
 *
 *  + restricts mouse horizontal movement to window
 *  + if min value is greater than max value they are swapped
 */
void mouse_set_horizontal_range(uint16_t min, uint16_t max) {
    __asm {
        .8086
        mov     cx, min
        mov     dx, max
        mov     ax, MOUSE_SET_HORIZONTAL_MIN_MAX_POSITION
        int     MOUSE_SERVICE
    }
}

void mouse_set_vertical_range(uint16_t min, uint16_t max) {
    __asm {
        .8086
        mov     cx, min
        mov     dx, max
        mov     ax, MOUSE_SET_VERTICAL_MIN_MAX_POSITION
        int     MOUSE_SERVICE
    }
}

/**
 * INT 33,21 - Reset Mouse Software
 * AX = 0021h
 * on return:
 *  AX = FFFFh  mouse driver installed and software reset performed
 *       0021h  function not supported, or no driver (AX unchanged)
 *  BX = button count, same conventions as INT 33,0:
 *       FFFFh  two buttons (Microsoft driver)
 *       0002h  two buttons (some later/compatible drivers)
 *       0003h  three buttons (Mouse Systems, Logitech, CuteMouse with 3-button mouse)
 *       BX is undefined when AX = 0021h
 *
 * @note history:
 * + introduced with Microsoft Mouse driver 6.0 (1986)
 * + an AX of 0021h cannot distinguish an older driver from no driver,
 * so fall back to INT 33,0 to tell them apart
 *
 * @note resets driver software state as INT 33,0 but without resetting the mouse hardware:
 * + mouse is positioned to screen center
 * + mouse cursor is reset and hidden
 * + no interrupts are enabled (mask = 0)
 * + double speed threshold set to 64 mickeys per second
 * + horizontal mickey to pixel ratio (8 to 8)
 * + vertical mickey to pixel ratio (16 to 8)
 * + max width and height are set to maximum for video mode
 */
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
uint16_t mouse_reset_software(uint16_t* button_count) {
    assert(button_count);
    __asm{
        .8086
        mov     si, MOUSE_IVT_SEG                   ; interrupt vector table mouse handler address
        mov     ds, si
        mov     si, MOUSE_IVT_OFF                   ; first defined by microsoft 1982
        mov     cx, [si]                            ; handler offset
        mov     dx, [si + 2]                        ; handler segment
        or      cx, dx
        jz      NOVEC
        mov     ax, MOUSE_RESET_SOFTWARE
        int     MOUSE_SERVICE                       ; safe to call
        test    ax, ax
        jns     END                                 ; function not supported, or no driver
        lds     di, button_count
        cmp     ax, MOUSE_INSTALLED
        jne     NMS                                 ; not a microsoft 2 button mouse
        mov     bx, 2
NMS:    mov     [di], bx                            ; logitech and others return actual button count
NOVEC:
END:
    }
}
#pragma enable_message(107)

/**
 * INT 33,24 - Get Driver Version, Mouse Type & IRQ Number
 * AX = 0024h
 * on return:
 *  BH = major version
 *  BL = minor version (BCD, e.g. BX = 0820h is 8.20)
 *  CH = mouse type:
 *       1  bus
 *       2  serial
 *       3  InPort
 *       4  PS/2
 *       5  HP
 *  CL = IRQ number:
 *       0     PS/2
 *       2..7  bus, serial, InPort, HP
 *  BX, CX unchanged if not supported
 *
 * @note history:
 * + introduced with Microsoft Mouse driver 6.26
 * + INT 33,21 unsupported implies INT 33,24 unsupported, but not the reverse (6.0 to 6.25)
 */
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
uint16_t mouse_get_driver_info(mouse_driver_info_t* info) {
    assert(info);
    __asm {
        .8086
        xor     bx, bx
        mov     ax, MOUSE_GET_DRIVER_VERSION_TYPE_IRQ
        int     MOUSE_SERVICE
        test    bx, bx                      ; unchanged
        jz      END                         ; return AX = 24h
        les     di, info
        mov     ax, bx
        stosw
        mov     ax, cx
        stosw
        xor     ax, ax                      ; success
END:
    }
}
#pragma enable_message(107)
