/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#ifndef MOUSE_VERSION_H
#define MOUSE_VERSION_H

#define MOUSE_VERSION_MAJOR  0
#define MOUSE_VERSION_MINOR  2
#define MOUSE_VERSION_PATCH  0

/**
 * single comparable value: 0xMMmm (major high byte, minor low byte)
 * matches the way DOS reports its own version (major in AH, minor in AL)
 */
#define MOUSE_VERSION        ((MOUSE_VERSION_MAJOR << 8) | MOUSE_VERSION_MINOR)

#define MOUSE_VERSION_STRING "0.2.0"

#define MOUSE_MIN_BIOS_VERSION 0x0009
#define MOUSE_MIN_ENV_VERSION  0x0000

/**
* @brief   Version of MOUSE.LIB as built.
*
* Packed as 0xMMmm: major in the high byte, minor in the low byte.
* Compare with the MOUSE_VERSION macro to detect a header/library mismatch.
*/
unsigned int mouse_version();

/**
* @brief   Full version string of MOUSE.LIB as built, e.g. "1.2.3".
*
* Includes the patch number, which mouse_version() omits.
*/
const char* mouse_version_string();

#endif
