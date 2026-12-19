#ifndef ENGINE_H
#define ENGINE_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    ENGINE_OK = 0,
    ENGINE_INVALID_ARGUMENT,
    ENGINE_OVERFLOW,
    ENGINE_NO_MEMORY,
    ENGINE_IO,
    ENGINE_FORMAT
} EngineStatus;

typedef struct {
    uint32_t width;
    uint32_t height;
    size_t frame_size;
    size_t frame_count;
    uint8_t *data;
} YuvSequence;

const char *engine_version(void);
EngineStatus yuv_frame_size(uint32_t width, uint32_t height, size_t *frame_size);
EngineStatus yuv_sequence_cut(const YuvSequence *source, size_t start_frame, size_t frame_count, YuvSequence *destination);
EngineStatus yuv_sequence_concat(const YuvSequence *first, const YuvSequence *second, YuvSequence *destination);
void yuv_sequence_free(YuvSequence *sequence);

#endif
