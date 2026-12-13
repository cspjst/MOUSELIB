# MOUSELIB historiography

Why MOUSELIB is the way it is: what was tried, what the driver and the hardware said, and who decided. Chapters run in date order; times are GMT (UTC in December). Earlier chapters are only changed to correct facts.

MOUSELIB is the INT 33h member of RETROLIB, C99 and 8086 asm under Open Watcom, large model, for the IBM PC, XT and clones. It exists because CGALIB's playing-card blitter needs a mouse: the goal of both libraries right now is drag and drop of cards in CGA high res.

---

## 1. Founding, and the first three functions (5–7 Dec 2026) *(reconstruction)*

No chat from these days survives, so this chapter is rebuilt from the commits, the code comments and CLAUDE.md.

### 1.1 The problem as it appeared
CGALIB was approaching sprites and drag and drop, and RETROLIB had no mouse library. The first job was the dull, necessary one: find out whether a driver is there, reset it, and find out what it is.

### 1.2 What was built
- 5 Dec: repo, README with the ANSI-shadow banner, CMake DOS build and version scaffolding in the same pattern as the sibling libraries, and `mouse_constants.h` (then `mouse_services_constants.h`) listing the Microsoft INT 33h functions. Functions 11h and 12h were left out on purpose: they are vendor extensions (PC Mouse), not part of the Microsoft API.
- 6 Dec: fn 00h reset / installed flag, then fn 21h software reset (version bumped to 0.0.4), then the fn 24h API scaffolding.
- 7 Dec: fn 24h status handling and a fix to its availability check.

### 1.3 What the driver and its history said
- **Don't call a null vector.** Fn 00h and 21h read the INT 33h vector at 0000:00CCh first and only issue the `INT` if it is non-null. On a machine with no driver loaded, an `INT 33h` through a zero vector jumps to 0000:0000.
- **BX is not a button count.** Fn 00h returns FFFFh for a Microsoft two-button mouse, 0000h for "other" on MS drivers, and an honest 2 or 3 from Logitech, Mouse Systems and CuteMouse. The library normalises FFFFh to 2 and passes the rest through.
- **Fn 21h can't tell "old driver" from "no driver".** Both leave AX = 0021h, so a caller falls back to fn 00h (the code comment records that 21h arrived with MS driver 6.0, 1986).
- **Fn 24h** (MS driver 6.26) returns version, type and IRQ, and leaves registers unchanged when unsupported. The first version preloaded CX = 0 and tested CX|BX; commit `3f36cf3` changed it to zero only BX and test BX alone, on the grounds that a real driver never reports version 0.00.

### 1.4 What was decided, and by whom
Jeremy's conventions, recorded in CLAUDE.md: pointer parameters are asserted non-NULL; fn 24h returns 0 or `MOUSE_INFO_UNSUPPORTED` (24h); no hexspeak sentinels. Results go into a packed `mouse_driver_info_t {minor, major, irq, type}`, laid out so BX and CX can be stored as two words. Tests in `src/TEST/test_mouse.c` are assert-based, print registers, and check a BCD version, type 1..5, and IRQ 0 or 2..7.

**Docs caught up:** CLAUDE.md once said fn 24h preloads CX = 0 so that CH = 0 means "not written". It now matches the code since `3f36cf3`: BX zeroed before the call, BX = 0 after it means not supported. *(Corrected 7 Dec 2026.)*

**What it adds up to:** detection that is safe on a bare machine, and a driver-info call that is honest about drivers too old to answer.

**Sources:** git log `3385650`..`37f265d` (5–7 Dec 2026); `src/MOUSE/mouse_services.c` comments; `CLAUDE.md` (MOUSELIB state, Dec 2026, v0.0.4).

---

## 2. Making Zed speak 8086 (7 Dec 2026, 19:20–20:15)

### 2.1 The problem as it appeared
Zed's clangd put red squiggles under every `__asm {` block and then under `#include <stdio.h>` from the Watcom headers, and a yellow one under `#pragma pack`. Tooling noise on every file.

### 2.2 What was done
clangd was configured globally (`~/Library/Preferences/clangd/config.yaml`) to target 32-bit x86 MSVC, which accepts `__asm {}` blocks, and the older per-project `.clangd` files were removed at Jeremy's request. Details live in `claude/mouselib-notes.md` (Editor setup) rather than here. *(Corrected 13 Dec 2026: until then they were in Claude Code's private memory note on the clangd fix, which was cleared.)*

### 2.3 What was decided, and by whom
Jeremy set the working rules for Claude in this stretch: no reviews, commits or pushes unless asked ("if i want to push gues what?"). These are in CLAUDE.md and Claude's memory.

**What it adds up to:** an editor that stays quiet about legal Watcom code.

**Sources:** Claude Code sessions 80a502f2, 6fb36332, e4453c40, 279c4299, 5fc5aa60 (7 Dec 2026), in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-MOUSELIB-src/`.

---

## 3. Handler or polling: the road to drag and drop (7 Dec 2026, 20:42–21:12)

### 3.1 The problem as it appeared
Jeremy: "I just want to install a user subroutine that is as fast as possible to gather mouse information." The plan was a driver-called handler that copies the registers into a struct, with a counter that the render loop reads and clears.

### 3.2 What was tried
Claude (DEBUG) drafted, at Jeremy's request, the whole handler path. None of it is in the repo:
- **Handler:** `__declspec(naked) __far`. It saves AX, ES and DI, then uses DI as scratch to load ES:DI with `seg`/`offset mouse_state`. That avoids loading DS, and AX stays intact for the event OR. It runs `cld`, ORs the AX event mask into `events`, stores BX, CX, DX, SI and the caller's DI with `stosw`, increments `count`, restores, and returns with `retf`.
- **`mouse_poll`:** `pushf`/`cli`, `rep movsw` of `MOUSE_STATE_WORDS` (7), then zeroes `events` and `count` using the CX = 0 that `rep` leaves behind, and `popf`. It returns the count.
- **`mouse_install` / `mouse_uninstall`:** seed the state from fn 03h before the handler goes live, then install with fn 14h (swap), saving the previous handler and mask. A second install only changes the mask with fn 0Ch. Uninstall swaps the saved handler back.
- **Open points found along the way:** fn 00h/21h silently unregister the handler; uninstall must happen on every exit path (atexit plus INT 23h/24h); fn 14h restore is last-in first-out; the MS version that introduced fn 14h is unverified.

### 3.3 What the hardware and the arithmetic said
Jeremy asked whether this was the fastest approach. It is not, and Claude first overstated the alternative. The driver's interrupt work happens whether or not a handler is installed. So the real comparison is one far call per event (about 150–200 cycles on an 8088) against one INT 33h per frame (a few hundred cycles). A serial mouse at 1200 baud manages about 40 packets a second, so either method costs under about 1% of a 4.77 MHz 8088. The cost that actually matters is the **driver's cursor redraw inside the IRQ**, so the cursor should be hidden and drawn by the game.

For drag and drop, what matters is **where the button changed**, not where the pointer is now. Fn 03h alone, and the handler as drafted, both lose the press position if the pointer moves within the same frame. Fn 05h/06h latch the position of the last press and release, and their counts, inside the driver.

### 3.4 What was decided, and by whom
Jeremy: "we'll try using int 33 to poll every loop first." The handler is parked, not abandoned.
- **Polling set:** 02h/01h hide/show, 07h/08h range (with the 0..639 virtual X of 320-wide modes), 03h, 05h and 06h. 04h, 0Fh and 13h are optional.
- **If the handler returns:** it gains press/release position latches (`MOUSE_STATE_WORDS` becomes 11).

Jeremy also pointed out that he wrote drag and drop for early Java games, so the generic state machine needed no explaining.

**What it adds up to:** the fastest mouse code on an XT is the code that keeps the driver's cursor out of the interrupt. Beyond that, choose on behaviour: no lost button edges, or simplicity.

**Sources:** Claude Code session a1e18f74-ca2d-4c48-b8c2-776079359d01 (7 Dec 2026, 20:42 onwards); the drafts are in that transcript, and the design summary is on the MOUSELIB Trello "Maybe" card.

---

## 4. Boards (7 Dec 2026, 21:12–21:37)

### 4.1 What happened
Jeremy gave Claude access to Trello to set up a MOUSELIB board like CGALIB's. Claude searched only for CGALIB, missed the MOUSELIB board Jeremy had already made (https://trello.com/b/Q14Oqc7v/mouselib), and created a duplicate. When Jeremy pointed out his board was empty, the cards were moved across, and Jeremy was asked to close the duplicate (https://trello.com/b/IZm3gwHW), which the connector cannot do.

### 4.2 What the board holds
- **Done:** fn 00h, 21h, 24h.
- **Todo:** the polling set (with a test harness owned by Claude).
- **Backlog:** fn 04h, fn 0Fh/13h, and a timing comparison on the XT.
- **Maybe:** the handler design.

The CGALIB blitter card's numbered speed run became a checklist, with card art, rotate-right, preshift and paste ticked against the CGALIB repo (`a764f7b`). The "shift right" card moved to Done, with a comment that it was implemented as a rotate rather than the fill shift it specified.

**What it adds up to:** search before you create.

**Sources:** session a1e18f74 (as chapter 3); Trello boards CGALIB (https://trello.com/b/MJ5thSFN/cgalib) and MOUSELIB.

---

## 5. The polling set, and 0.1.0 (8 Dec 2026, 19:22–20:52)

### 5.1 What was built
- Jeremy wrote and committed fn 01h/02h show and hide (`e72455c`), fn 03h position and button status (`edffe31`), and fn 05h/06h press and release info (`5c02ce9`). Fn 05h/06h fill a packed `mouse_action_info_t {count, x, y, button}`. The `button` field holds AX, the driver's current button state, not the state of the button asked about.
- The button bit masks were renamed `MOUSE_BUTTON_MASK_*`, because the new button-index enum `mouse_button_t` (LEFT = 0, RIGHT = 1, MIDDLE = 2) took the `MOUSE_BUTTON_*` names. The fn 05h/06h parameter ended up as a plain `uint16_t`.
- Claude wrote the test harness for fn 05h/06h. It checks the counts, that a call clears them, the press and release positions latched during a drag, and that AX is the current button state whichever button BX asks about.
- Claude also wrote a harness for fn 04h/07h/08h, set position and range, using the signatures agreed with Jeremy. It runs in CGA modes 6 and 4 and checks clamping, that narrowing the range pulls the pointer inside at once, that min > max is swapped, and that fn 00h restores the full range. The library functions themselves are still to be written by Jeremy.
- To set video modes, ENVLIB 0.0.2 was vendored into `src/include/ENV` and `src/lib/ENV.lib`, with BIOSLIB 0.9.1 alongside because ENV.lib calls it. This uses the same layout as CGALIB. `mouse_version.c` now checks `ENV_VERSION` against `MOUSE_MIN_ENV_VERSION`. At 0.0.x that check can never fail, because the packed `0xMMmm` value leaves out the patch number.
- In CGALIB, ENVLIB and MEMLIB, each version check's `#pragma message("found ...")` sat after its `#error` and so never printed. They were swapped at Jeremy's request.
- Jeremy bumped MOUSELIB to **0.1.0**.

### 5.2 What was decided, and by whom
Jeremy objected when Claude flagged that the enum's values overlap the masks' values, so that passing a mask where a button index belongs compiles silently. His point was that this is how C works, not a defect. The persona in `cspjst/CLAUDE.md` now says: DEBUG doesn't explain the language's facts of life, but does raise design points about the library's API, such as the name clash that led to `MOUSE_BUTTON_MASK_*`. `cspjst/` is not a git repo, so that file stays uncommitted by Jeremy's choice.

**What it adds up to:** the polling set is complete apart from 04h/07h/08h, and MOUSELIB now stands on ENVLIB the same way CGALIB does.

### 5.3 Still to do, as of the end of 8 Dec 2026
- **Write fn 04h, 07h, 08h** in `mouse_services.c` (prototypes went into `.h` in `23ca8d0`) with the agreed signatures: `mouse_set_cursor_position(x, y)`, `mouse_set_horizontal_range(min, max)` and `mouse_set_vertical_range(min, max)`. Until they exist, TEST.exe does not link (three undefined references, and nothing else wrong). Open choice: assert `min <= max` in the library, or leave the swap to the driver.
- **Rename the fn 04h prototype parameters** in `mouse_services.h:35` from `(min, max)` to `(x, y)`.
- **Run the fn 04h/07h/08h harness** on DOSBox, DOSBox-X and 86Box (MS MOUSE.COM 8.20), and on the XT. Watch the line that sets odd X in mode 4, and the min > max swap, since both depend on the driver.
- **Commit:** the MOUSELIB work went in with `23ca8d0`. The misplaced-message fixes in CGALIB, ENVLIB and MEMLIB are still uncommitted, each in its own repo.
- **Trello:** the fn 04h and fn 07h/08h cards are in Doing, both labelled HIGH, each with a comment giving its signature. The fn 05h/06h card and Claude's 03h/05h/06h harness card were moved to Done.
- After that, the Backlog holds fn 0Fh/13h and the XT timing comparison, and the handler design waits in Maybe.

**Sources:** git log `e72455c`..`5c02ce9` (8 Dec 2026); Claude Code session of 8 Dec 2026 (this chapter's chat).

---

## 6. Position and range (11 Dec 2026)

### 6.1 What was built
- Jeremy wrote fn 04h `mouse_set_cursor_position(x, y)` and fn 07h/08h `mouse_set_horizontal_range` / `mouse_set_vertical_range(min, max)`. He also renamed the fn 04h prototype parameters to `(x, y)` and bumped the version to 0.1.2. None of this was committed yet when this chapter was written.
- The library does not check `min <= max`: the fn 07h/08h comments leave the swap to the driver, and the harness confirms the driver does it.
- Claude split out a test for fn 04h on its own, `test_mouse_set_cursor_position()`, so fn 04h could be tested before fn 07h/08h existed. It runs in CGA modes 6 and 4, keeps to the default range, and checks exact placement, clamping, and FFFFh being taken as -1 and clamped to 0.

### 6.2 What the driver said
- In mode 4 the driver under test kept full 0..639 X precision: fn 04h at 101 came back as 101, and 639 as 639. The first version of the test expected X to step by 2 and assumed 638 at the right edge, and it failed on that assert. The test now accepts 638..639 in mode 4. Which driver this was (DOSBox built-in or MOUSE.COM) was not recorded. 86Box with MS 8.20 may still step by 2.
- Fn 04h, and the combined fn 04h/07h/08h test, then passed in both modes. The range checks covered: narrowing the range pulls the pointer inside at once, fn 04h is clamped to the box, min > max is swapped, fn 00h restores the full range, and the box holds against the real mouse in mode 6.

### 6.3 Trello
The fn 04h and fn 07h/08h cards moved to Done, each with a comment on what passed. Todo and Doing are now empty. The Backlog holds fn 0Fh/13h and the XT timing comparison, and the handler design waits in Maybe.

### 6.4 0.2.0, and the first MOUSE.lib
Jeremy first bumped the version to 0.1.2. Claude advised against calling it 1.0. The library had not yet been run on 86Box (MS 8.20) or on the XT, and CGALIB's drag and drop had not yet put the API under real use. Claude suggested 0.2.0 instead: new functions call for a minor bump, and the packed `MOUSE_VERSION` (`0xMMmm`) can't tell patch levels apart. Jeremy set **0.2.0** and built `bin/MOUSE.lib` (10,752 bytes, 11 Dec 2026 21:11) alongside TEST.exe. The only diagnostics were W107 "missing return value" on fn 00h, 21h and 24h, which return their value in AX from `__asm`. The bar set for 1.0.0: all four test targets pass, and CGALIB's card drag works without any change to the MOUSELIB API.

**What it adds up to:** the polling set and pointer placement are complete, which is everything CGALIB needs for drag and drop of cards.

**Sources:** Claude Code session of 11 Dec 2026 (this chapter's chat); Trello MOUSELIB board.
