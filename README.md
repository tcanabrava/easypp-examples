# Easypp example catalog

Projects are organized as `type/library/project`. Use `easypp new --list`
to list them, then choose one by its path:

```sh
easypp new --example desktop/qt/qt-tasks
cd qt-tasks
easypp build
```

`easypp new --example default/cli/hello` creates `./hello`.
Each example’s README records
its toolchain and library requirements.

For cross-compilation, try the [Cortex-M ticker](embedded/arm/firmware-ticker)
with GCC, [GBA tiles](embedded/arm/gba-tiles) with Clang and generated
assets, or [ARM64 Linux](systems/qemu/qemu-cpp) with GCC or Zig.
[Kernel dice](systems/linux/kernel-dice) combines a kernel module and a
user-space client.

The LLVM-MOS SDK examples use driver-managed linking. Try the
[NES color cycle](embedded/6502/nes-color-cycle),
[Commodore 64 raster bar](embedded/6502/c64-raster),
[Atari 8-bit joystick trail](embedded/6502/atari-trail), or
[Commander X16 string art](embedded/6502/cx16-strings).

Easypp copies ordinary files as they are. A file ending in `.tera` is a
UTF-8 Tera template. Easypp renders it and removes the suffix. Templates
can use `project_name`, `clang_format`, and `clang_tidy`.

Original examples are MIT licensed. Imported examples retain their
upstream licenses, including the notices in
[KMines](desktop/kf6/kmines/LICENSES) and [VTE](desktop/gtk/vte/COPYING.README).

## C++ documentation

Each project below turns code from its tests into a guide. Follow the setup
instructions in the linked README, run the command from that project and
open `build/doc/html/index.html`.

| Example | What to look for | Command |
| --- | --- | --- |
| [Life](desktop/gtk/life#documentation) | Doxygen follows a glider for 48 generations using snippets from the rule tests. | `easypp doc --config docs/Doxyfile` |
| [Asio KV](networking/boost/asio-kv#protocol-manual-and-c-reference) | Sphinx explains the JSON protocol and Breathe links the guide to the C++ reference. | `easypp doc --config docs/conf.py` |
| [Qt Tasks](desktop/qt/qt-tasks#qt-documentation) | QDoc connects Qt Test examples to the model's properties, slots and signals. | `easypp doc --config docs/tasks.qdocconf` |

In Life and Qt Tasks, `easypp doc --tests` also builds a separate Doxygen
reference in `build/doc-tests/html`. Use `easypp test` to run the cases.

## Package providers

The following projects declare packages directly in `easypp.conf`.

| Project | Demonstrates |
| --- | --- |
| [Conan JSON message](packages/conan/json-message) | A versioned header-only dependency |
| [vcpkg table](packages/vcpkg/fmt-table) | Linking the fmt port |
| [Spack checksum](packages/spack/zlib-checksum) | Checking a CRC32 using a Spack environment |
| [MXE Windows version](packages/mxe/windows-version) | Cross-compiling a Windows executable with zlib |

## Protocol Buffers and gRPC

These projects keep `.proto` files next to the code that uses them. The
included header selects the generator, so they need no build configuration.

| Project | Demonstrates |
| --- | --- |
| [Weather report](default/protobuf/weather-report) | C++ messages, schemas that import each other, and JSON output |
| [Sensor log](default/protobuf/sensor-log) | C messages with protobuf-c behind a plain C interface |
| [Thermostat](networking/grpc/thermostat) | A gRPC server, a client and a test that connects them |

## GLib and GStreamer

The libraries in these projects share include folders. Easypp picks each one
from the headers in use, without any build configuration.

| Project | Demonstrates |
| --- | --- |
| [Text video](desktop/gstreamer/text-video) | A video frame from a GStreamer pipeline, printed as text |
| [Bus counter](desktop/gio/bus-counter) | A D-Bus service, a client and a test that connects them |

## Library visibility

The [visibility examples](default/visibility) show which headers, compiler
settings and link dependencies reach a C++ client. Start with
[Private control](default/visibility/private-control), compare
[Short enum](default/visibility/short-enum), then try
[Moving an SDK](default/visibility/moved-sdk).

All twelve projects build in their original form. Four include a deliberate
mistake you can reproduce in a disposable copy.
