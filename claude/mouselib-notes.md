# MOUSELIB notes

Owner: Jeremy; Claude keeps it current at the end of each session. Read `claude/claude-agreement.md` first.

## MOUSELIB state (11 Dec 2026, v0.2.0)

- Done and passing (DOSBox): fn 0 (reset/installed flag), fn 1/2 (show/hide cursor), fn 3 (position and buttons), fn 4 mouse_set_cursor_position(x, y), fn 5/6 (press/release info into packed mouse_action_info_t {count, x, y, button}, button = AX current state), fn 7/8 mouse_set_horizontal_range / mouse_set_vertical_range(min, max) (min > max left to the driver to swap), fn 21h (software reset), fn 24h (driver version, type, IRQ) into packed mouse_driver_info_t {minor, major, irq, type}. The polling set is complete; bin/MOUSE.lib builds.
- Versioning: new functions bump minor (MOUSE_VERSION packs only major.minor). 1.0.0 when all four test targets pass and CGALIB's card drag works with no MOUSELIB API change.
- Next: run the tests on DOSBox-X, 86Box (MS 8.20) and the XT (watch mode 4 X stepping and the min > max swap); use it from CGALIB for drag and drop. Backlog: fn 0Fh/13h, XT timing of fn 3 vs handler. Maybe: user subroutine (fn 0Ch/14h).
- Button names: mouse_button_t enum MOUSE_BUTTON_LEFT/RIGHT/MIDDLE = 0/1/2 (index for fn 5/6 BX); bit masks are MOUSE_BUTTON_MASK_*.
- Dependencies vendored as in CGALIB: src/include/{ENV,BIOS}, src/lib/{ENV,BIOS}.lib (ENVLIB 0.0.2, BIOSLIB 0.9.1). mouse_version.c checks ENV_VERSION >= MOUSE_MIN_ENV_VERSION.
- Conventions: pointer params are asserted non-NULL; fn 24h returns 0 or MOUSE_INFO_UNSUPPORTED (24h); BX zeroed before the call, so BX=0 after it means not supported (no real driver reports version 0.00). No hexspeak sentinels (user's choice).
- Tests in src/TEST/test_mouse.c: assert-based, print registers, interactive prompts where the driver needs real input; fn 24h checks BCD version, type 1..5, IRQ 0 or 2..7. test_mouse() runs only the newest test, the rest commented out.

## Legacy: Claude's code before 13 Dec 2026

Before 13 Dec 2026, commits didn't have to say when Claude wrote library code, or why, so `git blame` can't show Claude's part in older lines. Not audited. The seven commits with a Claude trailer (d6a7b8a .. 63206d2, 8-11 Dec 2026) are all historiography updates. Library code Claude may have written before 13 Dec 2026 carries no trailer; the historiography records who decided what, chapter by chapter.
