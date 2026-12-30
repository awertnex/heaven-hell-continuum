#include "deps/fossil/common/types.h"

#include "deps/fossil/string/string.h"
#include "deps/fossil/ui/ui_element.h"
#include "deps/fossil/ui/ui.h"

#include "../chunking/chunking_internal.h"
#include "../settings/settings.h"

#include "../h/common.h"
#include "../h/main.h"

#include "gui.h"
#include "gui_callbacks.h"
#include "gui_menus.h"

#define GRAPH_PANEL_TINT 0x00000030
#define GRAPH_BUF_LEN 200
#define GRAPH_REFRESH_RATE 30
#define GRAPH_WIDTH GRAPH_BUF_LEN
#define GRAPH_HEIGHT 50
#define GRAPH_GAP 1

enum graph {
	GRAPH_FPS,
	GRAPH_CHUNK_SCHEDULER_COUNT,
	GRAPH_CHUNK_SCHEDULER_PRIORITY,
	GRAPH_CHUNK_SCHEDULER_REQUESTS,
	GRAPH_COUNT
}; /* graph */

b8 graphs_initialized = FALSE;

u32 graph_tint[GRAPH_COUNT] = {
	0x6fff3fa0,
	0xff6f3fa0,
	0x3f6fffa0,
	0x6f6fffa0
};

struct fsl_ui_element container = {0};
struct fsl_ui_element rectangle[GRAPH_COUNT] = {0};
struct fsl_ui_element graph[GRAPH_COUNT] = {0};
struct fsl_ui_element label[GRAPH_COUNT] = {0};

u64 container_gen = 0;
u64 rectangle_gen[GRAPH_COUNT] = {0};
u64 graph_gen[GRAPH_COUNT] = {0};
u64 label_gen[GRAPH_COUNT] = {0};

void gui_graphs_init(void)
{
	u32 i = 0;
	v2i32 container_size = {0};
	container_size.x = GRAPH_WIDTH;
	container_size.y = GRAPH_HEIGHT * GRAPH_COUNT + GRAPH_GAP * (GRAPH_COUNT - 1);

	fsl_ui_element_init(&container, FSL_UI_ELEMENT_TYPE_CONTAINER);
	fsl_ui_element_position_set(&container, 0, 0, 0, 0, -GRAPH_GAP, GRAPH_GAP);
	fsl_ui_element_size_set(&container, 0, 0, container_size.x, container_size.y);
	fsl_ui_element_alignment_set(&container, 1.0f, 0.0f);
	fsl_ui_element_justification_set(&container, 1.0f, 0.0f);
	fsl_ui_element_bake_notify_callback_set(&container,
		gui_bake_notify_func, &container_gen, FALSE);
	fsl_ui_element_pre_bake_callback_set(&container, gui_pre_bake_func, &container_gen);

	for (; i < GRAPH_COUNT; ++i) {
		fsl_ui_element_init(&rectangle[i], FSL_UI_ELEMENT_TYPE_RECTANGLE);
		fsl_ui_element_flags_add(&rectangle[i], FSL_FLAG_UI_EXPAND_X);
		fsl_ui_element_position_set(&rectangle[i], 0, 0, 0, 0, 0, GRAPH_GAP * i);
		fsl_ui_element_size_set(&rectangle[i], 0, 0, 0, GRAPH_HEIGHT);
		fsl_ui_element_alignment_set(&rectangle[i], 0.0f, -(f32)i);
		fsl_ui_element_tint_hex_set(&rectangle[i], GRAPH_PANEL_TINT);
		fsl_ui_element_bake_notify_callback_set(&rectangle[i],
			gui_bake_notify_func, &rectangle_gen[i], FALSE);
		fsl_ui_element_pre_bake_callback_set(&rectangle[i],
			gui_pre_bake_func, &rectangle_gen[i]);
		fsl_ui_element_attach(&container, &rectangle[i]);

		fsl_ui_element_init(&graph[i], FSL_UI_ELEMENT_TYPE_GRAPH);
		fsl_ui_element_flags_add(&graph[i], FSL_FLAG_UI_EXPAND_X | FSL_FLAG_UI_EXPAND_Y);
		fsl_ui_element_tint_hex_set(&graph[i], graph_tint[i]);
		fsl_ui_element_graph_init(&graph[i], GRAPH_BUF_LEN, GRAPH_REFRESH_RATE);
		fsl_ui_element_bake_notify_callback_set(&graph[i],
			gui_bake_notify_func, &graph_gen[i], FALSE);
		fsl_ui_element_pre_bake_callback_set(&graph[i],
			gui_pre_bake_func, &graph_gen[i]);
		fsl_ui_element_attach(&rectangle[i], &graph[i]);

		fsl_ui_element_init(&label[i], FSL_UI_ELEMENT_TYPE_LABEL);
		fsl_ui_element_position_set(&label[i], 0, 0, 0, 0, GRAPH_GAP, GRAPH_GAP);
		fsl_ui_element_tint_hex_set(&label[i], graph_tint[i]);
		fsl_ui_element_text_font_set(&label[i], hhc_font_buf[FONT_MONO]);
		fsl_ui_element_text_font_size_set(&label[i], 0, FONT_SIZE_GRAPH_TEXT);
		fsl_ui_element_bake_notify_callback_set(&label[i],
			gui_bake_notify_func, &label_gen[i], FALSE);
		fsl_ui_element_pre_bake_callback_set(&label[i],
			gui_pre_bake_func, &label_gen[i]);
		fsl_ui_element_attach(&rectangle[i], &label[i]);
	}

	fsl_ui_element_graph_range_set(&graph[GRAPH_FPS], 0.0f, 1000.0f);
+	fsl_ui_element_flags_add(&graph[GRAPH_CHUNK_SCHEDULER_REQUESTS],
		FSL_FLAG_UI_GRAPH_NORMALIZE);

	graphs_initialized = TRUE;
}

void gui_graphs_bake(void)
{
	u32 i = 0;

	if (!graphs_initialized)
		return;

	fsl_ui_element_graph_range_set(&graph[GRAPH_CHUNK_SCHEDULER_COUNT],
		0.0f, (f32)chunk_order.chunks_max);
	fsl_ui_element_graph_range_set(&graph[GRAPH_CHUNK_SCHEDULER_PRIORITY],
		0.0f, (f32)chunk_sched.buckets_max);
	fsl_ui_element_graph_range_set(&graph[GRAPH_CHUNK_SCHEDULER_REQUESTS],
		0.0f, (f32)chunk_order.chunks_max);

	for (; i < GRAPH_COUNT; ++i)
		fsl_ui_element_graph_reset(&graph[i]);
}

void gui_graphs_draw(void)
{
	u32 i = 0;

	if (!graphs_initialized)
		return;

	fsl_ui_element_graph_push(&graph[GRAPH_FPS], 1.0f / render->time_delta_f);
	fsl_ui_element_graph_push(&graph[GRAPH_CHUNK_SCHEDULER_COUNT], chunk_sched.count);
	fsl_ui_element_graph_push(&graph[GRAPH_CHUNK_SCHEDULER_PRIORITY], chunk_sched.priority);
	fsl_ui_element_graph_push(&graph[GRAPH_CHUNK_SCHEDULER_REQUESTS], chunk_sched.requests);
	fsl_ui_element_text_string_set(&label[GRAPH_FPS],
		fsl_stringf("FPS: %u", settings.fps), NULL);
	fsl_ui_element_text_string_set(&label[GRAPH_CHUNK_SCHEDULER_COUNT],
		fsl_stringf("Sched Count:    %u", chunk_sched.count), NULL);
	fsl_ui_element_text_string_set(&label[GRAPH_CHUNK_SCHEDULER_PRIORITY],
		fsl_stringf("Sched Priority: %u", chunk_sched.priority), NULL);
	fsl_ui_element_text_string_set(&label[GRAPH_CHUNK_SCHEDULER_REQUESTS],
		fsl_stringf("Sched Requests: %u", chunk_sched.requests), NULL);

	fsl_ui_element_draw(&container);
	for (i = 0; i < GRAPH_COUNT; ++i)
		fsl_ui_element_draw(&rectangle[i]);
	for (i = 0; i < GRAPH_COUNT; ++i)
		fsl_ui_element_draw(&graph[i]);
	fsl_ui_start(FALSE);
	for (i = 0; i < GRAPH_COUNT; ++i)
		fsl_ui_element_draw(&label[i]);
}
