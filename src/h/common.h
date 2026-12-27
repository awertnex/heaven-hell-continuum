#ifndef HHC_COMMON_H
#define HHC_COMMON_H

/* ---- defaults ------------------------------------------------------------ */

#define SET_MARGIN                      10
#define SET_CAMERA_DISTANCE_MAX         4.0f
#define SET_DAY_TICKS_MAX               24000
#define SET_RENDER_DISTANCE_DEFAULT     6
#define SET_RENDER_DISTANCE_MIN         1
#define SET_RENDER_DISTANCE_MAX         32
#define SET_FOV_DEFAULT                 70
#define SET_FOV_MIN                     30
#define SET_FOV_MAX                     160
#define SET_MOUSE_SENSITIVITY_RATE      0.004f
#define SET_MOUSE_SENSITIVITY_DEFAULT   100
#define SET_MOUSE_SENSITIVITY_MIN       10
#define SET_MOUSE_SENSITIVITY_MAX       200
#define SET_GUI_SCALE_0                 0.0f /* TODO: auto gui scale */
#define SET_GUI_SCALE_1                 1.0f
#define SET_GUI_SCALE_2                 2.0f
#define SET_GUI_SCALE_3                 3.0f
#define SET_GUI_SCALE_4                 4.0f
#define SET_GUI_SCALE_DEFAULT           SET_GUI_SCALE_2
#define SET_LERP_SPEED_DEFAULT          25.0f
#define SET_LERP_SPEED_FOV_MODE         16.0f
#define SET_LERP_SPEED_TIME_DELTA       14.0f
#define SET_COLLISION_CAPSULE_PADDING   1.0f
#define SET_TEXT_REFRESH_INTERVAL       6 /* unit: fps */
#define SET_CONSOLE_SCROLL_SPEED        4

#define COLOR_TEXT_DEFAULT      FSL_DIAGNOSTIC_COLOR_DEBUG
#define COLOR_TEXT_BRIGHT       FSL_DIAGNOSTIC_COLOR_DEFAULT
#define COLOR_TEXT_MOSS         0x6f9f3fff
#define COLOR_TEXT_RADIOACTIVE  0x3f9f3fff
#define COLOR_TEXT_ENABLED      0xa1cc6bff
#define COLOR_TEXT_ECONOMIC     0xdfdf00ff
#define COLOR_DIAGNOSTIC_NONE   0x995429ff
#define COLOR_DIAGNOSTIC_ERROR  0xec6051ff
#define COLOR_DIAGNOSTIC_INFO   0x3f6f9fff

/* ---- shader bindings ----------------------------------------------------- */

#define SHADER_BUFFER_BINDING_SSBO_TEXTURE_INDICES (0 + FSL_SHADER_BUFFER_BINDING_COUNT)
#define SHADER_BUFFER_BINDING_SSBO_TEXTURE_HANDLES (1 + FSL_SHADER_BUFFER_BINDING_COUNT)

/* ---- strings ------------------------------------------------------------- */

#define GAME_DIR_NAME_ASSETS        "assets/"
#define GAME_DIR_NAME_AUDIO         "assets/audio/"
#define GAME_DIR_NAME_FONTS         "assets/fonts/"
#define GAME_DIR_NAME_MODELS        "assets/models/"
#define GAME_DIR_NAME_SHADERS       "assets/shaders/"
#define GAME_DIR_NAME_TEXTURES      "assets/textures/"
#define GAME_DIR_NAME_BLOCKS        "assets/textures/blocks/"
#define GAME_DIR_NAME_ENTITIES      "assets/textures/entities/"
#define GAME_DIR_NAME_ENV           "assets/textures/env/"
#define GAME_DIR_NAME_GUI           "assets/textures/gui/"
#define GAME_DIR_NAME_ITEMS         "assets/textures/items/"
#define GAME_DIR_NAME_LOGO          "assets/textures/logo/"
#define GAME_DIR_NAME_CONFIG        "config/"
#define GAME_DIR_NAME_SCREENSHOTS   "screenshots/"
#define GAME_DIR_NAME_TEXT          "text/"
#define GAME_DIR_NAME_WORLDS        "worlds/"

#define GAME_DIR_WORLD_NAME_CHUNKS      "chunks/"
#define GAME_DIR_WORLD_NAME_ENTITIES    "entities/"
#define GAME_DIR_WORLD_NAME_PLAYERS     "entities/players/"

/* ---- file names ---------------------------------------------------------- */

#define GAME_FILE_NAME_SETTINGS         "settings.conf"
#define GAME_FILE_NAME_WORLD_STATE      "world_state.bin"

/* ---- name formats -------------------------------------------------------- */

#define FORMAT_DIR_NAME_HHCC_REGION "%d.%d.%d"
#define FORMAT_FILE_NAME_HHCC "%d.%d.%d.hhcr"

enum mesh
{
    MESH_CUBE_OF_HAPPINESS,
    MESH_GIZMO_AXIS,
    MESH_COUNT
}; /* mesh */

enum fbo
{
    FBO_WORLD,
    FBO_WORLD_MSAA,
    FBO_HUD,
    FBO_POST_PROCESSING,
    FBO_COUNT
}; /* fbo */

enum font
{
    FONT_REG,
    FONT_REG_BOLD,
    FONT_MONO,
    FONT_MONO_BOLD,
    FONT_COUNT
}; /* font */

enum shader
{
    SHADER_SKYBOX,
    SHADER_GIZMO_AXIS,
    SHADER_GIZMO_CHUNK,
    SHADER_POST_PROCESSING,
    SHADER_VOXEL,
    SHADER_SCREEN_SPACE_AMBIENT_OCCLUSION,
    SHADER_BOUNDING_BOX,
    SHADER_COUNT
}; /* shader */

enum texture
{
    TEXTURE_SKYBOX_VAL,
    TEXTURE_SKYBOX_HORIZON,
    TEXTURE_SKYBOX_STARS,
    TEXTURE_SUN,
    TEXTURE_MOON,
    TEXTURE_BUTTON,
    TEXTURE_CROSSHAIR,
    TEXTURE_HOTBAR,
    TEXTURE_CONTAINER_INVENTORY_SURVIVAL,
    TEXTURE_COUNT
}; /* texture */

enum texture_block
{
    TEXTURE_BLOCK_GRASS_SIDE,
    TEXTURE_BLOCK_GRASS_TOP,
    TEXTURE_BLOCK_DIRT,
    TEXTURE_BLOCK_DIRTUP,
    TEXTURE_BLOCK_STONE,
    TEXTURE_BLOCK_SAND,
    TEXTURE_BLOCK_GLASS,
    TEXTURE_BLOCK_WOOD_BIRCH_LOG_SIDE,
    TEXTURE_BLOCK_WOOD_BIRCH_LOG_TOP,
    TEXTURE_BLOCK_WOOD_BIRCH_PLANKS,
    TEXTURE_BLOCK_WOOD_CHERRY_LOG_SIDE,
    TEXTURE_BLOCK_WOOD_CHERRY_LOG_TOP,
    TEXTURE_BLOCK_WOOD_CHERRY_PLANKS,
    TEXTURE_BLOCK_WOOD_OAK_LOG_SIDE,
    TEXTURE_BLOCK_WOOD_OAK_LOG_TOP,
    TEXTURE_BLOCK_WOOD_OAK_PLANKS,
    TEXTURE_BLOCK_BLOOD,
    TEXTURE_BLOCK_COUNT
}; /* texture_block */

#endif /* HHC_COMMON_H */
