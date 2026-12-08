# AGPT Game Engine - Xenon 2000

A small 2D game engine written in SDL3, OpenGL, C++ and a Clone of Xenon 2000 made in said Engine. The repository contains two CMake targets:

- **`AGP_Engine`** - the reusable engine, built as a static library.
- **`AGP_Xenon`** - the Xenon 2000 clone, which links against the engine.

This ReadMe explains how to obtain the source code, install its dependencies, build the project, and run the game from a clean checkout.

## Table of contents

- [Requirements](#requirements)
- [1. Clone the repository](#1-clone-the-repository)
- [2. Install vcpkg](#2-install-vcpkg)
- [3. Configure the project](#3-configure-the-project)
- [4. Build](#4-build)
- [5. Run the game](#5-run-the-game)
- [Optional: AddressSanitizer build](#optional-addresssanitizer-build)
- [Troubleshooting](#troubleshooting)
- [Project layout](#project-layout)

## Requirements

Install the following tools before building:

| Tool | Requirement / purpose |
|---|---|
| Git | Clone the repository and vcpkg |
| CMake | **3.25 or newer** |
| C++ compiler | A compiler with **C++23** support |
| vcpkg | Installs the C++ dependencies declared in `vcpkg.json` |
| OpenGL-capable system | A working graphics driver and OpenGL support |

A suitable compiler toolchain is, for example:

- **Windows:** Visual Studio 2022 and a Windows SDK.
- **Linux:** GCC or Clang with C++23 support, plus the system's OpenGL development/runtime packages.


The project uses the following libraries. vcpkg installs the declared dependencies during CMake configuration:

- SDL3 (3.4 or newer)
- Box2D
- GLM
- GLAD 

The project also includes its `stb` image/packing source files and GLAD source/header files under `AGP_Engine/external_deps`.


## 1. Clone the repository

Open a terminal and clone the repository:

```bash
git clone https://github.com/xis-dev/GameEngine.git
cd GameEngine
```

All commands below should be run from the repository root — the directory containing the top-level `CMakeLists.txt`, `CMakePresets.json`, and `vcpkg.json`.

## 2. Install vcpkg

The project uses **vcpkg manifest mode**. Its dependency list and baseline are already declared in the repository's `vcpkg.json`; you do not need to install SDL3, Box2D, GLM, or GLAD manually.

Choose a directory for vcpkg. It can be outside the repository so that it can be reused by other projects.

### Windows (PowerShell)

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\dev\vcpkg
& C:\dev\vcpkg\bootstrap-vcpkg.bat
$env:VCPKG_ROOT = "C:\dev\vcpkg"
```

If you choose a different installation directory, replace `C:\dev\vcpkg` with that directory.

### Linux

```bash
git clone https://github.com/microsoft/vcpkg.git ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh
export VCPKG_ROOT="$HOME/vcpkg"
```

The environment variable must point to the **vcpkg repository directory** - the directory containing `scripts/buildsystems/vcpkg.cmake` - not to its `scripts` subdirectory.

> **Important:** The commands above set `VCPKG_ROOT` for the current terminal session. If you open a new terminal, set it again (or configure it permanently in your shell/OS environment).

## 3. Configure the project

From the repository root, run:

```bash
cmake --preset default
```

The `default` configure preset uses the vcpkg toolchain at:

```text
$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake
```

CMake will read `vcpkg.json` and vcpkg will download and build the required dependencies for your platform and triplet. The first configuration can take several minutes, depending on your internet connection and machine.

When configuration completes successfully, CMake generates the build files in the `build/` directory.

## 4. Build

Build the game target from the repository root:

```bash
cmake --build build --config Release --target AGP_Xenon
```

To build the Debug configuration instead:

```bash
cmake --build build --config Debug --target AGP_Xenon
```

The game target links against `AGP_Engine`; CMake builds the engine library as part of this step. You can also build the engine target on its own:

```bash
cmake --build build --config Release --target AGP_Engine
```

CMake generators differ in where they place executables:

- Visual Studio (multi-configuration): `build/Release/AGP_Xenon.exe` or `build/Debug/AGP_Xenon.exe`.
- Single-configuration generators (such as Ninja or Unix Makefiles): `build/AGP_Xenon` on Linux, or `build/AGP_Xenon.exe` on Windows.

The build also copies the game assets and shader files to the executable's output directory. Keep those generated folders alongside the executable when running it.

## 5. Run the game

Run the executable produced by the previous step. Use the path that matches your generator and configuration.

### Windows - Visual Studio generator

```powershell
.\build\Release\AGP_Xenon.exe
```

For Debug, use `build\Debug\AGP_Xenon.exe` instead.

### Windows - Ninja or another single-configuration generator

```powershell
.\build\AGP_Xenon.exe
```

### Linux

```bash
./build/AGP_Xenon
```


If the executable is not at the path shown, check the build output directory described in [Build](#4-build). Run it from its output directory so that its copied `assets/` and `shaders/` folders are available.

## Optional: AddressSanitizer build

The root CMake configuration provides an `ENGINE_ENABLE_ASAN` option and the repository includes an `asan` configure/build preset.

Configure and build it with:

```bash
cmake --preset asan
cmake --build build-asan --config Debug --target AGP_Xenon
```

This enables AddressSanitizer where supported by the selected compiler/toolchain. On Windows, use a compatible Visual Studio/MSVC toolchain; on other platforms, use a compiler with AddressSanitizer support.

## Troubleshooting

### `VCPKG_ROOT` is not set, or CMake cannot find the vcpkg toolchain

Make sure `VCPKG_ROOT` points to the vcpkg checkout and that this file exists:

```text
$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake
```

Set the variable in the terminal where you run CMake, then configure again.

### CMake reports that its version is too old

Install CMake **3.25 or newer**. Although the top-level CMake file declares a lower minimum, the engine and game subdirectories require CMake 3.25.

### A dependency fails to install or CMake cannot find a package

Check that vcpkg was bootstrapped successfully, that the machine has internet access, and that you configured the project from the repository root. The dependency declarations and baseline are in `vcpkg.json`; avoid manually adding a different version of one of these libraries to the build.

### You changed compilers, generators, triplets, or the vcpkg installation

CMake caches toolchain and compiler information. For a clean reconfiguration, remove the generated build directory and configure again:

```bash
# Linux
rm -rf build
cmake --preset default
```

PowerShell equivalent:

```powershell
Remove-Item -Recurse -Force build
cmake --preset default
```

### The game starts but cannot find assets or shaders

Run the executable from its generated output directory. A successful CMake post-build step copies the game's `assets/` directory and the engine's shader files next to the executable.

### The game window does not open or rendering fails

Check that your graphics drivers are installed and that your system provides a working OpenGL implementation. If the error persists, include the console output and your operating system/compiler details when reporting the issue.

## Project layout

```text
GameEngine/
├── CMakeLists.txt          # Root build configuration
├── CMakePresets.json       # default, asan, and xcode presets
├── vcpkg.json              # Dependency manifest and baseline
├── AGP_Engine/
│   ├── CMakeLists.txt      # Builds the AGP_Engine static library
│   ├── assets/shaders/     # Engine GLSL shaders
│   ├── external_deps/      # Included third-party source files
│   ├── include/            # Public engine headers
│   └── src/                # Engine implementation
└── AGP_Xenon/
    ├── CMakeLists.txt      # Builds the AGP_Xenon executable
    ├── assets/             # Game graphics/assets
    ├── include/
    └── src/                # Game implementation
```
