#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "engine.h"

int main(void)
{
    const uint32_t width = 320;
    const uint32_t height = 240;
    const size_t frame_count = 30;
    YuvSequence source = {0};
    YuvSequence cut = {0};
    size_t data_size;
    size_t index;
    clock_t start;
    clock_t end;

    if (yuv_frame_size(width, height, &source.frame_size) != ENGINE_OK) {
        return 1;
    }
    source.width = width;
    source.height = height;
    source.frame_count = frame_count;
    data_size = source.frame_size * source.frame_count;
    source.data = malloc(data_size);
    if (source.data == NULL) {
        return 1;
    }
    for (index = 0; index < data_size; ++index) {
        source.data[index] = (uint8_t)(index * 31u);
    }
    start = clock();
    if (yuv_sequence_cut(&source, 5, 10, &cut) != ENGINE_OK) {
        yuv_sequence_free(&source);
        return 1;
    }
    end = clock();
    printf("cut %zu frames in %.6f seconds\n", cut.frame_count, (double)(end - start) / CLOCKS_PER_SEC);
    yuv_sequence_free(&source);
    yuv_sequence_free(&cut);
    return 0;
}
