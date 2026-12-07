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

static const char* mouse_type_name(uint8_t t) {
    switch (t) {
        case 1: return "bus";
        case 2: return "serial";
        case 3: return "InPort";
        case 4: return "PS/2";
        case 5: return "HP";
        default: return "unknown";
    }
}

static int is_bcd(uint8_t b) {
    return (b & 0x0F) <= 9 && (b >> 4) <= 9;
}

void test_mouse_get_driver_info() {
    mouse_driver_info_t info;
    uint8_t* p = (uint8_t*)&info;
    uint16_t status;

    printf("Testing mouse get driver info (fn 24h)...\n");

    status = mouse_get_driver_info(&info);
    printf("AX = %04Xh, raw = %02X %02X %02X %02X\n", status, p[0], p[1], p[2], p[3]);
    assert(status == 0 || status == MOUSE_INFO_UNSUPPORTED);

    if (status == MOUSE_INFO_UNSUPPORTED) {
        /* sentinel must survive untouched: EF BE AD DE */
        assert(p[0] == 0xEF && p[1] == 0xBE && p[2] == 0xAD && p[3] == 0xDE);
        printf("unsupported or no driver: DEADBEEF intact\n");
    } else {
        printf("driver %X.%02X, %s mouse, IRQ %u\n",
               info.major, info.minor, mouse_type_name(info.type), info.irq);
        assert(is_bcd(info.major) && is_bcd(info.minor));
        assert(info.type >= 1 && info.type <= 5);
        assert(info.irq == 0 || (info.irq >= 2 && info.irq <= 7));
    }

    printf("mouse get driver info tests passed\n\n");
}

void test_mouse() {
    test_mouse_reset_get_installed_flag();
    test_mouse_reset_software();
    test_mouse_get_driver_info();
    printf("MOUSELIB v %s Pass.\n", mouse_version_string());
}
