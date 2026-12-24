# Building Quake3e Urban Terror

Run all commands from the repository root. All builds need a copy of the source:

```sh
git clone https://github.com/rorgoroth/Quake3e-UrbanTerror.git
cd Quake3e-UrbanTerror
```

The repository contains no game content. Copy the built files into your existing Urban Terror installation.

- [Windows (MSVC)](#windows-msvc)
- [Windows (MinGW)](#windows-mingw)
- [macOS](#macos)
- [Linux (Ubuntu)](#linux-ubuntu)
- [BSD (FreeBSD)](#bsd-freebsd)
- [PowerPC 64-bit (ppc64le / ppc64)](#powerpc-64-bit-ppc64le--ppc64)
- [Make options](#make-options)

## Windows (MSVC)

Install Visual Studio 2017 or later with the "Desktop development with C++" workload. SDL2 and libcurl do not need installing.

### Visual Studio

1. Open `code/win32/msvc2017/quake3e.sln`
2. Select the `Release` configuration and the `Win64` platform
3. Build `quake3e` (client) and/or `quake3e-ded` (dedicated server)

The binaries are written to `code/win32/msvc2017/output`.

The client uses the OpenGL renderer by default. For Vulkan, clean the solution, right click the `quake3e` project, open `Project Dependencies`, select `renderervk` instead of `renderer`, then rebuild.

### Command line

From a Developer Command Prompt, build a renderer first and then the client:

```bat
msbuild code\win32\msvc2017\renderervk.vcxproj -p:Configuration=Release,Platform=x64
msbuild code\win32\msvc2017\quake3e.vcxproj -p:TargetName=quake3e,Configuration=Release,Platform=x64
```

The client includes both the WASAPI and DirectSound audio backends, selectable with `\s_driver`. To build with DirectSound only, add `UseWasapi=USE_WASAPI=0` to the client's `-p:` properties.

For OpenGL, build `renderer.vcxproj` instead of `renderervk.vcxproj`. Clean both the renderer and client projects (`-t:Clean`) before switching.

Dedicated server:

```bat
msbuild code\win32\msvc2017\quake3e-ded.vcxproj -p:TargetName=quake3e.ded,Configuration=Release,Platform=x64
```

## Windows (MinGW)

Install [MSYS2](https://www.msys2.org/), open the `MSYS2 UCRT64` terminal and install the dependencies:

```sh
pacman -Syu
pacman -S make mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-zlib mingw-w64-ucrt-x86_64-zstd mingw-w64-ucrt-x86_64-brotli mingw-w64-ucrt-x86_64-libpsl
```

Build:

```sh
make -j$(nproc)
```

The binaries are written to `build/release-mingw64-x86_64`. The client may need DLLs from `/ucrt64/bin` to run outside MSYS2.

### Cross-compiling from Linux

```sh
sudo apt install make mingw-w64
make -j$(nproc) PLATFORM=mingw32 ARCH=x86_64
```

## macOS

Install the Xcode Command Line Tools and MoltenVK (required to run the Vulkan renderer):

```sh
xcode-select --install
brew install molten-vk
```

SDL2 is bundled. Build:

```sh
make -j$(sysctl -n hw.logicalcpu)
```

To build for a specific architecture, add `ARCH=x86_64` or `ARCH=aarch64`. The binaries are written to `build/release-darwin-<arch>`; keep `libSDL2-2.0.0.dylib` alongside the client.

When using `make install`, add `STRIP=echo` to skip stripping.

## Linux (Ubuntu)

Install the dependencies:

```sh
sudo apt install make gcc libcurl4-openssl-dev mesa-common-dev libxxf86dga-dev libxrandr-dev libxxf86vm-dev libasound2-dev libsdl2-dev
```

Build:

```sh
make -j$(nproc) USE_SDL=1
```

`USE_SDL=1` matches the release builds. Omit it to use the native X11/ALSA backend. The binaries are written to `build/release-linux-<arch>`.

## BSD (FreeBSD)

Install the dependencies:

```sh
pkg install gmake pkgconf sdl2 curl
```

Build with GNU Make (`gmake`, not `make`):

```sh
gmake -j$(sysctl -n hw.ncpu) USE_SDL=1
```

The binaries are written to `build/release-freebsd-<arch>`.

## PowerPC 64-bit (ppc64le / ppc64)

Install the dependencies for your OS as above, then:

```sh
# Linux
make -j$(nproc) USE_SDL=1

# FreeBSD: ARCH must be given, use ppc64le or ppc64
gmake -j$(sysctl -n hw.ncpu) USE_SDL=1 ARCH=ppc64le
```

The default target is POWER8 (`-mcpu=power8 -mvsx`), which is the minimum for these builds. To enable the POWER9 JIT optimizations, override `OPTIMIZE` (setting `-mcpu` in `CFLAGS` has no effect, as the Makefile's flag comes later):

```sh
make -j$(nproc) USE_SDL=1 OPTIMIZE="-O2 -fvisibility=hidden -mcpu=power9 -mvsx"
```

The resulting binary will not run on POWER8.

## Make options

These apply to every build above except MSVC.

| Option | Default | Description |
| --- | --- | --- |
| `BUILD_CLIENT` | `1` | Build the client |
| `BUILD_SERVER` | `1` | Build the dedicated server |
| `USE_SDL` | `0` (`1` on macOS) | Use SDL2 for video, audio and input |
| `USE_CURL` | `1` | HTTP/FTP downloads |
| `RENDERER_DEFAULT` | `vulkan` | `vulkan` or `opengl` |
| `USE_RENDERER_DLOPEN` | `0` | Build renderers as libraries, switchable with `\cl_renderer` |
| `USE_SYSTEM_JPEG` | `0` | Use the system libjpeg |
| `USE_URT_DEMO` | `1` | Record demos in the Urban Terror `.urtdemo` format |
| `USE_AUTH` | `1` | Urban Terror account authentication support |
| `USE_Q3KEY` | `1` | Derive `cl_guid` from a generated `qkey` file |

Run `make clean` before changing options.

To keep your own settings without editing the Makefile, put them in a `Makefile.local` file in the repository root, for example `RENDERER_DEFAULT = opengl`.

Add `V=1` to see the full compiler commands.

To install, pass the same options as for the build:

```sh
make install DESTDIR=/path/to/UrbanTerror
```

For a debug build, use `make debug`.
