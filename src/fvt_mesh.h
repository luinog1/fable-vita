#ifndef FVT_MESH_H
#define FVT_MESH_H

#include <vitaGL.h>
#include <stdint.h>

typedef struct {
    char magic[4];
    uint32_t version;
    uint32_t header_size;
    uint32_t vertex_count;
    uint32_t index_count;
    uint32_t vertex_stride;
    uint32_t index_size;
    uint32_t flags;
    float bounds_min[3];
    float bounds_max[3];
} FvtHeader;

/* FVT1 v1 vertex: position(3), normal(3), UV(2), RGBA color(4). */
typedef struct {
    GLfloat position[3];
    GLfloat normal[3];
    GLfloat uv[2];
    GLfloat color[4];
} FvtVertex;

typedef struct {
    GLuint vertex_buffer;
    GLuint index_buffer;
    GLsizei index_count;
    FvtHeader header;
} FvtMesh;

/*
 * Loads and validates an FVT1 file, then uploads it to a VBO/EBO pair.
 * Returns 0 on success, -1 on failure. Error details go to log_path.
 */
int fvt_mesh_load(FvtMesh *mesh, const char *path, const char *log_path);

#endif
