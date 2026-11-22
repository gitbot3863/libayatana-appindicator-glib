# ayatana-appindicator.h
# ayatana-appindicator-enum-types.h

install (FILES "${CMAKE_CURRENT_SOURCE_DIR}/ayatana-appindicator.h" DESTINATION "${CMAKE_INSTALL_FULL_INCLUDEDIR}/libayatana-appindicator-glib")
install (FILES "${CMAKE_CURRENT_SOURCE_DIR}/ayatana-appindicator-enum-types.h" DESTINATION "${CMAKE_INSTALL_FULL_INCLUDEDIR}/libayatana-appindicator-glib")

# ayatana-appindicator-glib.pc

configure_file ("${CMAKE_CURRENT_SOURCE_DIR}/ayatana-appindicator-glib.pc.in" "${CMAKE_CURRENT_BINARY_DIR}/ayatana-appindicator-glib.pc" @ONLY)
install (FILES "${CMAKE_CURRENT_BINARY_DIR}/ayatana-appindicator-glib.pc" DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}/pkgconfig")

# notification-item-xml.h
# notification-item-xml.c

find_program (GDBUS_CODEGEN gdbus-codegen REQUIRED)

add_custom_command (
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/notification-item-xml.h" "${CMAKE_CURRENT_BINARY_DIR}/notification-item-xml.c"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/notification-item.xml"
    COMMAND ${GDBUS_CODEGEN} --interface-info-header --output "${CMAKE_CURRENT_BINARY_DIR}/notification-item-xml.h" "${CMAKE_CURRENT_SOURCE_DIR}/notification-item.xml"
    COMMAND ${GDBUS_CODEGEN} --interface-info-body --output "${CMAKE_CURRENT_BINARY_DIR}/notification-item-xml.c" "${CMAKE_CURRENT_SOURCE_DIR}/notification-item.xml"
    VERBATIM
)

# notification-watcher-xml.h
# notification-watcher-xml.c

add_custom_command (
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/notification-watcher-xml.h" "${CMAKE_CURRENT_BINARY_DIR}/notification-watcher-xml.c"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/notification-watcher.xml"
    COMMAND ${GDBUS_CODEGEN} --interface-info-header --output "${CMAKE_CURRENT_BINARY_DIR}/notification-watcher-xml.h" "${CMAKE_CURRENT_SOURCE_DIR}/notification-watcher.xml"
    COMMAND ${GDBUS_CODEGEN} --interface-info-body --output "${CMAKE_CURRENT_BINARY_DIR}/notification-watcher-xml.c" "${CMAKE_CURRENT_SOURCE_DIR}/notification-watcher.xml"
    VERBATIM
)

set (
    SOURCES
    ayatana-appindicator.c
    ayatana-appindicator-enum-types.c
    notification-item-xml.h
    notification-item-xml.c
    notification-watcher-xml.h
    notification-watcher-xml.c
)

# libayatana-appindicator-glib.so

add_library ("ayatana-appindicator-glib" SHARED ${SOURCES})
set_target_properties ("ayatana-appindicator-glib" PROPERTIES VERSION 2.0.0 SOVERSION 2)
target_compile_definitions ("ayatana-appindicator-glib" PUBLIC G_LOG_DOMAIN="libayatana-appindicator-glib")
target_include_directories ("ayatana-appindicator-glib" PUBLIC ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries ("ayatana-appindicator-glib" PRIVATE PkgConfig::PROJECT)
install (TARGETS "ayatana-appindicator-glib" LIBRARY DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}")

# AyatanaAppIndicatorGlib-2.0.gir

find_program (G_IR_SCANNER g-ir-scanner REQUIRED)

add_custom_command (
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/AyatanaAppIndicatorGlib-2.0.gir"
    DEPENDS "ayatana-appindicator-glib"
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMAND ${G_IR_SCANNER} "${CMAKE_CURRENT_SOURCE_DIR}/ayatana-appindicator.c" "${CMAKE_CURRENT_SOURCE_DIR}/ayatana-appindicator.h" --add-include-path=${CMAKE_CURRENT_BINARY_DIR} --c-include=libayatana-appindicator-glib/ayatana-appindicator.h --symbol-prefix=app --identifier-prefix=App --namespace=AyatanaAppIndicatorGlib --nsversion=2.0 --quiet --warn-all --include=Gio-2.0 --include=GObject-2.0 --library-path=${CMAKE_CURRENT_BINARY_DIR} --library="ayatana-appindicator-glib" --output "${CMAKE_CURRENT_BINARY_DIR}/AyatanaAppIndicatorGlib-2.0.gir"
)

install (FILES "${CMAKE_CURRENT_BINARY_DIR}/AyatanaAppIndicatorGlib-2.0.gir" DESTINATION "${CMAKE_INSTALL_FULL_DATADIR}/gir-1.0")

# AyatanaAppIndicatorGlib-2.0.typelib

find_program (G_IR_COMPILER g-ir-compiler REQUIRED)

add_custom_command (
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/AyatanaAppIndicatorGlib-2.0.typelib"
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/AyatanaAppIndicatorGlib-2.0.gir"
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMAND ${G_IR_COMPILER} --includedir=${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_BINARY_DIR}/AyatanaAppIndicatorGlib-2.0.gir -o "${CMAKE_CURRENT_BINARY_DIR}/AyatanaAppIndicatorGlib-2.0.typelib"
)

install (FILES "${CMAKE_CURRENT_BINARY_DIR}/AyatanaAppIndicatorGlib-2.0.typelib" DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}/girepository-1.0")

add_custom_target ("src" ALL DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/AyatanaAppIndicatorGlib-2.0.typelib")
