#include "deps/fossil/common/feature_macros.h"
#include "deps/fossil/common/limits.h"

#include "deps/fossil/file_io/file_io.h"
#include "deps/fossil/memory/memory.h"

#include <stdio.h>

char allowed_chars[126] = {
	"          \n  \r                    \"         "
	",-  0123456789   =                                 _ "
	"abcdefghijklmnopqrstuvwxyz{ }"
};

enum config_token {
	CONFIG_TOKEN_MOUSE_SENSITIVITY,
	CONFIG_TOKEN_FOV,
	CONFIG_TOKEN_RENDER_DISTANCE,
	CONFIG_TOKEN_TARGET_FPS,
	CONFIG_TOKEN_COUNT
}; /* config_token */

char tokens[CONFIG_TOKEN_COUNT][FSL_ID_CAP] = {0};

void parse_config(void)
{
	char *file_contents = NULL;
	char string[FSL_ID_CAP] = {0};
	u32 i = 0;
	u64 file_len = fsl_file_contents_get("Heaven-Hell Continuum/config/settings.txt",
		(void*)&file_contents, TRUE);

	snprintf(tokens[CONFIG_TOKEN_MOUSE_SENSITIVITY], FSL_ID_CAP, "%s", "mouse_sensitivity");
	snprintf(tokens[CONFIG_TOKEN_FOV], FSL_ID_CAP, "%s", "fov");
	snprintf(tokens[CONFIG_TOKEN_RENDER_DISTANCE], FSL_ID_CAP, "%s", "render_distance");
	snprintf(tokens[CONFIG_TOKEN_TARGET_FPS], FSL_ID_CAP, "%s", "target_fps");

	if (!file_contents)
		return;

	while (i++ < file_len && file_contents[i] < 127 &&
		file_contents[i] == accepted_chars[file_contents[i]]) {
	}

	if (file_len)
		fsl_mem_free((void*)&file_contents, file_len, "parse_config().file_contents");
}
