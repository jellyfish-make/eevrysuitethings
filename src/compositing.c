#include "compositing.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *copy_string(const char *text)
{
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);

    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

static int node_name_exists(const CompGraph *graph, const char *name)
{
    size_t index;

    for (index = 0; index < graph->node_count; ++index) {
        if (strcmp(graph->nodes[index].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

EngineStatus comp_graph_add_node(CompGraph *graph, const char *name, const char **inputs, size_t input_count)
{
    CompNode node = {0};
    CompNode *nodes;
    size_t index;
    EngineStatus status = ENGINE_OK;

    if (graph == NULL || name == NULL || name[0] == '\0' || node_name_exists(graph, name)) {
        return ENGINE_INVALID_ARGUMENT;
    }
    if (input_count > 0 && inputs == NULL) {
        return ENGINE_INVALID_ARGUMENT;
    }
    if (graph->node_count >= SIZE_MAX / sizeof(*graph->nodes)) {
        return ENGINE_OVERFLOW;
    }
    node.name = copy_string(name);
    if (node.name == NULL) {
        return ENGINE_NO_MEMORY;
    }
    if (input_count > 0) {
        if (input_count > SIZE_MAX / sizeof(*node.inputs)) {
            free(node.name);
            return ENGINE_OVERFLOW;
        }
        node.inputs = malloc(input_count * sizeof(*node.inputs));
        if (node.inputs == NULL) {
            free(node.name);
            return ENGINE_NO_MEMORY;
        }
        for (index = 0; index < input_count; ++index) {
            if (inputs[index] == NULL || inputs[index][0] == '\0') {
                status = ENGINE_INVALID_ARGUMENT;
                goto error;
            }
            node.inputs[index] = copy_string(inputs[index]);
            if (node.inputs[index] == NULL) {
                status = ENGINE_NO_MEMORY;
                goto error;
            }
            node.input_count++;
        }
    }
    nodes = realloc(graph->nodes, (graph->node_count + 1) * sizeof(*graph->nodes));
    if (nodes == NULL) {
        status = ENGINE_NO_MEMORY;
        goto error;
    }
    graph->nodes = nodes;
    graph->nodes[graph->node_count] = node;
    graph->node_count++;
    return ENGINE_OK;

error:
    for (index = 0; index < node.input_count; ++index) {
        free(node.inputs[index]);
    }
    free(node.inputs);
    free(node.name);
    return status;
}

static EngineStatus load_image(const char *path, uint32_t width, uint32_t height, CompImage *image)
{
    FILE *file;
    size_t frame_size;
    uint8_t *data;
    EngineStatus status;

    if (path == NULL || image == NULL) {
        return ENGINE_INVALID_ARGUMENT;
    }
    status = yuv_frame_size(width, height, &frame_size);
    if (status != ENGINE_OK) {
        return status;
    }
    file = fopen(path, "rb");
    if (file == NULL) {
        return ENGINE_IO;
    }
    data = malloc(frame_size);
    if (data == NULL) {
        fclose(file);
        return ENGINE_NO_MEMORY;
    }
    if (fread(data, 1, frame_size, file) != frame_size) {
        free(data);
        fclose(file);
        return ENGINE_FORMAT;
    }
    if (fclose(file) != 0) {
        free(data);
        return ENGINE_IO;
    }
    image->width = width;
    image->height = height;
    image->frame_size = frame_size;
    image->data = data;
    return ENGINE_OK;
}

EngineStatus comp_graph_add_image_node(CompGraph *graph, const char *name, const char *path, uint32_t width, uint32_t height)
{
    CompImage *image;
    EngineStatus status;

    if (graph == NULL || name == NULL || name[0] == '\0' || path == NULL) {
        return ENGINE_INVALID_ARGUMENT;
    }
    image = calloc(1, sizeof(*image));
    if (image == NULL) {
        return ENGINE_NO_MEMORY;
    }
    status = load_image(path, width, height, image);
    if (status != ENGINE_OK) {
        free(image);
        return status;
    }
    status = comp_graph_add_node(graph, name, NULL, 0);
    if (status != ENGINE_OK) {
        free(image->data);
        free(image);
        return status;
    }
    graph->nodes[graph->node_count - 1].image = image;
    return ENGINE_OK;
}

void comp_graph_free(CompGraph *graph)
{
    size_t node_index;
    size_t input_index;

    if (graph == NULL) {
        return;
    }
    for (node_index = 0; node_index < graph->node_count; ++node_index) {
        for (input_index = 0; input_index < graph->nodes[node_index].input_count; ++input_index) {
            free(graph->nodes[node_index].inputs[input_index]);
        }
        free(graph->nodes[node_index].inputs);
        if (graph->nodes[node_index].image != NULL) {
            free(graph->nodes[node_index].image->data);
            free(graph->nodes[node_index].image);
        }
        free(graph->nodes[node_index].name);
    }
    free(graph->nodes);
    graph->nodes = NULL;
    graph->node_count = 0;
}
