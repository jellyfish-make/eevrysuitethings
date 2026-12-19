#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sequence_io.h"

static void write_frames(const char *path, uint32_t width, uint32_t height, size_t frame_count, uint8_t value)
{
    FILE *file;
    size_t frame_size;
    size_t frame;
    uint8_t *buffer;

    assert(yuv_frame_size(width, height, &frame_size) == ENGINE_OK);
    file = fopen(path, "wb");
    assert(file != NULL);
    buffer = malloc(frame_size);
    assert(buffer != NULL);
    for (frame = 0; frame < frame_count; ++frame) {
        memset(buffer, value + frame, frame_size);
        assert(fwrite(buffer, 1, frame_size, file) == frame_size);
    }
    free(buffer);
    assert(fclose(file) == 0);
}

static void assert_file_size(const char *path, size_t expected_size)
{
    FILE *file = fopen(path, "rb");
    long length;

    assert(file != NULL);
    assert(fseek(file, 0, SEEK_END) == 0);
    length = ftell(file);
    assert(length >= 0);
    assert((size_t)length == expected_size);
    assert(fclose(file) == 0);
}

static void assert_file_frame(const char *path, size_t frame_size, size_t frame_index, uint8_t value)
{
    FILE *file = fopen(path, "rb");
    uint8_t *buffer;
    size_t index;

    assert(file != NULL);
    buffer = malloc(frame_size);
    assert(buffer != NULL);
    assert(fseek(file, (long)(frame_index * frame_size), SEEK_SET) == 0);
    assert(fread(buffer, 1, frame_size, file) == frame_size);
    for (index = 0; index < frame_size; ++index) {
        assert(buffer[index] == value);
    }
    free(buffer);
    assert(fclose(file) == 0);
}

int main(void)
{
    const char *source = "build/io-source.yuv";
    const char *cut = "build/io-cut.yuv";
    const char *invalid = "build/io-invalid.yuv";
    const char *first = "build/io-first.yuv";
    const char *second = "build/io-second.yuv";
    const char *joined = "build/io-joined.yuv";
    size_t frame_size;
    FILE *file;

    remove(source);
    remove(cut);
    remove(invalid);
    remove(first);
    remove(second);
    remove(joined);
    assert(yuv_frame_size(4, 2, &frame_size) == ENGINE_OK);

    write_frames(source, 4, 2, 4, 10);
    assert(yuv_file_cut(source, cut, 4, 2, 1, 2) == ENGINE_OK);
    assert_file_size(cut, 2 * frame_size);
    assert_file_frame(cut, frame_size, 0, 11);
    assert_file_frame(cut, frame_size, 1, 12);
    assert(yuv_file_cut(source, invalid, 4, 2, 3, 2) == ENGINE_INVALID_ARGUMENT);
    file = fopen(invalid, "rb");
    assert(file == NULL);
    assert(yuv_file_cut(source, source, 4, 2, 0, 1) == ENGINE_INVALID_ARGUMENT);

    write_frames(first, 4, 2, 2, 20);
    write_frames(second, 4, 2, 1, 30);
    assert(yuv_file_concat(first, second, joined, 4, 2) == ENGINE_OK);
    assert_file_size(joined, 3 * frame_size);
    assert_file_frame(joined, frame_size, 0, 20);
    assert_file_frame(joined, frame_size, 1, 21);
    assert_file_frame(joined, frame_size, 2, 30);
    assert(yuv_file_concat(first, second, first, 4, 2) == ENGINE_INVALID_ARGUMENT);
    assert_file_size(first, 2 * frame_size);

    remove(source);
    remove(cut);
    remove(invalid);
    remove(first);
    remove(second);
    remove(joined);
    return 0;
}
