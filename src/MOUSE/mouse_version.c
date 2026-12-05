#include "mouse_version.h"
//#include "../include/BIOS/bios_version.h"

//#if BIOS_VERSION < MOUSE_MIN_BIOS_VERSION
//#error vendored BIOSLIB headers incorrect version
//#pragma message("found BIOSLIB " BIOS_VERSION_STRING)
//#endif

unsigned int mouse_version() {
    return MOUSE_VERSION;
}

const char* mouse_version_string() {
    return MOUSE_VERSION_STRING;
}
