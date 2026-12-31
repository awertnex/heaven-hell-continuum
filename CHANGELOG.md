# changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

>**NOTES:**
>- the changelog format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
   since game version `v0.5.0-dev`, with some modification: changelogs start as
   lower-case, change headers are level 4 instead of level 3.

## [0.7.0-beta] 2027-01-01

#### added
- add voxel baked ambient occlusion.
- make flashlight and sunlight affect baked AO.
- add better lighting for hotbar items.
- add world state saving.
- add player state saving.
- add world load and world exit request handling via functions
  `request_world_load()` and `request_world_exit()`.
- add loading of mandatory chunk region around player when entering world.
- add voxel baked ambient-occlusion.
- add internal play-time counter. (only counts if in a world and unpaused.)
- add config for day-time world initialization and enabling/disabling time-tick.
- add terrain shaping contexts, now chunk generation expects an external shaping
  function for each axis: the axis-specific functions don't have to be different
  functions, they're just noise axis initializers, they also can be decoy
  functions for axes that don't need generation, (e.g., the Z axis in 2d terrain
  shaping) there's one noise-bake function and one terrain-shape function
  required.
- add support for chunking-independent terrain shaping.

#### changed
- world saving has been temporarily turned off, player stats do save, world
  state does save, but chunks don't, it is not optimized at all and makes the
  game unplayable, will be fixed in a later version.
- make color-grading more rich.
- increase sky light and moon light intensity.
- change repository name 'heaven-hell_continuum' -> 'heaven-hell-continuum'.
- change chunk file format from host byte-order to big-endian byte-order.
- update engine version to v0.32.0-beta.
- make world loading and unloading pipeline tidier and managed internally.
- separate player kinematics accumulators for when walking vs flying.
- change debug info drawing from text_push based to UI element based.
- use engine's new serialization API to serialize chunks.
- serialize chunks to separate 'region' directories.

#### removed
- remove skybox debug info. (<F3>)
- remove look-ups entirely, building them is fast enough to not require saving
  them.

#### fixed
- fix hotbar item textures.

#### security
- the game sometimes crashes on windows, I suspect it's something about
  collision resolution, I will fix it next version since I was planning to
  release on new-year.
- there's a few "errors" when starting up the game, they don't mean anything,
  will be fixed next version.
- SSAO is very laggy, especially when geometry is near camera.
- MSAA shows seams between quads.
- player spawn puts player anywhere, even inside blocks.
- camera mode 'stalker' doesn't pick a block to rest on and follow player,
  it just becomes stationary, but does follow player.
- camera mode 'spectator' not implemented (it's supposed to exit player and
  move freely like a drone).
- block light is hard-coded, for now.

## [0.6.0-beta] 2026-12-10

#### achievements
- first working version of the continuum. (complete)
- new seamless-tiling noise sampler. (moved to engine as plug-in)
- new quad-mesher and renderer. (7x increase in FPS)

#### added
- add inventory container texture.
- add GUI-scale integration.
- add 'super-debugger' for advanced options. (press <Tab> to open panel)
- add chunk-receipt debug info for player current chunk.
- new plug-in 'big_num_separator' for an economic representation of numbers.
  (I wrote this thing back in 2021 thinking I will never use it for anything,
  so, I brought it back, with its original name)
    - moved to engine as plug-in.
- add screen-space ambient occlusion. (toggled via super-debugger)

#### changed
- update engine version to v0.24.0-beta.
- change terrain noise sampling to be cached per axis.
- `hhc_chunk.mesh` is now a mesh pointer so it can be allocated and managed by a
  `chunk_draw` when there's mesh data.
- make chunk gizmo an actual custom drawable UI element.
- put skybox drawing in its own function. (as oppose to being part of the giant
  function `world_draw()`)
- make flashlight an actual spotlight and add smooth motion to it.

#### removed
- since 'super-debugger' is back; remove debug key bindings, now <Tab> shows
  'super-debugger' with those options as buttons.

#### fixed
- fix mouse garbage-delta when centering on screen.
- fix chunk gizmo's alpha background not showing up.
- fix segfault when player flies at blocks at high speed. (it's not collision,
  it's an out-of-bounds access when player dies)
- player can now interact with blocks beyond world edge.
- fixed menu navigation bug: menus had lingering state that messed with cursor
  visibility and menu drawing.

#### security
- UI element labels are delayed by 1 frame, it's more apparent when resizing the
  window. (engine bug, not game bug)
- chunk lighting sometimes dips to darkness for a frame when chunks are
  modified.
- sometimes chunks are missing meshes, you can place a block in them or break a
  block to produce the mesh.
- SSAO is very laggy when geometry is near camera.
- MSAA shows seams in the skybox.
- player spawn puts player anywhere, even inside blocks.
- Swept AABB collision has been disabled for now, regular AABB collision is
  used.
- block-breaking is instant, and it's a press-event, not a hold-event,
  same for block-placement.
- camera mode 'stalker' doesn't pick a block to rest on and follow player,
  it just becomes stationary, but does follow player.
- camera mode 'spectator' not implemented (it's supposed to exit player and
  move freely like a drone).
- block light is hard-coded, for now.

## [0.5.0-beta] 2026-06-08

#### added
- add world-saving (chunks are just dumped to disk and retrieved on world-load,
        but at least they're compressed using RLE)
- add inventory item displays (no textures yet)
    - add debug info about targeted block
- add function 'engine/dir.c/get_base_name()'
- add engine API exposure definitions in 'engine/h/common.h'
- add helpful build commands:
    - self: build build tool
    - all: build build tool, engine and game
    - noproject: don't execute the build function passed to 'engine_build()'
- add memory manamgement stuff:
    - arena allocators:
        - function '_mem_map_arena()'
        - cool function '_mem_push_arena()', grows dynamically and
          auto-relocates all resident pointers with it
        - function '_mem_unmap_arena()'
        - functions '_mem_request_page_size()' and 'mem_request_page_size()'
          (internal use)
    - function '_mem_remap()'
- added page size alignment for 'sys/mman.h' functions
- added better memory alignment for memory arena pushes but also tight-packing
  for small pushes (I made it so that multiple pushes can use the same memory
  page as long as they're small enough to fit within it, otherwise the
  overlapping block will be pushed to the next page)
- add advanced logger, now logs to console, to screen, to file, and takes flags
  for custom options
- add function 'fsl_shader_free()' to unload individual shaders
- add mouse wheel scrolling in GUI logger (press 'Tab' for 'super debug' to
  scroll)

#### changed
- change c standard from c99 -> c89
- update engine version to `fossil_engine v0.10.0-beta`
- improve logging of commands:
    - chunk boundary toggling commands
    - chunk queue visualizer toggling commands
    - bounding box toggling commands
    - flashlight toggling commands
- change 'engine/h/platform.h' -> 'engine/h/process.h'
- update buildtool version to `v1.8.7`

#### removed
- remove build tool into its own repository and re-introduced as a dependency
- remove the engine, then added the engine back to the repository as a
  dependency

#### fixed
- fix engine build tool not copying required libraries to deployment directory
- fix misaligned GUI logger strings
- fix very sneaky and annoying segfault:
    - I wrongfully assumed since "if (!p)" protected against NULL pointers it
      protected against un-allocated memory... and then I ate dirt

#### security
- segfault when allocating smaller than 256 bytes for 'size' in function
  'mem_alloc_buf()'
- player spawn puts player anywhere, even inside blocks
- collision is broken:
    - blocks tug on player
    - player collides with imaginary blocks near actual blocks
    - flying at blocks at high speed results in a floating point exception
      (segfault)
- physics have been disabled, now the player glides across blocks and flies
  with no drag except for natural air drag (very annoying)
- block-breaking is instant, and it's a press-event, not a hold-event,
  same for block-placement
- camera mode 'stalker' doesn't pick a block to rest on and follow player,
  it just becomes stationary, but does follow player
- camera mode 'spectator' not implemented (it's supposed to exit player and
  move freely like a drone)
- 'Sample Block' not implemented
- block light is hard-coded, for now

## [0.4.0-beta] 2026-01-18

#### changed
- added player air control while not flying
- made movement kinematic (physically-based):
    - acceleration_rate
    - input: vector that takes raw keyboard input * acceleration_rate
    - acceleration: vector that takes 'Player.input'
    - velocity: vector that accumulates 'Player.acceleration'
    - 'Player.pos' accumulates 'Player.velocity'
    - Player.drag: air drag
- added working collision even at high speeds (see 'bugs and fixes')
- fixed double click infinite loop when a release state is recorded between
  a key press and a key hold (when pressing and releasing too quick)
- added nice color variation to chunk gizmo (Alt + G)
- added caves, a sand biome, and better terrain in general
- added multi-block placement (numbers 1..0, or scroll wheel to select)
- added more blocks
- fixed texture colors (semi-transparency used to be fully opaque)
- added camera mode 'stalker':
    - camera anchors itself to a random block within a certain distance from the
      player and stalks the player, changes anchor if distance increases,
      the distance limit is either the closer between max render distance or the
      hard-coded max anchor distance
    - mouse movement and keyboard controls still control the player,
      not the camera
- added screenshot support
- added logger buffer, now it draws logs on screen
- added logger saving to files on disk (see 'bugs and flaws')
- added command logging (prints only the text to logger buffer, unless error, then prints tag and error code)
- added player death and some death messages
- optimized text rendering
- added coloring per string for text rendering
- added ui drawing module for engine (see 'bugs and flaws')

#### security
- extremely high speeds (e.g. 3000 m/s) break collision detection
- high speeds now segfault
- if logger can't find log directory, it saves logs to engine log directory, if not found, it saves to current working directory (it should not save at all if so)
- 'draw_ui_9_slice()' function doesn't work yet

## [0.3.0-beta] 2025-12-10

#### changed
- nudging the major version up by 1 is an understatement, this is almost
  an entirely different game from the previous version
- changed directory structure completely
- removed instance directories, now the main directory is the only instance
- added baking for lookup tables for faster runtime fetching
- fixed many chunk priority queue bugs
- added bounding boxes for 'player chunk' and 'player collision-check
  bounding-box'
- added more detail to terrain generation
- made post-processing juicier
- added cool textures
- revived old code completely and removed all scrap code
- fixed chunk queue offset miscalculation
- fixed windows support (2025-12-10: actually broke it later)
- fixed z-fighting between overlapped quads and lines
- added basic AABB collision
- added proper skybox and stars
- fixed memory leak from forgetting to zero chunk VAOs and VBOs after deleting
- fixed 'chunk_tab' shifting overhead from resetting all chunks when player
  chunk delta is too large, by skipping zeroing chunks when popping and only
  zeroing chunks when pushing to 'chunk_buf'
- added OpenGL extension: GL_ARB_bindless_texture
- added texturing per block face
- added more textures and assets
- added inventory slots and block selection
- optimized chunking in general quite hard
- improved readability and documentation
- fixed wrong indexing caused by my terrible idea to shift chunks only one axis
  per frame, instead prioritized shifting all required axes before allowing
  anything else to interact with chunks
- added zooming
- added smooth movement
- improved physics a lot
- added player overflow logic:
    - if player crosses 1 chunk boundary beyond world edge, they're teleported
      to 1 chunk boundary before opposite world edge
    - if player enters region of certain distance of chunks near world edge,
      their overflow flag for that axis is triggered, for future, very cool
      logic
- un-spaghettified a lot of code, notably:
    - function 'logic.c/player_state_update()', when handling player movement
      flags, now instead of checking 'if player is flying' with every other
      if-statement that needs it, everything is under one 'if player is
      flying' statement
    - in 'chunking.c', combined functions 'chunk_tab_shift()',
      'chunking_update()' and chain of 'chunk_queue_update()' calls into one
      function 'chunking_update()' (actually makes readability more difficult
      but since it's internal it's better to just call that one function in
      'main.c' and let it handle things related to chunking
- made build tool build engine separately into a dynamic shared library
- simplified build tool by removing some unnecessary commands

## [0.2.3-beta] 2025-10-16

#### changed
- added image loading with stb_image.h
- added UI parsing shaders
- fixed patchy chunk generation
- fixed player place block and break block
- switched from malloc to mmap for faster and more efficient memory management
- switched tables from stack to heap (beyond a certain render distance,
  nothing allocated, and just froze there)
- baked chunk order indices to a table on disk to avoid runtime re-calculation

## [0.2.2-beta] 2025-10-12

#### changed
- optimized chunk rendering:
    - added queues for processing chunks at a reasonable rate per frame
    - changed block data from 'u64' -> 'u32' to save memory, and sacrifice
      some performance by calculating position data at meshing time
    - removed render flags from invisible inside chunks
    - meshed each chunk and loaded only the blocks with faces into an array
      to send to the gpu
    - added 'vbo_len' member to struct 'Chunk' to determine draw-call length
      (major performance gain)
    - changed some loop iteration to linear pointer iteration
- added silly fog
- better chunk rendering:
    - added buffer that sorts chunks based on distance from player:
        - helped push dirty chunks to meshing queue based on distance
        - leveraged buffer advantage for depth sorting as well
        - leveraged buffer for breaking the draw loop short
- better chunk generation performance:
    - added chunk queue buffer to process dirty chunks:
        - added 'rate_chunk' to limit number of chunks processed per frame
        - added 'rate_block' to limit number of blocks processed per chunk

## [0.2.0-beta] 2025-10-05

#### changed
- added skybox colors for day/night cycle
- fixed menu buttons not disappearing after leaving menu (forgot to clear background)
- added windows support for building launcher and tests
- removed 'draw_text_centered()', added arguments 'alignX' and 'alignY' to 'draw_text()'
- added text alignment to left, center, right, top, center and bottom
- added window resize poll events
- fixed bug centering cursor to center of screen instead of center of viewport
- added texture alignment to left, center, right, top, center and bottom
- added functions kill_player() and respawn_player()
- changed chunk drawing into entire chunkBuf drawing
- added block texturing
- fixed player movement
- fixed player bounding box slidy
- fixed window close bugs
- fixed menu input events
- added <shift> + <F3> combination for special debug (e.g. draw bounding boxes)
- fixed bug mouse movement not registering with intended precision
- added secure malloc, free and zero memory
- added secure loading and unloading chunks
- added more definitions for world size and chunk size for more precision
- added get/set block data macros
- added player-position-relative chunk-loading
- added render-distance-based chunk loading
- added block_parse_limit optimization to limit block parsing to last non-air block in chunk block array
- added chunk_tab shifting to correct player targeting
- added world directory structure creation
- added basic terrain generation
- changed chunking system from 2d to 3d chunks (took me like 20 minutes)
    - removed block_parse_limit optimization, because 3d chunks
- added basic 3d renderer in opengl
    - added skybox colors for day/night cycle in renderer
- simplified build tool
- localized dependencies' headers and shared libraries
- changed project name "minecraft.c" -> "heaven-hell_continuum"
- added self-rebuild logic for build tool
- made dynamically-linked libraries local, still dynamic
- removed raylib
- improved engine directory handling (src/engine/dir.c)
- improved memory safety (src/engine/memory.c)
- improved platform abstraction:
    - (src/engine/platform_<platform>.c)
    - (src/engine/h/platform.h)
    - (src/platform_<platform>.c)
    - (src/h/platform.h)
- broke windows support, will fix in next version
- made asset-fetching independent from user's current working directory:
    - fetch '/proc/self/exe' on linux (the executed process' current directory)
- improved logging:
    - added log colors
    - added LOGTRACE for extremely verbose logging
- added font loading and font atlas baking
- added image reading/writing (stb_image_write.h)
- optimized and expanded input handling
- fixed gravity's framerate-dependence
- added easy motion
- added text newline wrapping
- added text alignment support for all 6 modes
- added anti-aliasing
- recovered chunk drawing and chunk generation
- added chunk gizmo
- added debug info for opengl version and other general info

#### security
- chunk rendering draws chunk boundary faces for the furthest chunks at chunk-shift direction
- chunk gizmo size is screen size dependent
- gizmo size is screen size dependent
- geometry shaders' precision errors show up sometimes in DEBUG_MORE mode (semi-transparent blocks)
- setting render distance to 0 segfaults (ofc, but I'm not gonna patch that)

## [0.1.4-alpha] 2025-04-08

#### changed
- added windows support for build tool
- created minecraft.c logo 'resources/logo/'
- added platform layer C files 'linux_minecraft.c' and 'windows_minecraft.c'
- compiled and ran on windows successfully
- added game ticking
- added day/night cycle
- added compiled release_build for windows

## [0.1.3] 2025-04-03

#### changed
- fixed segfault while placing or breaking blocks in non-allocated chunk area
- switched to C99 standard
- changed original resources to avoid copyright
- made build system more difficult to read but easier to use (not tested on windows)

## [0.1.2] 2025-04-01

#### changed
- can break and place blocks
- added menu navigation
- fixed breaking and placing blocks in other chunks than 'xy: 0, 0'
- fixed segfault while wandering into unloaded chunks (I returned 0 while I was supposed to return NULL...)
- fixed chunk states shifting by one block into a specific direction with each chunk in the positive direction and shift into the opposite direction with each chunk in the negative direction
    now I know why, I was doing 'at player target xyz', apparently I forgot to do 'at player target xyz % CHUNK_SIZE'.
    I abandoned this project for over 3 months because I couldn't figure out... somehow.
    so the chunk states weren't shifting by one block, they were shifting by a familiar value, if I printed the index number I was targeting I would have gotten somewhere maybe, but doesn't matter, I fixed it
- created instance directory structure
- created info/ directory to populate assets and array info
- wrote a proper logger
- instance directory structure creation successful
- added game launcher
- changed build system from Bash to C
- made 'defines.h' a local file

## [0.1.1] 2025-03-27

#### changed
- added many button names for menus and containers enum
- added all menu names enum
- added all container names enum
- implemented more menus (just 1 more, now I have title screen and game menu working well, next I'll do Options)
- got title screen working fine
- organized game flow a little better
- clicking 'Singleplayer' loads the world
- clicking 'Save and Quit to Title' goes back to title screen, but doesn't save, just keeps the game state saved for the session
- fixed fullscreen (it's actually borderless windowed mode)
- made the codebase a lot more readable
- added delta time

## [0.1.0] 2025-03-24

**first version, as I have started this project long before I version-controlled it with git**

#### features
- basic gui functionality
- centering text vertically and horizontally
- basic controls:
    - player movement: sprinting, crouching and jumping
    - build, break, look around
    - 5 camera modes:
        - 1st person
        - 3rd person: back
        - 3rd person: front
        - cinematic (anchors to random blocks and targets player)
        - spectator (like the original, but without dragging the player character along)
    - open inventory gui
    - switch active inventory slot
    - show/hide hud
    - show/hide debug info (F3)
- pause screen, back to game and quit game
- minecraft instance directory creation or opening if exists (instance name = argv 1)
- basic chunking, rigid, buggy, but there.
- basic debugger interface, doesn't do anything, just pops up and shows bounding boxes
- my favorite: segfaulting while wandering into unloaded chunks
- my 2nd favorite: chunk states shift by one block into a specific direction with each chunk in the positive direction and shift into the opposite direction with each chunk in the negative direction, don't know why, I've never encountered such goofy behavior and I'm stuck here
