# test-libappindicator

add_executable (test-libappindicator test-libappindicator.c)
target_include_directories (test-libappindicator PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_link_libraries (test-libappindicator PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies (test-libappindicator ayatana-appindicator-glib)

# test-libappindicator-dbus-client

add_executable (test-libappindicator-dbus-client test-libappindicator-dbus-client.c)
target_include_directories (test-libappindicator-dbus-client PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_link_libraries (test-libappindicator-dbus-client PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies (test-libappindicator-dbus-client ayatana-appindicator-glib)

# test-libappindicator-dbus-server

add_executable (test-libappindicator-dbus-server test-libappindicator-dbus-server.c)
target_include_directories (test-libappindicator-dbus-server PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_link_libraries (test-libappindicator-dbus-server PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies (test-libappindicator-dbus-server ayatana-appindicator-glib)

# test-libappindicator-status-client

add_executable (test-libappindicator-status-client test-libappindicator-status-client.c)
target_link_libraries (test-libappindicator-status-client PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies (test-libappindicator-status-client ayatana-appindicator-glib)

# test-libappindicator-status-server

add_executable (test-libappindicator-status-server test-libappindicator-status-server.c)
target_include_directories (test-libappindicator-status-server PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_link_libraries (test-libappindicator-status-server PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies (test-libappindicator-status-server ayatana-appindicator-glib)

# test-icon-visible

add_executable (test-icon-visible test-icon-visible.c)
target_include_directories (test-icon-visible PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_link_libraries (test-icon-visible PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies (test-icon-visible ayatana-appindicator-glib)

add_test (NAME test-libappindicator COMMAND dbus-run-session -- "${CMAKE_CURRENT_BINARY_DIR}/test-libappindicator")
add_test (NAME test-libappindicator-dbus COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/run-test-pair.sh" "${CMAKE_CURRENT_BINARY_DIR}/test-libappindicator-dbus-client" "${CMAKE_CURRENT_BINARY_DIR}/test-libappindicator-dbus-server")
add_test (NAME test-libappindicator-status COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/run-test-pair.sh" "${CMAKE_CURRENT_BINARY_DIR}/test-libappindicator-status-client" "${CMAKE_CURRENT_BINARY_DIR}/test-libappindicator-status-server")
add_test (NAME test-icon-visible COMMAND dbus-run-session -- "${CMAKE_CURRENT_BINARY_DIR}/test-icon-visible")
