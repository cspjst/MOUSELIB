#include "mouse_version.h"
#include "../include/ENV/env_version.h"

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
