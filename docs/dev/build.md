<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Building FP++

> **Draft**

[Development](README.md) · [Testing](testing.md) · [Styleguide](styleguide.md)

FP++ is header-only. To use it directly, follow the
[installation instructions](../../README.md#install-and-run).
The commands below use CMake 3.24+, a single-config generator and C++20.

## Configure the test build

Run both commands from the repository root.

```sh
cmake -S . -B build
cmake --build build
```

- `FP_BUILD_TESTING` defaults to `ON`. CMake uses Git to initialise the
  pinned [vcpkg submodule](../../cmake/vcpkg.cmake) and bootstraps it if needed.
- The [test manifest](../../test/vcpkg.json) installs GoogleTest and RapidCheck.
  Use a fresh build directory when switching from classic vcpkg or a
  headers-only configuration.
- [Test binaries](../../test/CMakeLists.txt) include debug symbols and
  treat warnings as errors. See [Run the tests](testing.md#run-the-tests).

## Format and check

```sh
cmake --build build --target format
cmake --build build --target tidy
cmake --build build --target cppcheck
```

| Target | Effect |
| --- | --- |
| [format](../../cmake/format.cmake) | Runs `clang-format` **in place** on C++ files under `fp/` and `test/`. |
| [tidy](../../cmake/clang-tidy.cmake) | Runs `clang-tidy` with the build's compilation database. |
| [cppcheck](../../cmake/cppcheck.cmake) | Checks for warnings. Available when CMake finds Cppcheck during test configuration. |

Both analysers skip [compile-failure cases](testing.md#compile-failure-suite).

## Build maintenance

- `cmake --build build --target clean` removes generated test binaries,
  objects and coverage output. Configuration and installed dependencies stay.
- `cmake --build build --target vcpkg-update` advances the submodule,
  bootstraps vcpkg and reconfigures the build. Run it only for a dependency
  update. Review the submodule change before committing.

## Use FP++ in a CMake project

Place the `fp-plus-plus/` checkout next to your `CMakeLists.txt`. Save the
[README example](../../README.md#one-computation-three-ways) as `main.cpp`
in the same directory. Disable tests to skip vcpkg.

```cmake
cmake_minimum_required(VERSION 3.24)
project(weather LANGUAGES CXX)

set(FP_BUILD_TESTING OFF CACHE BOOL "Build FP++ tests")
add_subdirectory(fp-plus-plus)
add_executable(weather main.cpp)
target_compile_features(weather PRIVATE cxx_std_20)
target_link_libraries(weather PRIVATE fp++)
```

The `fp++` target supplies the include path. Set C++20 on your own target.

```sh
cmake -S . -B build-weather
cmake --build build-weather
./build-weather/weather
```

## Install under a prefix

From the same parent directory, use a fresh build directory to copy the
headers into `local/include/fp/`. The install step provides no
`find_package` configuration.

```sh
cmake -S fp-plus-plus -B build-fp -DFP_BUILD_TESTING=OFF
cmake --install build-fp --prefix "$PWD/local"
c++ -std=c++20 -Ilocal/include main.cpp -o main
./main
```
