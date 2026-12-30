#ifndef HHC_INPUT_H
#define HHC_INPUT_H

#include "deps/fossil/input/input.h"

#include "container.h"
#include "player.h"

/* ---- movement ------------------------------------------------------------ */

extern struct fsl_key_bind bind_walk_forward;
extern struct fsl_key_bind bind_walk_backward;
extern struct fsl_key_bind bind_strafe_left;
extern struct fsl_key_bind bind_strafe_right;
extern struct fsl_key_bind bind_jump;
extern struct fsl_key_bind bind_sprint;
extern struct fsl_key_bind bind_sneak;

/* ---- gameplay ------------------------------------------------------------ */

extern struct fsl_key_bind bind_attack_or_destroy;
extern struct fsl_key_bind bind_build_or_use;
extern struct fsl_key_bind bind_sample_block;
/* extern struct fsl_key_bind bind_drop_item; */

/**
 *  @remark two arrays for number keys and numberpad keys.
 */
extern struct fsl_key_bind bind_hotbar[2][CONTAINER_ROW_MAX];

extern struct fsl_key_bind bind_inventory;

/* ---- misc ---------------------------------------------------------------- */

extern struct fsl_key_bind bind_pause;
extern struct fsl_key_bind bind_command_line;
extern struct fsl_key_bind bind_toggle_hud;
extern struct fsl_key_bind bind_take_screenshot;
extern struct fsl_key_bind bind_toggle_debug;
extern struct fsl_key_bind bind_toggle_cinematic_motion;
extern struct fsl_key_bind bind_toggle_perspective;
/* extern struct fsl_key_bind bind_toggle_fullscreen; */
extern struct fsl_key_bind bind_zoom;
extern struct fsl_key_bind bind_toggle_flashlight;

/* ---- debug --------------------------------------------------------------- */

/* TODO: navigate menus with arrow keys.
 */
/* extern struct fsl_key_bind bind_left; */
/* extern struct fsl_key_bind bind_right; */
/* extern struct fsl_key_bind bind_down; */
/* extern struct fsl_key_bind bind_up; */

extern struct fsl_key_bind bind_toggle_super_debug;

/**
 *  @brief setup all key binding values and rules.
 */
void input_init(void);

/**
 *  @brief update input from keyboard.
 *
 *  handle all key binds listed above and perform their logic on mostly
 *  `player->flag`.
 *
 *  @remark only updates player flags, no parameters are updated except for
 *  `player->input`.
 */
void input_update(struct player *player);

#endif /* HHC_INPUT_H */
