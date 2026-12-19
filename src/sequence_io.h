#ifndef SEQUENCE_IO_H
#define SEQUENCE_IO_H

#include "engine.h"

EngineStatus yuv_file_cut(const char *input_path, const char *output_path, uint32_t width, uint32_t height, size_t start_frame, size_t frame_count);
EngineStatus yuv_file_concat(const char *first_path, const char *second_path, const char *output_path, uint32_t width, uint32_t height);

#endif
