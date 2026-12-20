cmake_minimum_required (VERSION 3.20)
project (libayatana-appindicator-glib VERSION 2026.11.20 LANGUAGES C)

if (CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set (CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "..." FORCE)
endif (CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)

add_compile_options (-Wall)

if (NOT CMAKE_BUILD_TYPE)
    set (CMAKE_BUILD_TYPE "Release")
elseif (CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options (-Wextra -Wpedantic -Werror)
endif ()

set (CMAKE_INCLUDE_CURRENT_DIR ON)

include (GNUInstallDirs)
find_package (PkgConfig REQUIRED)
find_program (GDBUS_CODEGEN gdbus-codegen REQUIRED)
find_program (G_IR_SCANNER g-ir-scanner REQUIRED)
find_program (G_IR_COMPILER g-ir-compiler REQUIRED)
find_program (GI-DOCGEN gi-docgen)
find_program (VAPIGEN vapigen REQUIRED)
pkg_check_modules (PROJECT REQUIRED IMPORTED_TARGET GLOBAL gio-2.0 gobject-2.0)

add_subdirectory (src)
add_subdirectory (data)
add_subdirectory (doc)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    include (CTest)
    find_program (DBUS_RUN_SESSION dbus-run-session REQUIRED)
    find_program (XVFB Xvfb REQUIRED)
    find_program (VALAC valac REQUIRED)
    add_subdirectory (tests)
    add_subdirectory (examples)
endif ()

