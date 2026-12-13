```
███╗   ███╗ ██████╗ ██╗   ██╗███████╗███████╗██╗     ██╗██████╗
████╗ ████║██╔═══██╗██║   ██║██╔════╝██╔════╝██║     ██║██╔══██╗
██╔████╔██║██║   ██║██║   ██║███████╗█████╗  ██║     ██║██████╔╝
██║╚██╔╝██║██║   ██║██║   ██║╚════██║██╔══╝  ██║     ██║██╔══██╗
██║ ╚═╝ ██║╚██████╔╝╚██████╔╝███████║███████╗███████╗██║██████╔╝
╚═╝     ╚═╝ ╚═════╝  ╚═════╝ ╚══════╝╚══════╝╚══════╝╚═╝╚═════╝
 © Jeremy Simon Thornton 2026 v 0.2.0
```
# MOUSELIB
C99/8086 library for the Microsoft INT 33h mouse driver: detection, cursor, position and buttons.

Part of RETROLIB: C99 and 8086 assembly for the 16-bit IBM PC, XT, AT and clones, built with Open Watcom (large model).

> [!NOTE]
> I write my own code and use Claude for code review, test harnesses and planning; it writes library code only when I ask.
>
> How I work with Claude, and what it may do here: [claude/claude-agreement.md](claude/claude-agreement.md)

## Dependencies

Vendored, so this repo builds on its own: headers in `src/include/<LIB>/`, libraries in `src/lib/<LIB>.lib`.

| Library | Vendored as | Version | Minimum |
|---|---|---|---|
| [BIOSLIB](https://github.com/cspjst/BIOSLIB) | `BIOS` | 0.9.1 | 0.9 (`MOUSE_MIN_BIOS_VERSION`) |
| [ENVLIB](https://github.com/cspjst/ENVLIB) | `ENV` | 0.0.2 | 0.0 (`MOUSE_MIN_ENV_VERSION`) |
