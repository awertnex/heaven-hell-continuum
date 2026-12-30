# Fossil Engine - v0.32.0-beta

**a headless game engine written in C89, with minimal dependencies.**

engine repository: [Fossil Engine](https://github.com/awertnex/fossil-engine)

see engine development on my youtube: [Lily Awertnex](https://youtube.com/@LilyAwertnex)

## Goals of This Project
- to make 2D and/or 3D games, and general software (such as image editors, 3D
  editors, or GUI-based text editors and such)
- to provide simple, general-purpose (mostly) implementations so to give the
  user finer control, although some areas of the engine are less versatile still
- to compile using only a C compiler

>**NOTE ABOUT VERSIONING:** all tags before `v0.3.4-beta` belong to the repo
 [Heaven-Hell Continuum](https://github.com/awertnex/heaven-hell-continuum)
 since this engine used to be one directory in that repo.

## Projects Using This Engine
- [Heaven-Hell Continuum](https://github.com/awertnex/heaven-hell-continuum):
  single-threaded voxel game/engine

## Engine Start
- engine uses OpenGL as its primary graphics API
- all source code for the engine is in the directory `src/`
- simple and advanced examples using the engine are in the directory `examples/`
- documentation is currently in the API headers only, and somewhat in this file

## Engine Modules
- `common/`: most important module, has common definitions, base data types,
  error codes and API control.
- `debug/`: assertions and static assertions.
- `external/`: engine's external dependencies.
- `file_io/`: file i/o, creating, copying, moving files/directories and
- `process/`: executing external commands and general process management.
- `time/`: time functions, get time, delta time, limit framerate.
- `serialization/`: writing data to and reading data from byte buffers.
- `string/`: string handling, token-searching and basic hashing algorithms.
- `math/`: math functions, perlin noise functions and some RNG stuff.
- `logger/`: engine's logging system, prints to the command line and an
  internal history buffer.
- `assets/`: asset handling and pipeline, handles fonts, textures, meshes,
  camera and projection and graphics API buffers.
- `engine/`: engine's entry point, main functions and engine's own assets.
- `input/`: keyboard and mouse input handling.
- `memory/`: memory handling, memory arenas, with some security checks.
- `physics/`: physics-handling, collisions and forces.
- `plugins/`: any external plug-ins that use the engine. (right now plug-ins
  are compiled directly into the engine binary.)
- `shaders/`: pre-processing, hot-reloading and fall-back for the graphics
  API's shaders.
- `ui/`: UI library, panels, buttons, custom drawables and interactivity.
- `buildtool_config.h`: definitions and functions that the linking software
  can use to build with the engine.
- `fossil_engine.h`: include the entire engine.

## Quick Examples
a simple window:
```c
#include "fossil/fossil_engine.h" /* or wherever it's located */

struct fsl_key_bind bind_quit = {0}; /* to exit */

int main(int argc, char **argv)
{
        if (fsl_engine_init(argc, argv, "Title", 800, 800, 0) != FSL_ERR_SUCCESS)
                goto cleanup;

        bind_quit = fsl_key_bind_init(FSL_KEY_Q, 0, 0, 0, 0);

        while (fsl_engine_is_running(NULL)) { /* main loop function */
                glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

                if (fsl_is_key_press(bind_quit))
                        fsl_request_engine_close();
        }

cleanup:
        fsl_engine_close(); /* engine cleanup */
        return 0;
}
```

a simple UI panel:
```c
#include "fossil/fossil_engine.h"

struct fsl_key_bind bind_quit = {0};
struct fsl_ui_element panel = {0};

int main(int argc, char **argv)
{
        if (fsl_engine_init(argc, argv, "Title", 800, 800, 0) != FSL_ERR_SUCCESS)
                goto cleanup;

        bind_quit = fsl_key_bind_init(FSL_KEY_Q, 0, 0, 0, 0);

        /* initialize, with engine defaults */
        fsl_ui_element_init(&panel, FSL_UI_ELEMENT_TYPE_PANEL);

        while (fsl_engine_is_running(NULL)) {
                fsl_ui_start(TRUE); /* TRUE for "clear framebuffer" */
                fsl_ui_element_draw(&panel);
                fsl_ui_stop();
                fsl_fbo_blit(0); /* draw to screen framebuffer */

                if (fsl_is_key_press(bind_quit))
                        fsl_request_engine_close();
        }

cleanup:
        fsl_engine_close();
        return 0;
}
```

a simple FPS graph:
```c
#include "fossil/fossil_engine.h"

struct fsl_render *render = NULL;
struct fsl_key_bind bind_quit = {0};
struct fsl_ui_element panel = {0}; /* we don't need this, it just looks better */
struct fsl_ui_element graph = {0};

int main(int argc, char **argv)
{
        if (fsl_engine_init(argc, argv, "Title", 800, 800, 0) != FSL_ERR_SUCCESS)
                goto cleanup;

        render = fsl_render_get(); /* for delta time */
        bind_quit = fsl_key_bind_init(FSL_KEY_Q, 0, 0, 0, 0);

        fsl_ui_element_init(&panel, FSL_UI_ELEMENT_TYPE_PANEL);
        fsl_ui_element_size_set(&panel, 600, 200, 0, 0);

        /* initialize, with engine defaults */
        fsl_ui_element_init(&graph, FSL_UI_ELEMENT_TYPE_GRAPH);
        /* allocate the graph buffer with buffer size and refresh rate respectively */
        fsl_ui_element_graph_init(&graph, 256, 60);
        fsl_ui_element_flags_add(&graph, FSL_FLAG_UI_EXPAND_X | FSL_FLAG_UI_EXPAND_Y |
                FSL_FLAG_UI_GRAPH_NORMALIZE); /* set preferred flags */
        fsl_ui_element_attach(&panel, &graph);

        /*
         * map vertical range of graph to its window, if paired with flag
         * FSL_FLAG_UI_GRAPH_NORMALIZE, normalization will not go below this
         * range.
         */
        fsl_ui_element_graph_range_set(&graph, 0.0, 30.0);

        while (fsl_engine_is_running(NULL)) {
                glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

                /* push data as per refresh rate specified, here we're pushing FPS */
                fsl_ui_element_graph_push(&graph, 1.0f / render->time_delta_f);

                fsl_ui_start(TRUE);
                fsl_ui_element_draw(&panel);
                fsl_ui_element_draw(&graph);
                fsl_ui_stop();
                fsl_fbo_blit(0);

                if (fsl_is_key_press(bind_quit))
                    fsl_request_engine_close();
        }

cleanup:
    fsl_engine_close(); /* automatically releases graph buffer */
    return 0;
}
```

## Supported Platforms
- Linux x86_64
- Windows

## Dependencies (already bundled)

- [buildtool](https://github.com/awertnex/buildtool) (v1.11.3): build tool used
  to build the engine (optional, you can use make instead)
- [glfw](https://github.com/glfw/glfw) (v3.4): platform-independent windowing
  (headers modified)
    - modifications: remove `__cplusplus` guard, since the engine is C-only
- [glad](https://github.com/Dav1dde/glad) (v2.0.8): graphics API loader (header
  modified)
    - extensions: GL_ARB_bindless_texture
    - modifications: remove `__cplusplus` guard, since the engine is C-only
- [stb_truetype.h](https://github.com/nothings/stb/blob/master/stb_truetype.h)
  (v1.26): font loader (modified)
    - modifications: change all // comments to /* */ block comments to support
      C89 standard
- [stb_image.h](https://github.com/nothings/stb/blob/master/stb_image.h)
  (v2.30): image loader (modified)
    - modifications: change all // comments to /* */ block comments to support
      C89 standard
- [stb_image_write.h](https://github.com/nothings/stb/blob/master/stb_image_write.h)
  (v1.26): image writer (modified)
    - modifications: change all // comments to /* */ block comments to support
      C89 standard
- [dejavu-fonts](https://github.com/dejavu-fonts/dejavu-fonts) (v2.37): fonts of
  choice, except for 'Math Tex Gyre' (modified)
    - modifications:
        - subset: U+0000-U+00ff (or Latin-1), for all fonts

## Build From Source

a Makefile has been added alongside `buildtool`, both produce the same result,
but make is more efficient, and recommended.

>**NOTES:**
>- for release build, run `make release`.
>- if build successful, you can copy/move the files in `fossil-engine-*` into your
   project's root.
>- files:
>    - `deps/`: required headers for development.
>    - `fossil/`: required libraries and files for runtime.
>    - `lib/`: required libraries for linking.

**linux x86_64:**

clone and build:

```bash
git clone --depth=1 https://github.com/awertnex/fossil-engine.git
cd fossil-engine
make
```

bootstrap buildtool (optional):

```bash
cc build.c -o build
```

additional buildtool arguments:

- `help`: show help and exit
- `show`: show build command in list format
- `raw`: show build command in raw format
- `self`: re-build buildtool
- `release`: build as release
- `btdebug`: show debug info for buildtool

**windows (using any C compiler):**

clone and build:

```command
git clone --depth=1 https://github.com/awertnex/fossil-engine.git
cd fossil-engine
make
```

bootstrap buildtool (optional):

```command
cc build.c -o build
```

additional buildtool arguments:

- `help`: show help and exit
- `show`: show build command in list format
- `raw`: show build command in raw format
- `self`: re-build buildtool
- `release`: build as release
- `btdebug`: show debug info for buildtool

## Contributing:
contributions will open by project version `1.0.0`, if you'd like to contribute,
read the contributing rules and guidelines at
[CONTRIBUTING.md](https://github.com/awertnex/fossil-engine/blob/main/CONTRIBUTING.md),
have fun programming.
