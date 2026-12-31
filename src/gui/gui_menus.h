#ifndef HHC_GUI_MENUS_H
#define HHC_GUI_MENUS_H

#include "deps/fossil/ui/ui_types.h"

#include "gui_menu_types.h"

#define FONT_SIZE_DEBUG_INFO 10
#define FONT_SIZE_MENU_SUB_TEXT 8
#define FONT_SIZE_HUD_TEXT 8
#define FONT_SIZE_GRAPH_TEXT 8

/* ---- section: definitions: menu capability flags ------------------------- */

/**
 *  menu can show cursor when opened.
 */
#define FLAG_MENU_USE_CURSOR		(1 << 0)

/**
 *  menu can show cursor when opened.
 */
#define FLAG_MENU_HIDE_CURSOR		(1 << 1)

/**
 *  menu can pause game when opened.
 */
#define FLAG_MENU_CAN_PAUSE		(1 << 2)

/**
 *  menu can stop mouse from moving player camera when opened.
 */
#define FLAG_MENU_USE_PLAYER_CAMERA	(1 << 3)

/**
 *  menu can respond to user input.
 */
#define FLAG_MENU_USE_INPUT		(1 << 4)

/* ---- section: signatures ------------------------------------------------- */

void gui_menus_init(void);

void ui_button_init(struct fsl_ui_element *element, struct fsl_ui_element *parent,
	fsl_ui_event_func click_func, void *data, b8 is_functional);

void ui_button_update(struct fsl_ui_element *element, i32 pos_x, i32 pos_y,
	i32 size_x, i32 size_y, f32 align_x, f32 align_y);

void ui_button_label_init(struct fsl_ui_element *element, struct fsl_ui_element *button,
	const char *string, f32 align_x, f32 align_y);

void gui_cursor_enable(void);
void gui_cursor_disable(void);
void gui_cursor_center(void);

void gui_menu_title_update(void);
void gui_menu_settings_update(void);
void gui_menu_pause_update(void);
void gui_menu_world_load_update(void);

void gui_menus_draw(void);

/**
 *  @brief set text of label in world menu to display world-loading status.
 */
void gui_menu_world_load_label_status_text_string_set(const char *string);

/* ---- section: signatures: menu state ------------------------------------- */

/**
 *  @brief get ID of currently open menu.
 *
 *  @return ID of currently open menu, 0 if none open.
 */
enum menu_id gui_menu_id_get(void);

/**
 *  @brief send a menu open request.
 *
 *  @param hard request to open a menu ignoring bypassing all conditions for
 *  the request.
 *
 *  @remark passing @ref MENU_ID_NONE pauses the game.
 */
void gui_request_menu_open(enum menu_id menu_index, b8 hard);

/**
 *  @brief process a menu open request.
 *
 *  @remark send request using function @ref gui_request_menu_open().
 */
void gui_menu_open_request_respond(void);

/**
 *  @brief print the internal menu stack to `stdout`.
 */
void gui_menu_stack_print(void);

#endif /* HHC_GUI_MENUS_H */
