#include "deps/fossil/common/types.h"

#include "deps/fossil/ui/ui_element.h"

#include "../chunking/chunking_internal.h"
#include "../settings/settings.h"

#include "../h/main.h"

#include "gui.h"

#include <stdio.h>

#define GRAPH_PANEL_TINT 0x00000030
#define GRAPH_BUF_LEN 128
#define GRAPH_REFRESH_RATE 30
#define GRAPH_WIDTH GRAPH_BUF_LEN
#define GRAPH_HEIGHT (GRAPH_BUF_LEN / 3)
#define GRAPH_GAP 1

enum graph_index
{
    GRAPH_FPS,
    GRAPH_CHUNK_SCHEDULER_COUNT,
    GRAPH_CHUNK_SCHEDULER_PRIORITY,
    GRAPH_COUNT
}; /* graph_index */

b8 graphs_initialized = FALSE;

fsl_ui_element container = {0};
fsl_ui_element rectangle[GRAPH_COUNT] = {0};
fsl_ui_element graph[GRAPH_COUNT] = {0};

void gui_graphs_init(void)
{
    u32 i = 0;
    v2i32 container_size = {0};
    container_size.x = GRAPH_WIDTH;
    container_size.y = GRAPH_HEIGHT * GRAPH_COUNT + GRAPH_GAP * (GRAPH_COUNT - 1);

    fsl_ui_element_init(&container, FSL_UI_ELEMENT_TYPE_CONTAINER);
    fsl_ui_element_position_set(&container, render->size.x, 0, 0, 0, -GRAPH_GAP, GRAPH_GAP);
    fsl_ui_element_size_set(&container, 0, 0, container_size.x, container_size.y);
    fsl_ui_element_scale_set(&container, settings.gui_scale, settings.gui_scale);
    fsl_ui_element_alignment_set(&container, 1, -1);

    for (; i < GRAPH_COUNT; ++i)
    {
        fsl_ui_element_init(&rectangle[i], FSL_UI_ELEMENT_TYPE_RECTANGLE);
        fsl_ui_element_flags_add(&rectangle[i], FSL_FLAG_UI_EXPAND_X);
        fsl_ui_element_position_set(&rectangle[i], 0, 0, 0, 0, 0, GRAPH_GAP * i);
        fsl_ui_element_size_set(&rectangle[i], 0, 0, 0, GRAPH_HEIGHT);
        fsl_ui_element_scale_set(&rectangle[i], settings.gui_scale, settings.gui_scale);
        fsl_ui_element_alignment_set(&rectangle[i], -1, -1 - (i * 2));
        fsl_ui_element_tint_hex_set(&rectangle[i], GRAPH_PANEL_TINT);
        fsl_ui_element_attach(&container, &rectangle[i]);

        fsl_ui_element_init(&graph[i], FSL_UI_ELEMENT_TYPE_GRAPH);
        fsl_ui_element_flags_add(&graph[i], FSL_FLAG_UI_EXPAND_X | FSL_FLAG_UI_EXPAND_Y);
        fsl_ui_element_scale_set(&graph[i], settings.gui_scale, settings.gui_scale);
        fsl_ui_element_graph_init(&graph[i], GRAPH_BUF_LEN, GRAPH_REFRESH_RATE);
        fsl_ui_element_attach(&rectangle[i], &graph[i]);
    }

    fsl_ui_element_graph_range_set(&graph[GRAPH_FPS], 0.0f, 1000.0f);
    fsl_ui_element_tint_hex_set(&graph[GRAPH_FPS], 0x6fff3fa0);
    fsl_ui_element_tint_hex_set(&graph[GRAPH_CHUNK_SCHEDULER_COUNT], 0xff6f3fa0);
    fsl_ui_element_tint_hex_set(&graph[GRAPH_CHUNK_SCHEDULER_PRIORITY], 0x3f6fffa0);

    graphs_initialized = TRUE;
}

void gui_graphs_bake(void)
{
    u32 i = 0;

    if (!graphs_initialized)
        return;

    fsl_ui_element_position_set(&container, render->size.x, 0, 0, 0, -GRAPH_GAP, GRAPH_GAP);
    fsl_ui_element_bake(&container);

    fsl_ui_element_graph_range_set(&graph[GRAPH_CHUNK_SCHEDULER_COUNT], 0.0f,
            (f32)chunk_order.chunks_max);
    fsl_ui_element_graph_range_set(&graph[GRAPH_CHUNK_SCHEDULER_PRIORITY], 0.0f,
            (f32)chunk_sched.buckets_max);

    fsl_ui_element_scale_set(&container, settings.gui_scale, settings.gui_scale);
    for (; i < GRAPH_COUNT; ++i)
    {
        fsl_ui_element_scale_set(&rectangle[i], settings.gui_scale, settings.gui_scale);
        fsl_ui_element_scale_set(&graph[i], settings.gui_scale, settings.gui_scale);

        fsl_ui_element_graph_reset(&graph[i]);
        fsl_ui_element_bake(&rectangle[i]);
        fsl_ui_element_bake(&graph[i]);
    }
}

void gui_graphs_draw(void)
{
    u32 i = 0;

    if (!graphs_initialized)
        return;

    fsl_ui_element_position_set(&container, render->size.x, 0, 0, 0, -GRAPH_GAP, GRAPH_GAP);

    fsl_ui_element_graph_push(&graph[GRAPH_FPS], 1.0f / render->time_delta_f);
    fsl_ui_element_graph_push(&graph[GRAPH_CHUNK_SCHEDULER_COUNT], chunk_sched.count);
    fsl_ui_element_graph_push(&graph[GRAPH_CHUNK_SCHEDULER_PRIORITY], chunk_sched.priority);

    fsl_ui_element_draw(&container);
    for (i = 0; i < GRAPH_COUNT; ++i)
        fsl_ui_element_draw(&rectangle[i]);
    for (i = 0; i < GRAPH_COUNT; ++i)
        fsl_ui_element_draw(&graph[i]);
}
