# MOUSELIB notes

Owner: Jeremy; Claude keeps it current at the end of each session. Read `claude/claude-agreement.md` first.

## Audit (24 Dec 2026)

Audit against `claude/retrolib-new-repo.md` (Claude, at Jeremy's request, 24 Dec 2026); uncommitted until Jeremy reviews it.
- `MAKE_LIB` is an option, default OFF as before
- `@author` added to 7 files
- doc typo: `MOUSE_version()` is `mouse_version()` in mouse_version.h.in
- The default build gives exactly the same warnings as the committed code (built from HEAD to compare).
- Jeremy's decisions on the audit (24 Dec): ignore the generated Makefile everywhere, one standard .gitignore, tidy up (except *.old), bump CGALIB, fix the warnings, the unified description in DSALIB, and the guide and audit script referenced from the agreement. `claude/retrolib-audit.sh --github --build` now prints ok for all eight repos.
- bin/Makefile untracked; 3 W107s quieted, code unchanged apart from the assert line numbers the added lines shift
- `transfer.sh` and `vendor.sh` (Claude, at Jeremy's request, 24 Dec), identical in every repo: transfer.sh releases the library to lib/ and include/ from its own MAKE_LIB=ON build, refusing on any warning; vendor.sh copies a sibling's release in and updates the README table. Tested end to end in a scratch copy of all eight repos. first release made with it: MOUSELIB 0.2.0 in lib/MOUSE.lib and include/MOUSE/. ACTORLIB still vendors the MOUSE.lib built on 20 Dec; `vendor.sh MOUSE` there would replace it.
- Style fixes to the draft C style guide (DSALIB/claude/retrolib-c-style.md, Jeremy's decisions of 25 Dec), across all eight repos: 200 `if(` / `for(` / `while(` / `switch(` to `if (`, 19 `f(void)` to `f()`, 2 `void *p` to `void* p`, tabs expanded (465 lines, tab stop 4), one `} else {` joined. Machine code checked identical before and after for every changed file that builds, apart from assert line numbers in DOSLIB's test. The audit now checks these rules. Re-released from the tidied source.
- Legacy names and include guards (25 Dec): every header's guard is now named after its file (13 fixed; DOSLIB `test_dos.h` and ENVLIB `TEMP/env_detect_npx.h` had none). Names without the library prefix renamed with it: DOSLIB's file enums (`ATTR_`, `ACCESS_`, `CREATE_`, `DENY_`, `FIND_`, `FSEEK_`, `SHARE_`, `PRIVATE`, `GET/SET_DEVICE_INFO` → `DOS_...`) and interrupt vectors (`IVIDEO` → `DOS_IVIDEO` etc.), ENVLIB's `*_CRTC_STATUS_PORT` → `ENV_*`, BIOSLIB's `keyboard_scan_code_t` → `bios_keyboard_scan_code_t`. Code identical before and after, apart from assert strings in DOSLIB's file test. TEST_ and BENCH_ macros in test headers left as they are. ENVLIB TEMP/ names not renamed (not built). Vendored copies elsewhere still hold the old names until each library is released and re-vendored. MOUSELIB re-released (guard only) and re-vendored into ACTORLIB, which also replaced ACTORLIB's 20 Dec MOUSE.lib.
- Releases and style guide (25 Dec): BIOSLIB 0.9.1, DOSLIB 0.8.5, ENVLIB 0.0.2 and MEMLIB 0.6.2 re-released with transfer.sh at Jeremy's request, and every consumer re-vendored from them (ENV←BIOS, MEM←DOS, CGA/MOUSE/ACTOR←BIOS+ENV), so vendored copies carry the renamed names. `retrolib-c-style.md` signed off by Jeremy and copied to every claude/ folder and the cspjst root; the agreement, setup guide and CLAUDE.md point to it, and the audit checks it is identical everywhere. The audit's vendored check now compares the files and the .lib, not only the version string.

## MOUSELIB state (11 Dec 2026, v0.2.0)

- Done and passing (DOSBox): fn 0 (reset/installed flag), fn 1/2 (show/hide cursor), fn 3 (position and buttons), fn 4 mouse_set_cursor_position(x, y), fn 5/6 (press/release info into packed mouse_action_info_t {count, x, y, button}, button = AX current state), fn 7/8 mouse_set_horizontal_range / mouse_set_vertical_range(min, max) (min > max left to the driver to swap), fn 21h (software reset), fn 24h (driver version, type, IRQ) into packed mouse_driver_info_t {minor, major, irq, type}. The polling set is complete; bin/MOUSE.lib builds.
- Versioning: new functions bump minor (MOUSE_VERSION packs only major.minor). 1.0.0 when all four test targets pass and CGALIB's card drag works with no MOUSELIB API change.
- Next: run the tests on DOSBox-X, 86Box (MS 8.20) and the XT (watch mode 4 X stepping and the min > max swap); use it from CGALIB for drag and drop. Backlog: fn 0Fh/13h, XT timing of fn 3 vs handler. Maybe: user subroutine (fn 0Ch/14h).
- Button names: mouse_button_t enum MOUSE_BUTTON_LEFT/RIGHT/MIDDLE = 0/1/2 (index for fn 5/6 BX); bit masks are MOUSE_BUTTON_MASK_*.
- Dependencies vendored as in CGALIB: src/include/{ENV,BIOS}, src/lib/{ENV,BIOS}.lib (ENVLIB 0.0.2, BIOSLIB 0.9.1). mouse_version.c checks ENV_VERSION >= MOUSE_MIN_ENV_VERSION.
- Conventions: pointer params are asserted non-NULL; fn 24h returns 0 or MOUSE_INFO_UNSUPPORTED (24h); BX zeroed before the call, so BX=0 after it means not supported (no real driver reports version 0.00). No hexspeak sentinels (user's choice).
- Tests in src/TEST/test_mouse.c: assert-based, print registers, interactive prompts where the driver needs real input; fn 24h checks BCD version, type 1..5, IRQ 0 or 2..7. test_mouse() runs only the newest test, the rest commented out.

## Process

- No project-bootstrap (WELFARE, stakeholders, departments) for MOUSELIB: Jeremy judged it too heavy for a small INT 33h library. The historiography is the only process.
- 7 Dec 2026: Jeremy allowed Claude to commit and push its own files under `claude/` without asking. Dropped 13 Dec 2026, Jeremy: "drop it, always ask". Claude asks before committing or pushing anything, `claude/` files included.

## Editor setup (Zed and clangd, 7 Dec 2026)

- clangd in Zed flagged `__asm {` blocks. The fix is user-level, in `~/Library/Preferences/clangd/config.yaml`, and applies to all of `~/dosbox` through `If: PathMatch`: `--target=i686-pc-windows-msvc`, `-fms-extensions`, `-fasm-blocks`, empty defines for the Watcom keywords (`__far __near __huge __interrupt __watcall __based(x)`), `-D_rotl=_wc_rotl` and similar (Watcom's stdlib.h clashes with clang's MS builtins), and `-Wno-` for ignored-attributes, unknown-pragmas and const-discard.
- The MSVC x86 target is the key part: clang parses MS-style `__asm` blocks only when targeting x86, and the default macOS arm64 target rejects them, so `-fasm-blocks` alone isn't enough. Clang finds `/opt/watcom/h` through the INCLUDE environment variable (the msvc target honours it), and the x86 target defines `_M_IX86`, so the Watcom headers expand to `__near` and so on.
- A second fragment (after `---`) matches `dosbox/.*\.h` and adds `-xc-header -std=c99`; without it clangd parses .h files as objective-c++-header / c++14.
- `.8086` inside `__asm` blocks doesn't squiggle (Jeremy confirmed).
- The per-repo `.clangd` files in DOSLIB, DOSSTD, DOSFXP and RETROLIB were deleted the same day as redundant; the deletions were left uncommitted in each repo.
- `~/.config/zed/keymap.json` binds Shift+Enter in Zed's terminal to send ESC CR, so Shift+Enter gives a newline in the Claude Code prompt.

## Legacy: Claude's code before 13 Dec 2026

Before 13 Dec 2026, commits didn't have to say when Claude wrote library code, or why, so `git blame` can't show Claude's part in older lines. Not audited. The seven commits with a Claude trailer (d6a7b8a .. 63206d2, 8-11 Dec 2026) are all historiography updates. Library code Claude may have written before 13 Dec 2026 carries no trailer; the historiography records who decided what, chapter by chapter.
