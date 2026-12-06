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
#include "../MOUSE/mouse_constants.h"
#include "../MOUSE/mouse_version.h"

#define BX_SENTINEL 0x1234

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
            default:     printf("not in table\n"); assert(0);
        }
    }

    /* reset must be repeatable */
    status2 = mouse_reset_get_installed_flag(&buttons2);
    assert(status2 == status);
    if (status == MOUSE_INSTALLED) assert(buttons2 == buttons);
    printf("Repeatable: PASS\n");

    printf("mouse reset tests passed\n\n");
}

void test_mouse_reset_software() {
    uint16_t status, status2, status0;
    uint16_t buttons = BX_SENTINEL;
    uint16_t buttons2 = BX_SENTINEL;
    uint16_t buttons0;

    printf("Testing mouse reset software (fn 21h)...\n");

    status = mouse_reset_software(&buttons);
    printf("AX = %04Xh\n", status);
    assert(status == MOUSE_INSTALLED || status == MOUSE_SW_RESET_UNSUPPORTED);

    if (status == MOUSE_SW_RESET_UNSUPPORTED) {
        printf("unsupported or no driver: BX undefined, not checked\n");
    } else {
        printf("BX = %04Xh -> ", buttons);
        switch (buttons) {
            case 0xFFFF: printf("two buttons (Microsoft)\n"); break;
            case 0x0002: printf("two buttons\n"); break;
            case 0x0003: printf("three buttons\n"); break;
            default:     printf("not in table\n"); assert(0);
        }
    }

    /* reset must be repeatable */
    status2 = mouse_reset_software(&buttons2);
    assert(status2 == status);
    if (status == MOUSE_INSTALLED) assert(buttons2 == buttons);
    printf("Repeatable: PASS\n");

    /* cross-check with fn 0: 21h supported implies a driver, and the same button count */
    status0 = mouse_reset_get_installed_flag(&buttons0);
    if (status == MOUSE_INSTALLED) {
        assert(status0 == MOUSE_INSTALLED);
        assert(buttons == buttons0);
        printf("Matches fn 0 BX: PASS\n");
    } else {
        printf("fn 0 AX = %04Xh -> %s\n", status0,
               status0 == MOUSE_INSTALLED ? "driver older than 6.0" : "no driver");
    }

    printf("mouse reset software tests passed\n\n");
}

void test_mouse_get_driver_info() {
    static const char* types[] = { "?", "bus", "serial", "InPort", "PS/2", "HP" };
    mouse_driver_info_t info;

    printf("Testing get driver version, type & IRQ (fn 24h)...\n");

    mouse_get_driver_info(&info);

    if (info.minor == 0xEF && info.major == 0xBE &&
        info.irq   == 0xAD && info.type  == 0xDE) {
        printf("not supported (DEADBEEF): driver older than 6.26 or absent\n\n");
        return;
    }

    printf("version: %X.%02X\n", info.major, info.minor);
    printf("type:    %u (%s)\n", info.type, info.type <= 5 ? types[info.type] : "unknown");
    printf("IRQ:     %u%s\n\n", info.irq, info.irq == 0 ? " (PS/2)" : "");
}

void test_mouse() {
    test_mouse_reset_get_installed_flag();
    test_mouse_reset_software();
    test_mouse_get_driver_info();
    printf("MOUSELIB v %s Pass.\n", mouse_version_string());
}
