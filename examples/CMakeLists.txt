# simple-client-c

add_executable ("simple-client-c" simple-client-c.c)
target_compile_definitions ("simple-client-c" PRIVATE LOCAL_ICON="${CMAKE_CURRENT_SOURCE_DIR}/simple-client-icon.png")
target_include_directories ("simple-client-c" PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_link_libraries ("simple-client-c" PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies ("simple-client-c" "ayatana-appindicator-glib")

# simple-client-vala.c

find_program (VALAC valac REQUIRED)

add_custom_command (
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/simple-client-vala.c"
    DEPENDS "data"
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMAND ${VALAC} --pkg ayatana-appindicator-glib --pkg gio-2.0 --vapidir=${CMAKE_BINARY_DIR}/data -C simple-client-vala.vala --directory=${CMAKE_CURRENT_BINARY_DIR}
    COMMAND sed -i "s|#include\\s*<\\s*libayatana-appindicator-glib/ayatana-appindicator.h\\s*>||g; s|LOCAL_ICON|${CMAKE_CURRENT_SOURCE_DIR}/simple-client-icon.png|g" "${CMAKE_CURRENT_BINARY_DIR}/simple-client-vala.c"
    VERBATIM
)

# simple-client-vala

set_source_files_properties ("${CMAKE_CURRENT_BINARY_DIR}/simple-client-vala.c" PROPERTIES COMPILE_FLAGS " -include ${CMAKE_SOURCE_DIR}/src/ayatana-appindicator.h -Wno-unused-but-set-global -Wno-unused-parameter")
add_executable ("simple-client-vala" "${CMAKE_CURRENT_BINARY_DIR}/simple-client-vala.c")
target_link_libraries ("simple-client-vala" PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies ("simple-client-vala" "ayatana-appindicator-glib")
