#ifndef FVT_TEXTURE_H
#define FVT_TEXTURE_H

#include <vitaGL.h>
#include <stdint.h>

/* FTX1 v1: a 20-byte header followed by tightly packed RGBA8 pixels. */
typedef struct {
    GLuint texture_id;
    uint32_t width;
    uint32_t height;
} FvtTexture;

/* Returns 0 on success and -1 on validation, I/O or GPU upload failure. */
int fvt_texture_load(FvtTexture *texture, const char *path, const char *log_path);

#endif
