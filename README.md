# Heaven-Hell Continuum - v0.7.0-beta

**a voxel game/engine in C89, with minimal dependencies if any.**

project repo: [Heaven-Hell Continuum](https://github.com/awertnex/heaven-hell-continuum)

## Game Start
- this is a single-threaded voxel game that should run decently well on
  mid-range hardware, almost everything runs on one thread, with the exception
  of graphics rendering.
- you can read 'docs/help.txt' for key bindings, or you can figure it out.
- terrain generation is lacking right now, but there are some biomes you can
  check out every now and then.
- I wrote this game to understand the systems and algorithms that make voxels
  happen, and then I started enjoying it in testing, I hope you find it
  enjoyable as well.

<img align="center" src="https://github.com/awertnex/heaven-hell-continuum/blob/main/images/2026-12-10-222755_1920x1080_scrot.png" alt="screenshot_00">

<img align="center" src="https://github.com/awertnex/heaven-hell-continuum/blob/main/images/2026-12-10-222826_1920x1080_scrot.png" alt="screenshot_01">

<img align="center" src="https://github.com/awertnex/heaven-hell-continuum/blob/main/images/2026-12-10-223111_1920x1080_scrot.png" alt="screenshot_02">

<img align="center" src="https://github.com/awertnex/heaven-hell-continuum/blob/main/images/2026-12-10-223115_1920x1080_scrot.png" alt="screenshot_03">

<img align="center" src="https://github.com/awertnex/heaven-hell-continuum/blob/main/images/2026-12-10-223127_1920x1080_scrot.png" alt="screenshot_04">

<img align="center" src="https://github.com/awertnex/heaven-hell-continuum/blob/main/images/2026-12-10-223137_1920x1080_scrot.png" alt="screenshot_05">

## Download (unzip and launch)

\# | Linux x86_64 (latest) | Windows (latest)
--- | --- | ---
tar | [v0.7.0-beta-linux-x86_64.tar.gz](https://github.com/awertnex/heaven-hell-continuum/releases/download/v0.7.0-beta/heaven-hell-continuum-v0.7.0-beta-linux-x86_64.tar.gz)
zip | [v0.7.0-beta-linux-x86_64.zip](https://github.com/awertnex/heaven-hell-continuum/releases/download/v0.7.0-beta/heaven-hell-continuum-v0.7.0-beta-linux-x86_64.zip) | [v0.7.0-beta-win64.zip](https://github.com/awertnex/heaven-hell-continuum/releases/download/v0.7.0-beta/heaven-hell-continuum-v0.7.0-beta-win64.zip)
[All Release Builds](https://github.com/awertnex/heaven-hell-continuum/blob/main/RELEASE_BUILDS.md)

## Dependencies (already bundled)

- [Fossil Engine](https://github.com/awertnex/fossil-engine) (v0.32.0-beta):
  engine that originated from this game, now is standalone
- [GLFW](https://github.com/glfw/glfw/releases) (v3.4): platform-independent
  windowing, ships with 'Fossil Engine' (headers modified)
- [buildtool](https://github.com/awertnex/buildtool) (v1.11.3): build tool used
  to build the game, ships with 'Fossil Engine' (optional, you can use make
  instead)

### windows-specific:
- [w64devkit v2.4.0](https://github.com/skeeto/w64devkit): not necessary for
  runtime, just for building from source

## Note About Versioning
**Before v0.4.0-beta, v0.4.0-dev used to be "development of v0.4.0-beta", after
that v0.4.0-dev is "development after v0.4.0-beta".**

## Build From Source

>**NOTES:**
>- for release build, run './build release', or 'make release'.
>- if build successful, you can place the built directory 'Heaven-Hell Continuum' anywhere you wish, that's the entire game.

- - -
### for linux x86_64:

1. clone:

```bash
git clone --depth=1 https://github.com/awertnex/heaven-hell-continuum.git
cd heaven-hell-continuum/
./build
```

you can use `make` instead of `buildtool`:

```bash
make
```

3. run:

```bash
./Heaven-Hell\ Continuum/hhc
```

if you want, bootstrap the build script:

```bash
cc build.c -o build
```

### additional build commands:

- `./build help`: show help and exit
- `./build show`: show build command in list format
- `./build raw`: show build command in raw format
- `./build self`: re-build build tool
- `./build release`: build as release
- `./build btdebug`: show debug info for buildtool

- - -
### for windows (using any C compiler, a suggestion is "gcc" from "mingw"): (it is very broken)

if you don't already have a C compiler:
- [w64devkit v2.4.0](https://github.com/skeeto/w64devkit) (includes gcc
  toolchain)

1. clone and build:

```command
git clone --depth=1 https://github.com/awertnex/heaven-hell-continuum.git
cd heaven-hell-continuum
./build.exe
```

2. run:

```command
./Heaven-Hell\ Continuum/hhc.exe
```

if you want, bootstrap the build script:

```command
cc.exe build.c -o build.exe
```

### additional build commands:

- `./build.exe help`: show help and exit
- `./build.exe show`: show build command in list format
- `./build.exe raw`: show build command in raw format
- `./build.exe self`: re-build build tool
- `./build.exe release`: build as release
- `./build.exe btdebug`: show debug info for buildtool

## Contributing:
contributions might be open some time soon, (saying this as of today:
2026-12-30)

## Contributors:
- [sofia](https://github.com/EdgySofia666): alpha-testing on windows

