#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "engine.h"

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

static EngineStatus read_sequence(const char *path, uint32_t width, uint32_t height, YuvSequence *sequence)
{
    FILE *file;
    long length;
    size_t frame_size;
    size_t data_size;
    size_t frame_count;
    uint8_t *data;
    EngineStatus status;

    if (sequence == NULL || sequence->data != NULL) {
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
    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return ENGINE_IO;
    }
    length = ftell(file);
    if (length < 0) {
        fclose(file);
        return ENGINE_IO;
    }
    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return ENGINE_IO;
    }
    data_size = (size_t)length;
    if (data_size == 0 || data_size % frame_size != 0) {
        fclose(file);
        return ENGINE_FORMAT;
    }
    frame_count = data_size / frame_size;
    data = malloc(data_size);
    if (data == NULL) {
        fclose(file);
        return ENGINE_NO_MEMORY;
    }
    if (fread(data, 1, data_size, file) != data_size) {
        free(data);
        fclose(file);
        return ENGINE_IO;
    }
    if (fclose(file) != 0) {
        free(data);
        return ENGINE_IO;
    }
    sequence->width = width;
    sequence->height = height;
    sequence->frame_size = frame_size;
    sequence->frame_count = frame_count;
    sequence->data = data;
    return ENGINE_OK;
}

static EngineStatus write_sequence(const char *path, const YuvSequence *sequence)
{
    FILE *file;
    size_t data_size;

    if (sequence == NULL || sequence->data == NULL || sequence->frame_size == 0) {
        return ENGINE_INVALID_ARGUMENT;
    }
    if (sequence->frame_count > SIZE_MAX / sequence->frame_size) {
        return ENGINE_OVERFLOW;
    }
    data_size = sequence->frame_size * sequence->frame_count;
    file = fopen(path, "wb");
    if (file == NULL) {
        return ENGINE_IO;
    }
    if (fwrite(sequence->data, 1, data_size, file) != data_size) {
        fclose(file);
        return ENGINE_IO;
    }
    if (fclose(file) != 0) {
        return ENGINE_IO;
    }
    return ENGINE_OK;
}

static int cut_command(int argc, char **argv)
{
    YuvSequence source = {0};
    YuvSequence destination = {0};
    uint32_t width;
    uint32_t height;
    size_t start;
    size_t count;
    EngineStatus status;
    int result = 1;

    if (argc != 8 || !parse_u32(argv[4], &width) || !parse_u32(argv[5], &height)
        || !parse_size(argv[6], &start) || !parse_size(argv[7], &count) || count == 0) {
        print_usage();
        return 2;
    }
    status = read_sequence(argv[2], width, height, &source);
    if (status == ENGINE_OK) {
        status = yuv_sequence_cut(&source, start, count, &destination);
    }
    if (status == ENGINE_OK) {
        status = write_sequence(argv[3], &destination);
    }
    if (status == ENGINE_OK) {
        result = 0;
    } else {
        fprintf(stderr, "engine: cut failed with status %d\n", (int)status);
    }
    yuv_sequence_free(&source);
    yuv_sequence_free(&destination);
    return result;
}

static int concat_command(int argc, char **argv)
{
    YuvSequence first = {0};
    YuvSequence second = {0};
    YuvSequence destination = {0};
    uint32_t width;
    uint32_t height;
    EngineStatus status;
    int result = 1;

    if (argc != 7 || !parse_u32(argv[5], &width) || !parse_u32(argv[6], &height)) {
        print_usage();
        return 2;
    }
    status = read_sequence(argv[2], width, height, &first);
    if (status == ENGINE_OK) {
        status = read_sequence(argv[3], width, height, &second);
    }
    if (status == ENGINE_OK) {
        status = yuv_sequence_concat(&first, &second, &destination);
    }
    if (status == ENGINE_OK) {
        status = write_sequence(argv[4], &destination);
    }
    if (status == ENGINE_OK) {
        result = 0;
    } else {
        fprintf(stderr, "engine: concat failed with status %d\n", (int)status);
    }
    yuv_sequence_free(&first);
    yuv_sequence_free(&second);
    yuv_sequence_free(&destination);
    return result;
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
