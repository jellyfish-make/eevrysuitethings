#include "engine.h"

#include <stdlib.h>
#include <string.h>

const char *engine_version(void)
{
    return "0.5.0-compositing-skeleton";
}

static int multiply_size(size_t first, size_t second, size_t *result)
{
    if (first != 0 && second > SIZE_MAX / first) {
        return 0;
    }
    *result = first * second;
    return 1;
}

EngineStatus yuv_frame_size(uint32_t width, uint32_t height, size_t *frame_size)
{
    size_t luma_size;
    size_t chroma_size;
    size_t total_size;

    if (frame_size == NULL || width == 0 || height == 0 || width % 2 != 0 || height % 2 != 0) {
        return ENGINE_INVALID_ARGUMENT;
    }
    if (!multiply_size((size_t)width, (size_t)height, &luma_size)) {
        return ENGINE_OVERFLOW;
    }
    if (!multiply_size((size_t)(width / 2), (size_t)(height / 2), &chroma_size)) {
        return ENGINE_OVERFLOW;
    }
    if (chroma_size > (SIZE_MAX - luma_size) / 2) {
        return ENGINE_OVERFLOW;
    }
    total_size = luma_size + 2 * chroma_size;
    *frame_size = total_size;
    return ENGINE_OK;
}

static int sequence_valid(const YuvSequence *sequence)
{
    size_t frame_size;

    if (sequence == NULL || sequence->data == NULL || sequence->frame_count == 0) {
        return 0;
    }
    if (yuv_frame_size(sequence->width, sequence->height, &frame_size) != ENGINE_OK) {
        return 0;
    }
    return frame_size == sequence->frame_size;
}

static EngineStatus allocate_sequence(uint32_t width, uint32_t height, size_t frame_count, YuvSequence *sequence)
{
    size_t frame_size;
    size_t data_size;
    uint8_t *data;
    EngineStatus status;

    if (sequence == NULL || sequence->data != NULL || frame_count == 0) {
        return ENGINE_INVALID_ARGUMENT;
    }
    status = yuv_frame_size(width, height, &frame_size);
    if (status != ENGINE_OK) {
        return status;
    }
    if (!multiply_size(frame_size, frame_count, &data_size)) {
        return ENGINE_OVERFLOW;
    }
    data = malloc(data_size);
    if (data == NULL) {
        return ENGINE_NO_MEMORY;
    }
    sequence->width = width;
    sequence->height = height;
    sequence->frame_size = frame_size;
    sequence->frame_count = frame_count;
    sequence->data = data;
    return ENGINE_OK;
}

EngineStatus yuv_sequence_cut(const YuvSequence *source, size_t start_frame, size_t frame_count, YuvSequence *destination)
{
    size_t block_size;
    EngineStatus status;

    if (!sequence_valid(source) || destination == NULL || destination->data != NULL || frame_count == 0) {
        return ENGINE_INVALID_ARGUMENT;
    }
    if (start_frame > source->frame_count || frame_count > source->frame_count - start_frame) {
        return ENGINE_INVALID_ARGUMENT;
    }
    status = allocate_sequence(source->width, source->height, frame_count, destination);
    if (status != ENGINE_OK) {
        return status;
    }
    if (!multiply_size(source->frame_size, frame_count, &block_size)) {
        yuv_sequence_free(destination);
        return ENGINE_OVERFLOW;
    }
    memcpy(destination->data, source->data + start_frame * source->frame_size, block_size);
    return ENGINE_OK;
}

EngineStatus yuv_sequence_concat(const YuvSequence *first, const YuvSequence *second, YuvSequence *destination)
{
    size_t total_frames;
    size_t first_size;
    size_t second_size;
    EngineStatus status;

    if (!sequence_valid(first) || !sequence_valid(second) || destination == NULL || destination->data != NULL) {
        return ENGINE_INVALID_ARGUMENT;
    }
    if (first->width != second->width || first->height != second->height || first->frame_size != second->frame_size) {
        return ENGINE_INVALID_ARGUMENT;
    }
    if (first->frame_count > SIZE_MAX - second->frame_count) {
        return ENGINE_OVERFLOW;
    }
    total_frames = first->frame_count + second->frame_count;
    status = allocate_sequence(first->width, first->height, total_frames, destination);
    if (status != ENGINE_OK) {
        return status;
    }
    if (!multiply_size(first->frame_size, first->frame_count, &first_size)
        || !multiply_size(second->frame_size, second->frame_count, &second_size)) {
        yuv_sequence_free(destination);
        return ENGINE_OVERFLOW;
    }
    memcpy(destination->data, first->data, first_size);
    memcpy(destination->data + first_size, second->data, second_size);
    return ENGINE_OK;
}

void yuv_sequence_free(YuvSequence *sequence)
{
    if (sequence == NULL) {
        return;
    }
    free(sequence->data);
    sequence->width = 0;
    sequence->height = 0;
    sequence->frame_size = 0;
    sequence->frame_count = 0;
    sequence->data = NULL;
}
