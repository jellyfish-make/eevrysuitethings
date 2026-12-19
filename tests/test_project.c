#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "project.h"

int main(void)
{
    const char *path = "build/test-project.yuvproj";
    const char *invalid_path = "build/test-invalid-project.yuvproj";
    YuvProject project = {0};
    YuvProject read_project = {0};
    YuvProject invalid_project = {0};
    FILE *file;

    remove(path);
    remove(invalid_path);
    project.width = 4;
    project.height = 2;
    assert(yuv_project_add_clip(&project, "a.yuv", 0, 2) == ENGINE_OK);
    assert(yuv_project_add_clip(&project, "b.yuv", 1, 1) == ENGINE_OK);
    assert(yuv_project_add_clip(&project, "invalid.yuv", 0, 0) == ENGINE_INVALID_ARGUMENT);
    assert(yuv_project_write(path, &project) == ENGINE_OK);
    assert(yuv_project_read(path, &read_project) == ENGINE_OK);
    assert(read_project.width == 4);
    assert(read_project.height == 2);
    assert(read_project.clip_count == 2);
    assert(strcmp(read_project.clips[0].path, "a.yuv") == 0);
    assert(read_project.clips[0].start_frame == 0);
    assert(read_project.clips[0].frame_count == 2);
    assert(strcmp(read_project.clips[1].path, "b.yuv") == 0);
    assert(read_project.clips[1].start_frame == 1);
    assert(read_project.clips[1].frame_count == 1);

    file = fopen(invalid_path, "w");
    assert(file != NULL);
    assert(fputs("YUVPROJ 2\n", file) >= 0);
    assert(fclose(file) == 0);
    assert(yuv_project_read(invalid_path, &invalid_project) == ENGINE_FORMAT);

    yuv_project_free(&project);
    yuv_project_free(&read_project);
    yuv_project_free(&invalid_project);
    remove(path);
    remove(invalid_path);
    return 0;
}
