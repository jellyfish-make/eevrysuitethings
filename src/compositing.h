#ifndef COMPOSITING_H
#define COMPOSITING_H

#include "engine.h"

typedef struct {
    uint32_t width;
    uint32_t height;
    size_t frame_size;
    uint8_t *data;
} CompImage;

typedef struct {
    char *name;
    char **inputs;
    size_t input_count;
    CompImage *image;
} CompNode;

typedef struct {
    CompNode *nodes;
    size_t node_count;
} CompGraph;

EngineStatus comp_graph_add_node(CompGraph *graph, const char *name, const char **inputs, size_t input_count);
EngineStatus comp_graph_add_image_node(CompGraph *graph, const char *name, const char *path, uint32_t width, uint32_t height);
void comp_graph_free(CompGraph *graph);

#endif
