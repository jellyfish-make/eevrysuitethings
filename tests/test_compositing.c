#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "compositing.h"

static void write_test_image(const char *path)
{
    FILE *file = fopen(path, "wb");
    uint8_t data[12];

    assert(file != NULL);
    memset(data, 7, sizeof(data));
    assert(fwrite(data, 1, sizeof(data), file) == sizeof(data));
    assert(fclose(file) == 0);
}

int main(void)
{
    CompGraph graph = {0};
    const char *merge_inputs[] = {"image"};
    const char *invalid_inputs[] = {NULL};
    const char *image_path = "build/test-comp-image.yuv";

    remove(image_path);
    write_test_image(image_path);

    assert(comp_graph_add_image_node(&graph, "image", image_path, 4, 2) == ENGINE_OK);
    assert(graph.node_count == 1);
    assert(graph.nodes[0].image != NULL);
    assert(graph.nodes[0].image->width == 4);
    assert(graph.nodes[0].image->height == 2);
    assert(graph.nodes[0].image->frame_size == 12);
    assert(graph.nodes[0].image->data[0] == 7);

    assert(comp_graph_add_node(&graph, "merge", merge_inputs, 1) == ENGINE_OK);
    assert(graph.node_count == 2);
    assert(strcmp(graph.nodes[1].name, "merge") == 0);
    assert(graph.nodes[1].input_count == 1);
    assert(strcmp(graph.nodes[1].inputs[0], "image") == 0);

    assert(comp_graph_add_node(&graph, "merge", NULL, 0) == ENGINE_INVALID_ARGUMENT);
    assert(comp_graph_add_node(&graph, "", NULL, 0) == ENGINE_INVALID_ARGUMENT);
    assert(comp_graph_add_node(&graph, "bad", invalid_inputs, 1) == ENGINE_INVALID_ARGUMENT);
    assert(comp_graph_add_node(&graph, "bad2", NULL, 1) == ENGINE_INVALID_ARGUMENT);
    assert(comp_graph_add_image_node(&graph, "image", image_path, 4, 2) == ENGINE_INVALID_ARGUMENT);
    assert(comp_graph_add_image_node(&graph, "missing", "build/no-such-image.yuv", 4, 2) == ENGINE_IO);
    assert(graph.node_count == 2);

    comp_graph_free(&graph);
    assert(graph.nodes == NULL);
    assert(graph.node_count == 0);
    remove(image_path);
    return 0;
}
