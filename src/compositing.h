#ifndef COMPOSITING_H
#define COMPOSITING_H

#include "engine.h"

typedef struct {
    char *name;
    char **inputs;
    size_t input_count;
} CompNode;

typedef struct {
    CompNode *nodes;
    size_t node_count;
} CompGraph;

EngineStatus comp_graph_add_node(CompGraph *graph, const char *name, const char **inputs, size_t input_count);
void comp_graph_free(CompGraph *graph);

#endif
