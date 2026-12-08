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
#include <conio.h>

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
    printf("AX = %04Xh\n", status);
    assert(status == 0 || status == MOUSE_INFO_UNSUPPORTED);

    if (status == MOUSE_INFO_UNSUPPORTED) {
        printf("unsupported or no driver: info undefined, not checked\n");
    } else {
        printf("raw = %02X %02X %02X %02X\n", p[0], p[1], p[2], p[3]);
        printf("driver %X.%02X, %s mouse, IRQ %u\n",
               info.major, info.minor, mouse_type_name(info.type), info.irq);
        assert(is_bcd(info.major) && is_bcd(info.minor));
        assert(info.type >= 1 && info.type <= 5);
        assert(info.irq == 0 || (info.irq >= 2 && info.irq <= 7));
    }

    printf("mouse get driver info tests passed\n\n");
}

/* fn 1/2 return nothing, so visibility is checked by eye: y/n, asserted against expected */
static void expect_cursor(const char* step, int visible) {
    int c;
    printf("%-34s visible? (y/n)\n", step);
    do {
        c = getch() | 0x20;
    } while (c != 'y' && c != 'n');
    printf("%c\n", c);
    assert((c == 'y') == visible);
}

void test_mouse_show_hide_cursor() {
    uint16_t buttons;

    printf("Testing mouse show / hide cursor (fn 1 / fn 2)...\n");

    if (mouse_reset_get_installed_flag(&buttons) == MOUSE_NOT_INSTALLED) {
        printf("no driver: skipped\n\n");
        return;
    }
    expect_cursor("fn 0 reset (flag -1)", 0);

    mouse_show_cursor();
    expect_cursor("show (flag 0)", 1);

    mouse_hide_cursor();
    expect_cursor("hide (flag -1)", 0);

    /* nested: hides must be balanced by shows */
    mouse_hide_cursor();
    mouse_hide_cursor();
    mouse_show_cursor();
    expect_cursor("hide x2, show (flag -2)", 0);

    mouse_show_cursor();
    mouse_show_cursor();
    expect_cursor("show x2 (flag 0)", 1);

    /* show at 0 is clamped: one hide must hide again */
    mouse_show_cursor();
    expect_cursor("extra show (flag stays 0)", 1);
    mouse_hide_cursor();
    expect_cursor("hide (flag -1, clamp held)", 0);

    mouse_reset_get_installed_flag(&buttons);
    printf("mouse show / hide cursor tests passed\n\n");
}

/* show fn 3 live (cursor hidden, so no driver redraw in the way) until a key; returns last state */
static void track_until_key(const char* prompt, mouse_position_and_button_status_t* s) {
    printf("%s, then press a key\n", prompt);
    do {
        mouse_get_position_and_button_status(s);
        printf("\r  x = %3u  y = %3u  BX = %04Xh ", s->x, s->y, s->button);
    } while (!kbhit());
    getch();
    printf("\n");
}

void test_mouse_get_position_and_button_status() {
    mouse_position_and_button_status_t s;
    uint16_t buttons;

    printf("Testing mouse get position and button status (fn 3)...\n");
    assert(sizeof(s) == 6);

    if (mouse_reset_get_installed_flag(&buttons) == MOUSE_NOT_INSTALLED) {
        printf("no driver: skipped\n\n");
        return;
    }

    /* fn 0 centres the pointer; text mode reports in 8x8 cells */
    mouse_get_position_and_button_status(&s);
    printf("after fn 0: x = %u  y = %u  BX = %04Xh\n", s.x, s.y, s.button);
    assert(s.x <= 639 && s.y <= 199);
    assert((s.button & ~(MOUSE_BUTTON_MASK_LEFT | MOUSE_BUTTON_MASK_RIGHT | MOUSE_BUTTON_MASK_MIDDLE)) == 0);

    track_until_key("Move to top left, no buttons", &s);
    assert(s.x == 0 && s.y == 0 && s.button == 0);

    track_until_key("Move to bottom right, no buttons", &s);
    assert(s.x >= 632 && s.x <= 639 && s.y >= 192 && s.y <= 199 && s.button == 0);

    track_until_key("Hold LEFT", &s);
    assert(s.button == MOUSE_BUTTON_MASK_LEFT);

    track_until_key("Hold RIGHT", &s);
    assert(s.button == MOUSE_BUTTON_MASK_RIGHT);

    track_until_key("Hold LEFT + RIGHT", &s);
    assert(s.button == (MOUSE_BUTTON_MASK_LEFT | MOUSE_BUTTON_MASK_RIGHT));

    if (buttons == 3) {
        track_until_key("Hold MIDDLE", &s);
        assert(s.button == MOUSE_BUTTON_MASK_MIDDLE);
    }

    printf("mouse get position and button status tests passed\n\n");
}


static void wait_key(const char* prompt) {
    printf("%s, then press a key\n", prompt);
    getch();
}

static void get_press(mouse_button_t button, mouse_action_info_t* a) {
    mouse_get_button_press_info(a, button);
    printf("  fn 5 BX=%u: AX = %04Xh  count = %u  x = %3u  y = %3u\n",
           (unsigned)button, a->button, a->count, a->x, a->y);
}

static void get_release(mouse_button_t button, mouse_action_info_t* a) {
    mouse_get_button_release_info(a, button);
    printf("  fn 6 BX=%u: AX = %04Xh  count = %u  x = %3u  y = %3u\n",
           (unsigned)button, a->button, a->count, a->x, a->y);
}

void test_mouse_get_button_press_release_info() {
    mouse_action_info_t a;
    uint16_t buttons;

    printf("Testing mouse get button press / release info (fn 5 / fn 6)...\n");
    assert(sizeof(a) == 8);

    /* fn 0 clears the counts left over from earlier tests */
    if (mouse_reset_get_installed_flag(&buttons) == MOUSE_NOT_INSTALLED) {
        printf("no driver: skipped\n\n");
        return;
    }

    printf("after fn 0, nothing held:\n");
    get_press(MOUSE_BUTTON_LEFT, &a);    assert(a.count == 0 && a.button == 0);
    get_release(MOUSE_BUTTON_LEFT, &a);  assert(a.count == 0 && a.button == 0);
    get_press(MOUSE_BUTTON_RIGHT, &a);   assert(a.count == 0);
    get_release(MOUSE_BUTTON_RIGHT, &a); assert(a.count == 0);

    /* counts accumulate in the driver between calls; nothing is polled while waiting */
    wait_key("Click LEFT 3 times");
    get_press(MOUSE_BUTTON_LEFT, &a);    assert(a.count == 3);
    get_release(MOUSE_BUTTON_LEFT, &a);  assert(a.count == 3);
    get_press(MOUSE_BUTTON_RIGHT, &a);   assert(a.count == 0);
    printf("counts cleared by the call:\n");
    get_press(MOUSE_BUTTON_LEFT, &a);    assert(a.count == 0);
    get_release(MOUSE_BUTTON_LEFT, &a);  assert(a.count == 0);

    /* the drag-and-drop case: positions latched at press and release, not where the pointer is now */
    wait_key("Shove to top left, press LEFT, drag to bottom right, release");
    get_press(MOUSE_BUTTON_LEFT, &a);
    assert(a.count == 1 && a.x == 0 && a.y == 0);
    get_release(MOUSE_BUTTON_LEFT, &a);
    assert(a.count == 1 && a.x >= 632 && a.x <= 639 && a.y >= 192 && a.y <= 199);

    /* AX is the current button state, whichever button BX asks about */
    printf("Hold RIGHT down, and while holding it, press a key\n");
    getch();
    get_press(MOUSE_BUTTON_LEFT, &a);    assert(a.count == 0 && a.button == MOUSE_BUTTON_MASK_RIGHT);
    get_press(MOUSE_BUTTON_RIGHT, &a);   assert(a.count == 1 && a.button == MOUSE_BUTTON_MASK_RIGHT);
    wait_key("Release RIGHT");
    get_release(MOUSE_BUTTON_RIGHT, &a); assert(a.count == 1 && a.button == 0);

    if (buttons == 3) {
        wait_key("Click MIDDLE twice");
        get_press(MOUSE_BUTTON_MIDDLE, &a);   assert(a.count == 2);
        get_release(MOUSE_BUTTON_MIDDLE, &a); assert(a.count == 2);
    }

    printf("mouse get button press / release info tests passed\n\n");
}

void test_mouse() {
    //test_mouse_reset_get_installed_flag();
    //test_mouse_reset_software();
    //test_mouse_get_driver_info();
    //test_mouse_show_hide_cursor();
    //test_mouse_get_position_and_button_status();
    test_mouse_get_button_press_release_info();
    printf("MOUSELIB v %s Pass.\n", mouse_version_string());
}
