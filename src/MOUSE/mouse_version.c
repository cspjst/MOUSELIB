/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "mouse_version.h"
#include "../include/BIOS/bios_version.h"
#include "../include/ENV/env_version.h"

#if BIOS_VERSION < MOUSE_MIN_BIOS_VERSION
#pragma message("found BIOSLIB " BIOS_VERSION_STRING)
#error vendored BIOSLIB headers incorrect version
#endif

#if ENV_VERSION < MOUSE_MIN_ENV_VERSION
#pragma message("found ENVLIB " ENV_VERSION_STRING)
#error vendored ENVLIB headers incorrect version
#endif

unsigned int mouse_version() {
    return MOUSE_VERSION;
}

const char* mouse_version_string() {
    return MOUSE_VERSION_STRING;
}
