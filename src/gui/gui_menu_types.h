#ifndef HHC_GUI_MENU_TYPES_H
#define HHC_GUI_MENU_TYPES_H

#include "deps/fossil/common/types.h"

/**
 *  requirements for adding menu IDs:
 *      - menu ID enum entry.
 *      - gui_menus.c: write debug name in internal array.
 *      - gui_menus.c: add capabilities in internal array.
 *      - gui_menus.c: write menu level in internal array.
 *      - gui_menus.c: write parsing logic in function
 *        @ref gui_menu_open_request_respond().
 */
typedef enum hhc_menu_id
{
    MENU_ID_NONE,
    MENU_ID_TITLE,
    MENU_ID_SETTINGS,
    MENU_ID_PAUSE,
    MENU_ID_WORLD_LOAD,
    MENU_ID_INVENTORY,
    MENU_ID_COUNT
} hhc_menu_id;

typedef u32 hhc_gui_cursor_state;
enum gui_cursor_state_index
{
    STATE_GUI_CURSOR_ENABLED,
    STATE_GUI_CURSOR_DISABLED
}; /* gui_cursor_state_index */

#endif /* HHC_GUI_MENU_TYPES_H */
