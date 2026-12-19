#include "sequence_io.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static EngineStatus get_frame_count(FILE *file, size_t frame_size, size_t *frame_count)
{
    long length;
    size_t data_size;

    if (fseek(file, 0, SEEK_END) != 0) {
        return ENGINE_IO;
    }
    length = ftell(file);
    if (length < 0) {
        return ENGINE_IO;
    }
    if ((uintmax_t)length > (uintmax_t)SIZE_MAX) {
        return ENGINE_OVERFLOW;
    }
    data_size = (size_t)length;
    if (data_size == 0 || data_size % frame_size != 0) {
        return ENGINE_FORMAT;
    }
    *frame_count = data_size / frame_size;
    return ENGINE_OK;
}

static EngineStatus seek_frame(FILE *file, size_t frame_index, size_t frame_size)
{
    size_t offset;

    if (frame_index > SIZE_MAX / frame_size) {
        return ENGINE_OVERFLOW;
    }
    offset = frame_index * frame_size;
    if (offset > (size_t)LONG_MAX) {
        return ENGINE_OVERFLOW;
    }
    if (fseek(file, (long)offset, SEEK_SET) != 0) {
        return ENGINE_IO;
    }
    return ENGINE_OK;
}

static EngineStatus copy_frames(FILE *input, FILE *output, size_t frame_count, size_t frame_size)
{
    uint8_t *buffer;
    size_t frame;
    EngineStatus status = ENGINE_OK;

    if (frame_size == 0) {
        return ENGINE_INVALID_ARGUMENT;
    }
    buffer = malloc(frame_size);
    if (buffer == NULL) {
        return ENGINE_NO_MEMORY;
    }
    for (frame = 0; frame < frame_count; ++frame) {
        if (fread(buffer, 1, frame_size, input) != frame_size) {
            status = ENGINE_IO;
            break;
        }
        if (fwrite(buffer, 1, frame_size, output) != frame_size) {
            status = ENGINE_IO;
            break;
        }
    }
    free(buffer);
    return status;
}

EngineStatus yuv_file_cut(const char *input_path, const char *output_path, uint32_t width, uint32_t height, size_t start_frame, size_t frame_count)
{
    FILE *input = NULL;
    FILE *output = NULL;
    size_t frame_size;
    size_t available_frames;
    EngineStatus status;

    if (input_path == NULL || output_path == NULL || strcmp(input_path, output_path) == 0 || frame_count == 0) {
        return ENGINE_INVALID_ARGUMENT;
    }
    status = yuv_frame_size(width, height, &frame_size);
    if (status != ENGINE_OK) {
        return status;
    }
    input = fopen(input_path, "rb");
    if (input == NULL) {
        return ENGINE_IO;
    }
    status = get_frame_count(input, frame_size, &available_frames);
    if (status != ENGINE_OK) {
        goto cleanup;
    }
    if (start_frame > available_frames || frame_count > available_frames - start_frame) {
        status = ENGINE_INVALID_ARGUMENT;
        goto cleanup;
    }
    status = seek_frame(input, start_frame, frame_size);
    if (status != ENGINE_OK) {
        goto cleanup;
    }
    output = fopen(output_path, "wb");
    if (output == NULL) {
        status = ENGINE_IO;
        goto cleanup;
    }
    status = copy_frames(input, output, frame_count, frame_size);

cleanup:
    if (output != NULL && fclose(output) != 0 && status == ENGINE_OK) {
        status = ENGINE_IO;
    }
    if (input != NULL && fclose(input) != 0 && status == ENGINE_OK) {
        status = ENGINE_IO;
    }
    return status;
}

EngineStatus yuv_file_concat(const char *first_path, const char *second_path, const char *output_path, uint32_t width, uint32_t height)
{
    FILE *first = NULL;
    FILE *second = NULL;
    FILE *output = NULL;
    size_t frame_size;
    size_t first_frames;
    size_t second_frames;
    EngineStatus status;

    if (first_path == NULL || second_path == NULL || output_path == NULL
        || strcmp(output_path, first_path) == 0 || strcmp(output_path, second_path) == 0) {
        return ENGINE_INVALID_ARGUMENT;
    }
    status = yuv_frame_size(width, height, &frame_size);
    if (status != ENGINE_OK) {
        return status;
    }
    first = fopen(first_path, "rb");
    if (first == NULL) {
        return ENGINE_IO;
    }
    second = fopen(second_path, "rb");
    if (second == NULL) {
        status = ENGINE_IO;
        goto cleanup;
    }
    status = get_frame_count(first, frame_size, &first_frames);
    if (status != ENGINE_OK) {
        goto cleanup;
    }
    status = get_frame_count(second, frame_size, &second_frames);
    if (status != ENGINE_OK) {
        goto cleanup;
    }
    status = seek_frame(first, 0, frame_size);
    if (status != ENGINE_OK) {
        goto cleanup;
    }
    status = seek_frame(second, 0, frame_size);
    if (status != ENGINE_OK) {
        goto cleanup;
    }
    output = fopen(output_path, "wb");
    if (output == NULL) {
        status = ENGINE_IO;
        goto cleanup;
    }
    status = copy_frames(first, output, first_frames, frame_size);
    if (status == ENGINE_OK) {
        status = copy_frames(second, output, second_frames, frame_size);
    }

cleanup:
    if (output != NULL && fclose(output) != 0 && status == ENGINE_OK) {
        status = ENGINE_IO;
    }
    if (second != NULL && fclose(second) != 0 && status == ENGINE_OK) {
        status = ENGINE_IO;
    }
    if (first != NULL && fclose(first) != 0 && status == ENGINE_OK) {
        status = ENGINE_IO;
    }
    return status;
}
