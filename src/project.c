#include "project.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int clip_path_valid(const char *path)
{
    if (path == NULL || path[0] == '\0') {
        return 0;
    }
    return strchr(path, ' ') == NULL && strchr(path, '\t') == NULL
        && strchr(path, '\n') == NULL && strchr(path, '\r') == NULL;
}

EngineStatus yuv_project_add_clip(YuvProject *project, const char *path, size_t start_frame, size_t frame_count)
{
    char *path_copy;
    YuvClip *clips;
    size_t path_size;

    if (project == NULL || !clip_path_valid(path) || frame_count == 0) {
        return ENGINE_INVALID_ARGUMENT;
    }
    if (project->clip_count >= SIZE_MAX / sizeof(*project->clips)) {
        return ENGINE_OVERFLOW;
    }
    path_size = strlen(path) + 1;
    path_copy = malloc(path_size);
    if (path_copy == NULL) {
        return ENGINE_NO_MEMORY;
    }
    memcpy(path_copy, path, path_size);
    clips = realloc(project->clips, (project->clip_count + 1) * sizeof(*project->clips));
    if (clips == NULL) {
        free(path_copy);
        return ENGINE_NO_MEMORY;
    }
    project->clips = clips;
    project->clips[project->clip_count].path = path_copy;
    project->clips[project->clip_count].start_frame = start_frame;
    project->clips[project->clip_count].frame_count = frame_count;
    project->clip_count++;
    return ENGINE_OK;
}

void yuv_project_free(YuvProject *project)
{
    size_t index;

    if (project == NULL) {
        return;
    }
    for (index = 0; index < project->clip_count; ++index) {
        free(project->clips[index].path);
    }
    free(project->clips);
    project->width = 0;
    project->height = 0;
    project->clip_count = 0;
    project->clips = NULL;
}

EngineStatus yuv_project_write(const char *path, const YuvProject *project)
{
    FILE *file;
    size_t frame_size;
    size_t index;
    EngineStatus status = ENGINE_OK;

    if (path == NULL || project == NULL) {
        return ENGINE_INVALID_ARGUMENT;
    }
    if (yuv_frame_size(project->width, project->height, &frame_size) != ENGINE_OK) {
        return ENGINE_INVALID_ARGUMENT;
    }
    if (project->clip_count > 0 && project->clips == NULL) {
        return ENGINE_INVALID_ARGUMENT;
    }
    for (index = 0; index < project->clip_count; ++index) {
        if (!clip_path_valid(project->clips[index].path) || project->clips[index].frame_count == 0) {
            return ENGINE_INVALID_ARGUMENT;
        }
    }
    file = fopen(path, "w");
    if (file == NULL) {
        return ENGINE_IO;
    }
    if (fprintf(file, "YUVPROJ 1\nwidth %lu\nheight %lu\n", (unsigned long)project->width, (unsigned long)project->height) < 0) {
        status = ENGINE_IO;
    }
    for (index = 0; index < project->clip_count && status == ENGINE_OK; ++index) {
        if (fprintf(file, "clip %s %llu %llu\n", project->clips[index].path,
                    (unsigned long long)project->clips[index].start_frame,
                    (unsigned long long)project->clips[index].frame_count) < 0) {
            status = ENGINE_IO;
        }
    }
    if (fclose(file) != 0 && status == ENGINE_OK) {
        status = ENGINE_IO;
    }
    return status;
}

EngineStatus yuv_project_read(const char *path, YuvProject *project)
{
    FILE *file;
    char line[4096];
    int stage = 0;
    EngineStatus status = ENGINE_OK;

    if (path == NULL || project == NULL || project->clips != NULL) {
        return ENGINE_INVALID_ARGUMENT;
    }
    file = fopen(path, "r");
    if (file == NULL) {
        return ENGINE_IO;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        size_t length;

        if (strchr(line, '\n') == NULL && !feof(file)) {
            status = ENGINE_FORMAT;
            goto cleanup;
        }
        length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[--length] = '\0';
        }
        if (length == 0) {
            continue;
        }
        if (stage == 0) {
            if (strcmp(line, "YUVPROJ 1") != 0) {
                status = ENGINE_FORMAT;
                goto cleanup;
            }
            stage = 1;
        } else if (stage == 1) {
            unsigned long value;
            char extra;

            if (sscanf(line, "width %lu %c", &value, &extra) != 1 || value == 0 || value > UINT32_MAX) {
                status = ENGINE_FORMAT;
                goto cleanup;
            }
            project->width = (uint32_t)value;
            stage = 2;
        } else if (stage == 2) {
            unsigned long value;
            char extra;

            if (sscanf(line, "height %lu %c", &value, &extra) != 1 || value == 0 || value > UINT32_MAX) {
                status = ENGINE_FORMAT;
                goto cleanup;
            }
            project->height = (uint32_t)value;
            stage = 3;
        } else {
            char clip_path[4096];
            unsigned long long start;
            unsigned long long count;
            char extra;

            if (sscanf(line, "clip %4095s %llu %llu %c", clip_path, &start, &count, &extra) != 3
                || count == 0 || start > SIZE_MAX || count > SIZE_MAX) {
                status = ENGINE_FORMAT;
                goto cleanup;
            }
            status = yuv_project_add_clip(project, clip_path, (size_t)start, (size_t)count);
            if (status != ENGINE_OK) {
                goto cleanup;
            }
        }
    }
    if (ferror(file)) {
        status = ENGINE_IO;
    } else if (stage != 3) {
        status = ENGINE_FORMAT;
    }

cleanup:
    if (fclose(file) != 0 && status == ENGINE_OK) {
        status = ENGINE_IO;
    }
    if (status != ENGINE_OK) {
        yuv_project_free(project);
    }
    return status;
}
