/**
* @author      Jeremy Simon Thornton
* @copyright   2026 Jeremy Simon Thornton
*
* MOUSELIB test harness - INT 33h mouse driver services
*/
#include "test_mouse.h"

#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#include "../MOUSE/mouse_services.h"
#include "../MOUSE/mouse_services_constants.h"
#include "../MOUSE/mouse_version.h"

/* sentinel: shows which bytes of BX the wrapper actually wrote */
#define BX_SENTINEL 0x1234

static void bx_hint(uint16_t bx) {
    if (bx == BX_SENTINEL) {
        printf("  hint: BX not written at all (still sentinel %04Xh)\n", BX_SENTINEL);
    } else if ((bx & 0xFF00) == (BX_SENTINEL & 0xFF00)) {
        printf("  hint: high byte still %02Xh: only BL was written\n", BX_SENTINEL >> 8);
    } else {
        printf("  hint: high byte changed: full BX written, BH set by the driver\n");
    }
}

void test_mouse_reset_get_installed_flag() {
    uint16_t status, status2;
    uint16_t buttons = BX_SENTINEL;
    uint16_t buttons2 = BX_SENTINEL;

    printf("Testing mouse reset / get installed flag (fn 0)...\n");

    status = mouse_reset_get_installed_flag(&buttons);
    printf("AX = %04Xh\n", status);
    assert(status == MOUSE_INSTALLED || status == MOUSE_NOT_INSTALLED);

    if (status == MOUSE_NOT_INSTALLED) {
        printf("no driver: BX undefined, not checked\n");
    } else {
        printf("BX = %04Xh -> ", buttons);
        switch (buttons) {
            case 0xFFFF: printf("two buttons (Microsoft)\n"); break;
            case 0x0000: printf("other than two (Microsoft)\n"); break;
            case 0x0002: printf("two buttons\n"); break;
            case 0x0003: printf("three buttons\n"); break;
            default:     printf("not in table\n"); bx_hint(buttons); assert(0);
        }
    }

    /* reset must be repeatable */
    status2 = mouse_reset_get_installed_flag(&buttons2);
    assert(status2 == status);
    if (status == MOUSE_INSTALLED) assert(buttons2 == buttons);
    printf("Repeatable: PASS\n");

    printf("mouse reset tests passed\n\n");
}

void test_mouse() {
    test_mouse_reset_get_installed_flag();
    printf("MOUSELIB v %s Pass.\n", mouse_version_string());
}
