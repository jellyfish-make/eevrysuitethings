#ifndef PROJECT_H
#define PROJECT_H

#include "engine.h"

typedef struct {
    char *path;
    size_t start_frame;
    size_t frame_count;
} YuvClip;

typedef struct {
    uint32_t width;
    uint32_t height;
    size_t clip_count;
    YuvClip *clips;
} YuvProject;

EngineStatus yuv_project_add_clip(YuvProject *project, const char *path, size_t start_frame, size_t frame_count);
EngineStatus yuv_project_write(const char *path, const YuvProject *project);
EngineStatus yuv_project_read(const char *path, YuvProject *project);
void yuv_project_free(YuvProject *project);

#endif
