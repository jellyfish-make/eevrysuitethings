#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "compositing.h"
#include "engine.h"
#include "project.h"
#include "sequence_io.h"

static void print_usage(void)
{
    fprintf(stderr,
            "Usage:\n"
            "  engine cut INPUT OUTPUT WIDTH HEIGHT START COUNT\n"
            "  engine concat INPUT_A INPUT_B OUTPUT WIDTH HEIGHT\n"
            "  engine project-create OUTPUT WIDTH HEIGHT INPUT START COUNT\n"
            "  engine project-info PROJECT\n"
            "  engine comp-demo\n"
            "  engine comp-image-demo IMAGE WIDTH HEIGHT\n"
            "  engine version\n");
}

static int parse_u32(const char *text, uint32_t *value)
{
    char *end;
    unsigned long parsed;

    if (text[0] == '\0' || text[0] == '-') {
        return 0;
    }
    errno = 0;
    parsed = strtoul(text, &end, 10);
    if (errno != 0 || *end != '\0' || parsed == 0 || parsed > UINT32_MAX) {
        return 0;
    }
    *value = (uint32_t)parsed;
    return 1;
}

static int parse_size(const char *text, size_t *value)
{
    char *end;
    unsigned long long parsed;

    if (text[0] == '\0' || text[0] == '-') {
        return 0;
    }
    errno = 0;
    parsed = strtoull(text, &end, 10);
    if (errno != 0 || *end != '\0' || parsed > SIZE_MAX) {
        return 0;
    }
    *value = (size_t)parsed;
    return 1;
}

static int cut_command(int argc, char **argv)
{
    uint32_t width;
    uint32_t height;
    size_t start;
    size_t count;
    EngineStatus status;

    if (argc != 8 || !parse_u32(argv[4], &width) || !parse_u32(argv[5], &height)
        || !parse_size(argv[6], &start) || !parse_size(argv[7], &count) || count == 0) {
        print_usage();
        return 2;
    }
    status = yuv_file_cut(argv[2], argv[3], width, height, start, count);
    if (status != ENGINE_OK) {
        fprintf(stderr, "engine: cut failed with status %d\n", (int)status);
        return 1;
    }
    return 0;
}

static int concat_command(int argc, char **argv)
{
    uint32_t width;
    uint32_t height;
    EngineStatus status;

    if (argc != 7 || !parse_u32(argv[5], &width) || !parse_u32(argv[6], &height)) {
        print_usage();
        return 2;
    }
    status = yuv_file_concat(argv[2], argv[3], argv[4], width, height);
    if (status != ENGINE_OK) {
        fprintf(stderr, "engine: concat failed with status %d\n", (int)status);
        return 1;
    }
    return 0;
}

static int project_create_command(int argc, char **argv)
{
    YuvProject project = {0};
    uint32_t width;
    uint32_t height;
    size_t start;
    size_t count;
    EngineStatus status;

    if (argc != 8 || !parse_u32(argv[3], &width) || !parse_u32(argv[4], &height)
        || !parse_size(argv[6], &start) || !parse_size(argv[7], &count) || count == 0) {
        print_usage();
        return 2;
    }
    project.width = width;
    project.height = height;
    status = yuv_project_add_clip(&project, argv[5], start, count);
    if (status == ENGINE_OK) {
        status = yuv_project_write(argv[2], &project);
    }
    yuv_project_free(&project);
    if (status != ENGINE_OK) {
        fprintf(stderr, "engine: project-create failed with status %d\n", (int)status);
        return 1;
    }
    return 0;
}

static int project_info_command(int argc, char **argv)
{
    YuvProject project = {0};
    EngineStatus status;
    size_t index;

    if (argc != 3) {
        print_usage();
        return 2;
    }
    status = yuv_project_read(argv[2], &project);
    if (status != ENGINE_OK) {
        fprintf(stderr, "engine: project-info failed with status %d\n", (int)status);
        return 1;
    }
    printf("YUVPROJ 1\nwidth %lu\nheight %lu\n", (unsigned long)project.width, (unsigned long)project.height);
    for (index = 0; index < project.clip_count; ++index) {
        printf("clip %s %zu %zu\n", project.clips[index].path, project.clips[index].start_frame, project.clips[index].frame_count);
    }
    yuv_project_free(&project);
    return 0;
}

static int comp_demo_command(int argc, char **argv)
{
    CompGraph graph = {0};
    const char *merge_inputs[] = {"image"};
    EngineStatus status;
    size_t node_index;
    size_t input_index;

    (void)argv;
    if (argc != 2) {
        print_usage();
        return 2;
    }
    status = comp_graph_add_node(&graph, "image", NULL, 0);
    if (status == ENGINE_OK) {
        status = comp_graph_add_node(&graph, "merge", merge_inputs, 1);
    }
    if (status != ENGINE_OK) {
        fprintf(stderr, "engine: comp-demo failed with status %d\n", (int)status);
        comp_graph_free(&graph);
        return 1;
    }
    printf("CompGraph\n");
    for (node_index = 0; node_index < graph.node_count; ++node_index) {
        printf("node %s", graph.nodes[node_index].name);
        if (graph.nodes[node_index].input_count > 0) {
            printf(" inputs=");
            for (input_index = 0; input_index < graph.nodes[node_index].input_count; ++input_index) {
                printf("%s%s", input_index > 0 ? "," : "", graph.nodes[node_index].inputs[input_index]);
            }
        }
        printf("\n");
    }
    comp_graph_free(&graph);
    return 0;
}

static int comp_image_demo_command(int argc, char **argv)
{
    CompGraph graph = {0};
    uint32_t width;
    uint32_t height;
    EngineStatus status;

    if (argc != 5 || !parse_u32(argv[3], &width) || !parse_u32(argv[4], &height)) {
        print_usage();
        return 2;
    }
    status = comp_graph_add_image_node(&graph, "image", argv[2], width, height);
    if (status != ENGINE_OK) {
        fprintf(stderr, "engine: comp-image-demo failed with status %d\n", (int)status);
        comp_graph_free(&graph);
        return 1;
    }
    printf("CompGraph\nnode image %lux%lu frame=%zu\n",
           (unsigned long)graph.nodes[0].image->width,
           (unsigned long)graph.nodes[0].image->height,
           graph.nodes[0].image->frame_size);
    comp_graph_free(&graph);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "version") == 0) {
        printf("eevrysuitethings %s\n", engine_version());
        return 0;
    }
    if (argc >= 2 && strcmp(argv[1], "cut") == 0) {
        return cut_command(argc, argv);
    }
    if (argc >= 2 && strcmp(argv[1], "concat") == 0) {
        return concat_command(argc, argv);
    }
    if (argc >= 2 && strcmp(argv[1], "project-create") == 0) {
        return project_create_command(argc, argv);
    }
    if (argc >= 2 && strcmp(argv[1], "project-info") == 0) {
        return project_info_command(argc, argv);
    }
    if (argc >= 2 && strcmp(argv[1], "comp-demo") == 0) {
        return comp_demo_command(argc, argv);
    }
    if (argc >= 2 && strcmp(argv[1], "comp-image-demo") == 0) {
        return comp_image_demo_command(argc, argv);
    }
    print_usage();
    return 2;
}
