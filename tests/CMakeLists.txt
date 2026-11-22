# test-libappindicator

add_executable ("test-libappindicator" "${CMAKE_CURRENT_SOURCE_DIR}/test-libappindicator.c")
target_include_directories ("test-libappindicator" PUBLIC "${CMAKE_SOURCE_DIR}/src")
target_link_libraries ("test-libappindicator" PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies ("test-libappindicator" "ayatana-appindicator-glib")

# test-libappindicator-dbus-client

add_executable ("test-libappindicator-dbus-client" "${CMAKE_CURRENT_SOURCE_DIR}/test-libappindicator-dbus-client.c")
target_include_directories ("test-libappindicator-dbus-client" PUBLIC "${CMAKE_SOURCE_DIR}/src")
target_link_libraries ("test-libappindicator-dbus-client" PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies ("test-libappindicator-dbus-client" "ayatana-appindicator-glib")

# test-libappindicator-dbus-server

add_executable ("test-libappindicator-dbus-server" "${CMAKE_CURRENT_SOURCE_DIR}/test-libappindicator-dbus-server.c")
target_include_directories ("test-libappindicator-dbus-server" PUBLIC "${CMAKE_SOURCE_DIR}/src")
target_link_libraries ("test-libappindicator-dbus-server" PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies ("test-libappindicator-dbus-server" "ayatana-appindicator-glib")

# test-libappindicator-status-client

add_executable ("test-libappindicator-status-client" "${CMAKE_CURRENT_SOURCE_DIR}/test-libappindicator-status-client.c")
target_link_libraries ("test-libappindicator-status-client" PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies ("test-libappindicator-status-client" "ayatana-appindicator-glib")

# test-libappindicator-status-server

add_executable ("test-libappindicator-status-server" "${CMAKE_CURRENT_SOURCE_DIR}/test-libappindicator-status-server.c")
target_include_directories ("test-libappindicator-status-server" PUBLIC "${CMAKE_SOURCE_DIR}/src")
target_link_libraries ("test-libappindicator-status-server" PRIVATE PkgConfig::PROJECT ayatana-appindicator-glib)
add_dependencies ("test-libappindicator-status-server" "ayatana-appindicator-glib")

find_program (DBUS_RUN_SESSION dbus-run-session REQUIRED)
find_program (XVFB Xvfb REQUIRED)

add_test ("test-libappindicator" "dbus-run-session" "--" "${CMAKE_CURRENT_BINARY_DIR}/test-libappindicator")
add_test ("test-libappindicator-dbus" "${CMAKE_CURRENT_SOURCE_DIR}/run-test-pair.sh" "${CMAKE_CURRENT_BINARY_DIR}/test-libappindicator-dbus-client" "${CMAKE_CURRENT_BINARY_DIR}/test-libappindicator-dbus-server")
add_test ("test-libappindicator-status" "${CMAKE_CURRENT_SOURCE_DIR}/run-test-pair.sh" "${CMAKE_CURRENT_BINARY_DIR}/test-libappindicator-status-client" "${CMAKE_CURRENT_BINARY_DIR}/test-libappindicator-status-server")
