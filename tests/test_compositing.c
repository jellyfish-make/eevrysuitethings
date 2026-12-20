#include <assert.h>
#include <string.h>

#include "compositing.h"

int main(void)
{
    CompGraph graph = {0};
    const char *merge_inputs[] = {"image"};
    const char *invalid_inputs[] = {NULL};

    assert(comp_graph_add_node(&graph, "image", NULL, 0) == ENGINE_OK);
    assert(comp_graph_add_node(&graph, "merge", merge_inputs, 1) == ENGINE_OK);
    assert(graph.node_count == 2);
    assert(strcmp(graph.nodes[0].name, "image") == 0);
    assert(graph.nodes[0].input_count == 0);
    assert(strcmp(graph.nodes[1].name, "merge") == 0);
    assert(graph.nodes[1].input_count == 1);
    assert(strcmp(graph.nodes[1].inputs[0], "image") == 0);

    assert(comp_graph_add_node(&graph, "merge", NULL, 0) == ENGINE_INVALID_ARGUMENT);
    assert(comp_graph_add_node(&graph, "", NULL, 0) == ENGINE_INVALID_ARGUMENT);
    assert(comp_graph_add_node(&graph, "bad", invalid_inputs, 1) == ENGINE_INVALID_ARGUMENT);
    assert(comp_graph_add_node(&graph, "bad2", NULL, 1) == ENGINE_INVALID_ARGUMENT);
    assert(graph.node_count == 2);

    comp_graph_free(&graph);
    assert(graph.nodes == NULL);
    assert(graph.node_count == 0);
    return 0;
}
