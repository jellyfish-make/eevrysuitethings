#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "engine.h"
#include "sequence_io.h"

static void print_usage(void)
{
    fprintf(stderr,
            "Usage:\n"
            "  engine cut INPUT OUTPUT WIDTH HEIGHT START COUNT\n"
            "  engine concat INPUT_A INPUT_B OUTPUT WIDTH HEIGHT\n"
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
    print_usage();
    return 2;
}
