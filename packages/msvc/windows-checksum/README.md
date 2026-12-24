# Windows checksum on the MSVC ABI

This example builds a small C++ library and a console program that calls the
Windows API. It cross-builds only: the sources require `_MSC_VER`, which Clang
defines for the MSVC ABI and for no other target, and the program prints the
module path reported by `GetModuleFileNameA` from `kernel32.lib`.

With Clang, `lld-link` and `llvm-ar` on your path, and a Windows SDK unpacked
by [xwin](https://github.com/Jake-Shadle/xwin), build it from Linux or macOS:

```sh
cargo install xwin
xwin --accept-license splat --output "$HOME/.cache/xwin/splat"
easypp build --release --target x86_64-pc-windows-msvc
```

The program prints `Windows checksum: 42` and the path of the executable. On a
non-Windows host, run it on Windows or under Wine:

```sh
wine build/x86_64-pc-windows-msvc/*/release/bin/check.exe
```

See the [platform guide](https://github.com/tcanabrava/easypp/blob/main/docs/platforms.md#cross-compiling-for-windows-with-msvc)
for the SDK layout easypp expects and why Zig is not used for this target.
