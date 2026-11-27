cmake_minimum_required (VERSION 3.20)
project (libayatana-appindicator-glib VERSION 2026.11.20 LANGUAGES C)

if (CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    SET (CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "..." FORCE)
endif (CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)

add_compile_options (-Wall)

if (NOT CMAKE_BUILD_TYPE)
    set (CMAKE_BUILD_TYPE "Release")
elseif (CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options (-Wextra -Wpedantic -Werror)
endif ()

include (GNUInstallDirs)
find_package (PkgConfig REQUIRED)
pkg_check_modules (PROJECT REQUIRED IMPORTED_TARGET GLOBAL gio-2.0 gobject-2.0)
add_subdirectory (src)
add_subdirectory (data)
add_subdirectory (doc)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    include (CTest)
    enable_testing ()
    add_subdirectory (tests)
    add_subdirectory (examples)
endif ()

