#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "engine.h"

static YuvSequence make_sequence(uint32_t width, uint32_t height, size_t frame_count, uint8_t value)
{
    YuvSequence sequence = {0};
    size_t frame;

    assert(yuv_frame_size(width, height, &sequence.frame_size) == ENGINE_OK);
    sequence.width = width;
    sequence.height = height;
    sequence.frame_count = frame_count;
    sequence.data = malloc(sequence.frame_size * sequence.frame_count);
    assert(sequence.data != NULL);
    for (frame = 0; frame < frame_count; ++frame) {
        memset(sequence.data + frame * sequence.frame_size, value + frame, sequence.frame_size);
    }
    return sequence;
}

static void assert_frame_value(const YuvSequence *sequence, size_t frame, uint8_t value)
{
    size_t index;

    for (index = 0; index < sequence->frame_size; ++index) {
        assert(sequence->data[frame * sequence->frame_size + index] == value);
    }
}

int main(void)
{
    YuvSequence source;
    YuvSequence cut = {0};
    YuvSequence first;
    YuvSequence second;
    YuvSequence joined = {0};
    YuvSequence other;
    YuvSequence invalid = {0};
    YuvSequence mismatch = {0};
    size_t frame_size;

    assert(strcmp(engine_version(), "0.5.0-compositing-skeleton") == 0);
    assert(yuv_frame_size(4, 2, &frame_size) == ENGINE_OK);
    assert(frame_size == 12);
    assert(yuv_frame_size(3, 2, &frame_size) == ENGINE_INVALID_ARGUMENT);
    assert(yuv_frame_size(0, 2, &frame_size) == ENGINE_INVALID_ARGUMENT);

    source = make_sequence(4, 2, 4, 10);
    assert(yuv_sequence_cut(&source, 1, 2, &cut) == ENGINE_OK);
    assert(cut.frame_count == 2);
    assert(cut.frame_size == source.frame_size);
    assert_frame_value(&cut, 0, 11);
    assert_frame_value(&cut, 1, 12);
    assert(yuv_sequence_cut(&source, 3, 2, &invalid) == ENGINE_INVALID_ARGUMENT);

    first = make_sequence(4, 2, 2, 20);
    second = make_sequence(4, 2, 1, 30);
    assert(yuv_sequence_concat(&first, &second, &joined) == ENGINE_OK);
    assert(joined.frame_count == 3);
    assert_frame_value(&joined, 0, 20);
    assert_frame_value(&joined, 1, 21);
    assert_frame_value(&joined, 2, 30);

    other = make_sequence(2, 2, 1, 40);
    assert(yuv_sequence_concat(&first, &other, &mismatch) == ENGINE_INVALID_ARGUMENT);

    yuv_sequence_free(&source);
    yuv_sequence_free(&cut);
    yuv_sequence_free(&first);
    yuv_sequence_free(&second);
    yuv_sequence_free(&joined);
    yuv_sequence_free(&other);
    yuv_sequence_free(&invalid);
    yuv_sequence_free(&mismatch);
    return 0;
}
