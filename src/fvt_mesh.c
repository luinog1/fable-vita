#include "fvt_mesh.h"

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FVT_MAX_VERTICES 65535U
#define FVT_MAX_INDICES 1000000U

static void write_log(const char *path, const char *message)
{
    FILE *log_file;

    if (path == NULL) {
        return;
    }

    log_file = fopen(path, "w");
    if (log_file == NULL) {
        return;
    }

    fprintf(log_file, "%s\n", message);
    fclose(log_file);
}

static int finite_vertex(const FvtVertex *vertex)
{
    unsigned int i;

    for (i = 0; i < 3; ++i) {
        if (!isfinite(vertex->position[i]) || !isfinite(vertex->normal[i])) {
            return 0;
        }
    }

    for (i = 0; i < 2; ++i) {
        if (!isfinite(vertex->uv[i])) {
            return 0;
        }
    }

    for (i = 0; i < 4; ++i) {
        if (!isfinite(vertex->color[i])) {
            return 0;
        }
    }

    return 1;
}

int fvt_mesh_load(FvtMesh *mesh, const char *path, const char *log_path)
{
    FILE *file = NULL;
    FvtHeader header;
    FvtVertex *vertices = NULL;
    uint16_t *indices = NULL;
    long file_size;
    uint64_t expected_size;
    uint32_t i;
    char message[192];

    if (mesh == NULL || path == NULL) {
        write_log(log_path, "FVT loader: invalid argument.");
        return -1;
    }

    memset(mesh, 0, sizeof(*mesh));

    file = fopen(path, "rb");
    if (file == NULL) {
        snprintf(message, sizeof(message), "FVT loader: cannot open %s", path);
        write_log(log_path, message);
        return -1;
    }

    if (fseek(file, 0, SEEK_END) != 0 || (file_size = ftell(file)) < 0 ||
        fseek(file, 0, SEEK_SET) != 0) {
        write_log(log_path, "FVT loader: cannot determine file size.");
        goto fail;
    }

    if (fread(&header, sizeof(header), 1, file) != 1) {
        write_log(log_path, "FVT loader: truncated header.");
        goto fail;
    }

    if (memcmp(header.magic, "FVT1", 4) != 0 ||
        header.version != 1U ||
        header.header_size != sizeof(FvtHeader) ||
        header.vertex_stride != sizeof(FvtVertex) ||
        header.index_size != sizeof(uint16_t)) {
        write_log(log_path, "FVT loader: unsupported magic, version or vertex/index layout.");
        goto fail;
    }

    if (header.vertex_count == 0U ||
        header.vertex_count > FVT_MAX_VERTICES ||
        header.index_count == 0U ||
        header.index_count > FVT_MAX_INDICES ||
        (header.index_count % 3U) != 0U) {
        write_log(log_path, "FVT loader: invalid vertex or triangle index counts.");
        goto fail;
    }

    for (i = 0; i < 3U; ++i) {
        if (!isfinite(header.bounds_min[i]) ||
            !isfinite(header.bounds_max[i]) ||
            header.bounds_min[i] > header.bounds_max[i]) {
            write_log(log_path, "FVT loader: invalid bounding box.");
            goto fail;
        }
    }

    expected_size = (uint64_t)sizeof(FvtHeader)
                  + (uint64_t)header.vertex_count * (uint64_t)sizeof(FvtVertex)
                  + (uint64_t)header.index_count * (uint64_t)sizeof(uint16_t);
    if (expected_size != (uint64_t)file_size) {
        write_log(log_path, "FVT loader: file size does not match header counts.");
        goto fail;
    }

    vertices = (FvtVertex *)malloc((size_t)header.vertex_count * sizeof(FvtVertex));
    indices = (uint16_t *)malloc((size_t)header.index_count * sizeof(uint16_t));
    if (vertices == NULL || indices == NULL) {
        write_log(log_path, "FVT loader: not enough memory for mesh data.");
        goto fail;
    }

    if (fread(vertices, sizeof(FvtVertex), header.vertex_count, file) != header.vertex_count ||
        fread(indices, sizeof(uint16_t), header.index_count, file) != header.index_count) {
        write_log(log_path, "FVT loader: truncated vertex or index data.");
        goto fail;
    }

    for (i = 0; i < header.vertex_count; ++i) {
        if (!finite_vertex(&vertices[i])) {
            write_log(log_path, "FVT loader: non-finite vertex attribute detected.");
            goto fail;
        }
    }

    for (i = 0; i < header.index_count; ++i) {
        if ((uint32_t)indices[i] >= header.vertex_count) {
            write_log(log_path, "FVT loader: index points outside the vertex array.");
            goto fail;
        }
    }

    glGenBuffers(1, &mesh->vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, mesh->vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER,
                 (GLsizeiptr)((size_t)header.vertex_count * sizeof(FvtVertex)),
                 vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &mesh->index_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->index_buffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 (GLsizeiptr)((size_t)header.index_count * sizeof(uint16_t)),
                 indices, GL_STATIC_DRAW);

    mesh->header = header;
    mesh->index_count = (GLsizei)header.index_count;

    free(indices);
    free(vertices);
    fclose(file);

    snprintf(message, sizeof(message),
             "FVT loader: OK; vertices=%lu indices=%lu triangles=%lu",
             (unsigned long)header.vertex_count,
             (unsigned long)header.index_count,
             (unsigned long)(header.index_count / 3U));
    write_log(log_path, message);
    return 0;

fail:
    if (file != NULL) {
        fclose(file);
    }
    free(indices);
    free(vertices);
    if (mesh->vertex_buffer != 0U) {
        glDeleteBuffers(1, &mesh->vertex_buffer);
    }
    if (mesh->index_buffer != 0U) {
        glDeleteBuffers(1, &mesh->index_buffer);
    }
    memset(mesh, 0, sizeof(*mesh));
    return -1;
}
