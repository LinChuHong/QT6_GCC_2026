# Qt 6.11.2 MinGW project

This project uses Qt Widgets, MinGW, Ninja, and vcpkg on Windows. The notes below capture the setup and fixes for the build and launch problems encountered here.

## Prerequisites

- CMake
- Ninja available at `C:\Users\Administrator\scoop\shims\ninja.exe`
- MinGW GCC on `PATH`
- vcpkg installed with `VCPKG_ROOT` set

For this Scoop installation, resolve the `current` junction to the actual vcpkg directory before launching VS Code:

```powershell
$env:VCPKG_ROOT = (Get-Item -LiteralPath 'C:\Users\Administrator\scoop\apps\vcpkg\current').Target
$env:PATH = "C:\Users\Administrator\scoop\shims;$env:PATH"
code .
```

These are process environment variables. Launching VS Code from this PowerShell window lets CMake Tools inherit them. If VS Code is already open, restart it after changing the environment.

## Configure and build in VS Code

1. Open the project folder in VS Code.
2. Run **CMake: Select Configure Preset** and choose `mingw-debug`.
3. Run **CMake: Configure** if prompted.
4. Select `qt6_6` as the launch target.
5. Use **CMake: Build** to build, then **CMake: Run Without Debugging** (or the CMake Tools Run button) to launch.

The preset writes the build to `build-realpath-ninja`. It also sets the Ninja executable and passes a vcpkg buildtrees root under the project directory.

## Issues and fixes

### `qtbase ... BUILD_FAILED`

`BUILD_FAILED` is only vcpkg's summary. Inspect the detailed configure output in:

- `build-realpath-ninja/vcpkg_installed/vcpkg/issue_body.md`
- `build-realpath-ninja/vcpkg-buildtrees/qtbase/config-x64-mingw-dynamic-out.log`

Qt's configure step rejected vcpkg's default build path because Scoop uses junctions for both `apps/vcpkg/current` and `apps/vcpkg/<version>/buildtrees`. Resolving `VCPKG_ROOT` alone did not fix the second junction. The `VCPKG_INSTALL_OPTIONS` entry in [CMakePresets.json](./CMakePresets.json) directs vcpkg build files to `build-realpath-ninja/vcpkg-buildtrees`, outside Scoop's junctions.

### CMake cannot find Ninja

If CMake reports that it cannot find a build program for Ninja, make sure Scoop's `shims` directory is on `PATH`. The preset also sets `CMAKE_MAKE_PROGRAM` to the Ninja shim explicitly.

### The executable builds but no window appears

Building does not launch the application. The executable is `build-realpath-ninja/qt6_6.exe`; `main.cpp` creates and shows the main window. Since Qt is dynamically linked, the process also needs the Qt DLLs and the Windows platform plugin. [`.vscode/settings.json`](./.vscode/settings.json) adds the vcpkg debug/release DLL folders and the debug `qwindows.dll` plugin path to the CMake Tools launch environment.

When using CMake Tools, select the `mingw-debug` configure preset and `qt6_6` launch target before running. The launch environment applies to both **Run Without Debugging** and CMake Tools debugging.
