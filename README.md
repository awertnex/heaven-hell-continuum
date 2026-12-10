# Heaven/Hell Continuum - v0.6.0-dev

**a voxel game/engine in C89, with minimal dependencies if any.**

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-222755_1920x1080_scrot.png" alt="screenshot_00">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-222826_1920x1080_scrot.png" alt="screenshot_01">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-223111_1920x1080_scrot.png" alt="screenshot_02">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-223115_1920x1080_scrot.png" alt="screenshot_03">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-223127_1920x1080_scrot.png" alt="screenshot_04">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-223137_1920x1080_scrot.png" alt="screenshot_05">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-222755_1920x1080_scrot.png" alt="screenshot_00">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-222826_1920x1080_scrot.png" alt="screenshot_01">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-223111_1920x1080_scrot.png" alt="screenshot_02">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-223115_1920x1080_scrot.png" alt="screenshot_03">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-223127_1920x1080_scrot.png" alt="screenshot_04">

<img src="https://github.com/awertnex/heaven-hell_continuum/blob/main/images/2026-12-10-223137_1920x1080_scrot.png" alt="screenshot_05">

## Download (unzip and launch)

\# | Linux x86_64 (latest) | Windows (latest)
--- | --- | ---
tar | [v0.6.0-beta-linux-x86_64.tar.gz](https://github.com/awertnex/heaven-hell_continuum/releases/download/v0.6.0-beta/heaven-hell_continuum-v0.6.0-beta-linux-x86_64.tar.gz)
zip | [v0.6.0-beta-linux-x86_64.zip](https://github.com/awertnex/heaven-hell_continuum/releases/download/v0.6.0-beta/heaven-hell_continuum-v0.6.0-beta-linux-x86_64.zip) | not yet available
[All Release Builds](https://github.com/awertnex/heaven-hell_continuum/blob/main/RELEASE_BUILDS.md)

## Dependencies (already bundled)

- [buildtool v1.9.0](https://github.com/awertnex/buildtool): build tool used to build the game
- [fossil_engine v0.24.0-beta](https://github.com/awertnex/fossil_engine): engine that originated from this game, now is standalone
- [glfw v3.4](https://github.com/glfw/glfw/releases): platform-independent windowing (headers modified)
- [glad v0.1.36](https://github.com/dav1dde/glad-web): OpenGL function loader (modified)
    - extension: GL_ARB_bindless_texture
- [stb_image.h v2.30](https://github.com/nothings/stb/blob/master/stb_image.h): for loading image data (modified)
- [stb_image_write.h v1.26](https://github.com/nothings/stb/blob/master/stb_image_write.h): for writing images (modified, unused)
- [stb_truetype.h v1.26](https://github.com/nothings/stb/blob/master/stb_truetype.h): for loading font data (modified)
- [dejavu-fonts v2.37](https://github.com/dejavu-fonts/dejavu-fonts): font of choice (modified)
    - dejavu_sans_ansi.ttf (subset: U+0000-00ff)
    - dejavu_sans_bold_ansi.ttf (subset: U+0000-00ff)
    - dejavu_sans_mono_ansi.ttf (subset: U+0000-00ff)
    - dejavu_sans_mono_bold_ansi.ttf (subset: U+0000-00ff)

### windows-specific:
- [w64devkit v2.4.0](https://github.com/skeeto/w64devkit): not necessary for runtime, just for building from source

## Note About Versioning
**Before v0.4.0-beta, v0.4.0-dev used to be "development of v0.4.0-beta", after that v0.4.0-dev is "development after v0.4.0-beta".**

## Build From Source

>**NOTES:**
>- for release build, pass argument "release" into the build tool.
>- if build successful, you can place the built directory 'Heaven-Hell Continuum' anywhere you wish, that's the entire game.

- - -
### for linux x86_64:

1. clone and build:

```bash
git clone --depth=1 https://github.com/awertnex/heaven-hell_continuum.git
cd heaven-hell_continuum/
./build
```

2. run:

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
- [w64devkit v2.4.0](https://github.com/skeeto/w64devkit) (includes gcc toolchain)

1. clone and build:

```command
git clone --depth=1 https://github.com/awertnex/heaven-hell_continuum.git
cd heaven-hell_continuum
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
currently not accepting contributions since the project is in an early stage, but I will be opening contributions soon (saying this as of today: 24 Oct 2025)

## Contributors:
- [sofia](https://github.com/EdgySofia666): alpha-testing on windows

