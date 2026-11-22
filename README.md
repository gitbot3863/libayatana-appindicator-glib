# Ayatana Application Indicators Shared Library (GLib-2.0 reimplementation)


### Build dependencies:

- `cmake`
- `gi-docgen`
- `gobject-introspection`
- `vala`
- `glib2-devel`


### Runtime dependencies:

- `glibc`
- `glib2`


### Testing dependencies:

- `xorg-server-xvfb`
- `dbus`


### Release build:

```
cmake -S . -B build
cmake --build build
cmake --install build
```


### Test build:

```
cmake -DCMAKE_BUILD_TYPE=Debug -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
