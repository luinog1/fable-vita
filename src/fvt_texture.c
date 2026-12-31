#include "fvt_texture.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FTX_MAX_DIMENSION 1024U
#define FTX_RGBA8 1U

typedef struct {
    char magic[4];
    uint32_t version;
    uint32_t width;
    uint32_t height;
    uint32_t format;
} FtxHeader;

static void append_log(const char *path, const char *message)
{
    FILE *log_file;

    if (path == NULL) {
        return;
    }

    log_file = fopen(path, "a");
    if (log_file == NULL) {
        return;
    }

    fprintf(log_file, "%s\n", message);
    fclose(log_file);
}

int fvt_texture_load(FvtTexture *texture, const char *path, const char *log_path)
{
    FILE *file = NULL;
    FtxHeader header;
    unsigned char *pixels = NULL;
    long file_size;
    uint64_t pixel_bytes;
    uint64_t expected_size;
    GLuint texture_id = 0;
    GLenum gl_error;
    char message[192];

    if (texture == NULL || path == NULL) {
        append_log(log_path, "FTX loader: invalid argument.");
        return -1;
    }

    memset(texture, 0, sizeof(*texture));

    file = fopen(path, "rb");
    if (file == NULL) {
        snprintf(message, sizeof(message), "FTX loader: cannot open %s", path);
        append_log(log_path, message);
        return -1;
    }

    if (fseek(file, 0, SEEK_END) != 0 ||
        (file_size = ftell(file)) < 0 ||
        fseek(file, 0, SEEK_SET) != 0) {
        append_log(log_path, "FTX loader: cannot determine file size.");
        goto fail;
    }

    if (fread(&header, sizeof(header), 1, file) != 1) {
        append_log(log_path, "FTX loader: truncated header.");
        goto fail;
    }

    if (memcmp(header.magic, "FTX1", 4) != 0 ||
        header.version != 1U ||
        header.format != FTX_RGBA8 ||
        header.width == 0U || header.height == 0U ||
        header.width > FTX_MAX_DIMENSION ||
        header.height > FTX_MAX_DIMENSION) {
        append_log(log_path, "FTX loader: unsupported header, dimensions or pixel format.");
        goto fail;
    }

    pixel_bytes = (uint64_t)header.width * (uint64_t)header.height * 4U;
    expected_size = (uint64_t)sizeof(FtxHeader) + pixel_bytes;
    if (expected_size != (uint64_t)file_size || pixel_bytes > 4U * 1024U * 1024U) {
        append_log(log_path, "FTX loader: file size does not match RGBA8 dimensions.");
        goto fail;
    }

    pixels = (unsigned char *)malloc((size_t)pixel_bytes);
    if (pixels == NULL) {
        append_log(log_path, "FTX loader: not enough memory for texture pixels.");
        goto fail;
    }

    if (fread(pixels, 1, (size_t)pixel_bytes, file) != (size_t)pixel_bytes) {
        append_log(log_path, "FTX loader: truncated RGBA8 pixel data.");
        goto fail;
    }

    fclose(file);
    file = NULL;

    glGenTextures(1, &texture_id);
    if (texture_id == 0U) {
        append_log(log_path, "FTX loader: glGenTextures returned texture 0.");
        goto fail;
    }

    glBindTexture(GL_TEXTURE_2D, texture_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    /* vitaGL only implements GL_UNPACK_ROW_LENGTH; RGBA8 rows are already 4-byte aligned. */
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                 (GLsizei)header.width, (GLsizei)header.height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glBindTexture(GL_TEXTURE_2D, 0);

    gl_error = glGetError();
    free(pixels);
    pixels = NULL;

    if (gl_error != GL_NO_ERROR) {
        glDeleteTextures(1, &texture_id);
        texture_id = 0;
        snprintf(message, sizeof(message),
                 "FTX loader: GPU upload failed with GL error 0x%04x.",
                 (unsigned int)gl_error);
        append_log(log_path, message);
        return -1;
    }

    texture->texture_id = texture_id;
    texture->width = header.width;
    texture->height = header.height;

    snprintf(message, sizeof(message),
             "FTX loader: OK; %lu x %lu RGBA8.",
             (unsigned long)header.width,
             (unsigned long)header.height);
    append_log(log_path, message);
    return 0;

fail:
    if (file != NULL) {
        fclose(file);
    }
    free(pixels);
    if (texture_id != 0U) {
        glDeleteTextures(1, &texture_id);
    }
    memset(texture, 0, sizeof(*texture));
    return -1;
}
