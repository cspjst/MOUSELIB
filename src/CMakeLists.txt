# Copyright (c) 2026 Jeremy Simon Thornton, License: MIT
cmake_minimum_required(VERSION 3.10)

# Toolchain (DOS / I86 / wcl) comes from cmk.sh -D flags.
project(MOUSELIB VERSION 0.2.0 LANGUAGES C)

# Compiler options
# Reference: https://users.pja.edu.pl/~jms/qnx/help/watcom/compiler-tools/cpopts.html
add_compile_options(
    -0          # 8086/8088 instructions only
    -bt=dos     # Target DOS
    -ml         # Large memory model: MUST match every program linking this lib
    -za99       # C99 (partial in OW2)
    -zp1        # 1-byte struct packing (structs are filled from asm)
    -ox         # Full optimisation (note: implies -s, no stack checks)
    -os         # Favour size
    -d2         # Full debug info
    -w2         # Warning level 2
    -zq         # Quiet
)
# Optional switches:
#   -e<n>   stop after n errors
#   -fpi87  assume 8087 present (only if every target XT has one)

# Dependencies
# Vendored copies: include/{ENV,BIOS}/*.h, lib/ENV.lib, lib/BIOS.lib
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
set(ENV_LIB  ${CMAKE_CURRENT_SOURCE_DIR}/lib/ENV.lib)
set(BIOS_LIB ${CMAKE_CURRENT_SOURCE_DIR}/lib/BIOS.lib)  # ENV.lib calls into BIOS.lib

# Sources
# Library code
file(GLOB MOUSE_SOURCES
    CONFIGURE_DEPENDS
    MOUSE/*.c
)
# Test harness
file(GLOB TEST_SOURCES
    CONFIGURE_DEPENDS
    *.c
    MOUSE/*.c
    TEST/*.c
)

# Versioning
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/../README.md.in
    ${CMAKE_CURRENT_SOURCE_DIR}/../README.md
    @ONLY
)
configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/MOUSE/mouse_version.h.in
  ${CMAKE_CURRENT_SOURCE_DIR}/MOUSE/mouse_version.h
  @ONLY
)

# Build mode options
option(MAKE_LIB "Build MOUSE.lib, and link TEST.exe against it" OFF)  # or cmake -D MAKE_LIB=ON/OFF

if(MAKE_LIB)
    # CGA.LIB from library code; TEST.exe gets CGA code only via the lib
    add_library(MOUSELIB STATIC ${MOUSE_SOURCES})
    set_target_properties(MOUSELIB PROPERTIES OUTPUT_NAME MOUSE)
    add_executable(TEST ${TEST_SOURCES})
    target_link_libraries(TEST PRIVATE MOUSELIB ${ENV_LIB} ${BIOS_LIB})
else()
    # Everything compiled straight into TEST.exe
    add_executable(TEST ${TEST_SOURCES} ${MOUSE_SOURCES})
    target_link_libraries(TEST PRIVATE ${ENV_LIB} ${BIOS_LIB})
endif()
