#include <vitaGL.h>
#include <psp2/ctrl.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fvt_mesh.h"
#include "fvt_texture.h"
#include "fch_character.h"

#define LOADER_LOG "ux0:data/FableVita_loader.log"
#define BUFFER_OFFSET(bytes) ((const void *)(uintptr_t)(bytes))
#define TERRAIN_SCALE 0.10f
#define HERO_MODEL_SCALE 0.001f
#define FRAME_SECONDS (1.0f / 60.0f)
#define PLAYER_WALK_SPEED 2.67f
#define PLAYER_JOG_SPEED 3.60f
#define PLAYER_RUN_SPEED 3.90f
#define PLAYER_JUMP_SPEED 10.5f
#define PLAYER_GRAVITY 18.0f
#define PLAYER_START_X 19.830322f
#define PLAYER_START_Z -97.864502f
#define NAV_MAP_WIDTH 128.0f
#define NAV_MAP_HEIGHT 224.0f
#define CAMERA_ORBIT_SPEED 72.0f
#define CAMERA_PITCH_SPEED 48.0f
#define CAMERA_ZOOM_SPEED 12.0f
#define CAMERA_FOLLOW_SMOOTH 0.16f
#define PI_F 3.14159265358979323846f
#define RAD_TO_DEG 57.29577951308232f

typedef enum {
    FVT_ALPHA_OPAQUE = 0,
    FVT_ALPHA_MASK = 1,
    FVT_ALPHA_BLEND = 2
} FvtAlphaMode;

typedef struct {
    GLfloat target_x;
    GLfloat target_y;
    GLfloat target_z;
    GLfloat yaw;
    GLfloat pitch;
    GLfloat distance;
    GLfloat height;
} FvtCamera;

typedef struct {
    GLfloat x;
    GLfloat y;
    GLfloat z;
    GLfloat yaw;
    GLfloat vertical_velocity;
    GLfloat walk_phase;
    GLfloat input_amount;
    uint32_t previous_buttons;
    int grounded;
    int moving;
} FvtPlayer;

typedef struct {
    const char *mesh_path;
    const char *texture_path;
    FvtMesh mesh;
    FvtTexture texture;
    FvtAlphaMode alpha_mode;
    GLfloat alpha_cutoff;
} FvtScenePart;

typedef struct {
    const char *name;
    GLfloat x;
    GLfloat y;
    GLfloat z;
    FvtScenePart *parts;
    size_t part_count;
} FvtSceneObject;


typedef struct {
    FvtSceneObject *objects;
    FvtScenePart *parts;
    char **object_names;
    char **part_names;
    FvtTexture *textures;
    uint32_t object_count;
    uint32_t part_count;
    uint32_t texture_count;
} FvtSceneBundle;

typedef struct {
    GLfloat *x_coords;
    GLfloat *z_coords;
    GLfloat *heights;
    size_t columns;
    size_t rows;
    GLfloat min_x;
    GLfloat max_x;
    GLfloat min_z;
    GLfloat max_z;
    int ready;
} FvtHeightField;

static FvtScenePart g_terrain_parts[] = {
    {"ux0:data/StartOakValeWest_terrain.fvt",
     "ux0:data/StartOakValeWest_terrain.ftx", {0}, {0}, FVT_ALPHA_OPAQUE, 0.5f}
};
static FvtScenePart g_rock_parts[] = {
    {"ux0:data/StartOakValeWest_rock.fvt",
     "ux0:data/StartOakValeWest_rock.ftx", {0}, {0}, FVT_ALPHA_OPAQUE, 0.5f}
};
static FvtScenePart g_bench_parts[] = {
    {"ux0:data/StartOakValeWest_bench.fvt",
     "ux0:data/StartOakValeWest_bench.ftx", {0}, {0}, FVT_ALPHA_OPAQUE, 0.5f}
};
static FvtScenePart g_bridge_parts[] = {
    {"ux0:data/StartOakValeWest_bridge_p0.fvt",
     "ux0:data/StartOakValeWest_bridge_p0.ftx", {0}, {0}, FVT_ALPHA_OPAQUE, 0.5f},
    {"ux0:data/StartOakValeWest_bridge_p1.fvt",
     "ux0:data/StartOakValeWest_bridge_p1.ftx", {0}, {0}, FVT_ALPHA_OPAQUE, 0.5f}
};
static FvtScenePart g_house02_parts[] = {
    {"ux0:data/StartOakValeWest_house02_p0.fvt",
     "ux0:data/StartOakValeWest_house02_p0.ftx", {0}, {0}, FVT_ALPHA_OPAQUE, 0.5f},
    {"ux0:data/StartOakValeWest_house02_p1.fvt",
     "ux0:data/StartOakValeWest_house02_p1.ftx", {0}, {0}, FVT_ALPHA_OPAQUE, 0.5f},
    {"ux0:data/StartOakValeWest_house02_p2.fvt",
     "ux0:data/StartOakValeWest_house02_p2.ftx", {0}, {0}, FVT_ALPHA_OPAQUE, 0.5f},
    {"ux0:data/StartOakValeWest_house02_p3.fvt",
     "ux0:data/StartOakValeWest_house02_p3.ftx", {0}, {0}, FVT_ALPHA_OPAQUE, 0.5f},
    {"ux0:data/StartOakValeWest_house02_p4.fvt",
     "ux0:data/StartOakValeWest_house02_p4.ftx", {0}, {0}, FVT_ALPHA_MASK, 0.5f},
    {"ux0:data/StartOakValeWest_house02_p5.fvt",
     "ux0:data/StartOakValeWest_house02_p5.ftx", {0}, {0}, FVT_ALPHA_MASK, 0.5f}
};

static FvtSceneObject g_scene[] = {
    {"Oakvale terrain", 0.0f, 0.0f, 0.0f,
     g_terrain_parts, sizeof(g_terrain_parts) / sizeof(g_terrain_parts[0])},
    {"Oakvale rock", -48.0585077f, -4.3792631f, 5.8594452f,
     g_rock_parts, sizeof(g_rock_parts) / sizeof(g_rock_parts[0])},
    {"Oakvale bench", 15.7943438f, -12.4484792f, -20.8105115f,
     g_bench_parts, sizeof(g_bench_parts) / sizeof(g_bench_parts[0])},
    {"Oakvale trader bridge", 23.5423642f, -4.1563283f, -36.7222434f,
     g_bridge_parts, sizeof(g_bridge_parts) / sizeof(g_bridge_parts[0])},
    {"Oakvale house 02", -41.2300000f, -0.6507262f, -5.9750000f,
     g_house02_parts, sizeof(g_house02_parts) / sizeof(g_house02_parts[0])}
};

#define SCENE_OBJECT_COUNT (sizeof(g_scene) / sizeof(g_scene[0]))


typedef struct {
    uint8_t *cells;
    uint32_t width;
    uint32_t height;
    GLfloat resolution;
    int ready;
} FvtNavigationMap;

typedef struct {
    char magic[4];
    uint32_t version;
    GLfloat resolution;
    uint32_t width;
    uint32_t height;
} FvtNavigationHeader;

static FvtHeightField g_height_field = {
    NULL, NULL, NULL, 0U, 0U, -64.0f, 64.0f, -112.0f, 112.0f, 0
};
static FvtNavigationMap g_navigation_map = {NULL, 0U, 0U, 0.0f, 0};
static FvtSceneBundle g_oakvale_chunk = {0};
static FchCharacter g_hero;
static int g_anim_idle = -1;
static int g_anim_walk = -1;
static int g_anim_jog = -1;
static int g_anim_run = -1;
static int g_anim_jump = -1;
static GLfloat g_animation_time = 0.0f;
static int g_last_animation = -1;

static GLfloat clampf(GLfloat value, GLfloat minimum, GLfloat maximum)
{
    if (value < minimum) return minimum;
    if (value > maximum) return maximum;
    return value;
}

static GLfloat stick_axis(uint8_t raw_value)
{
    const GLfloat deadzone = 0.18f;
    GLfloat value = ((GLfloat)raw_value - 128.0f) / 127.0f;

    if (value > -deadzone && value < deadzone) return 0.0f;
    if (value > 0.0f) return (value - deadzone) / (1.0f - deadzone);
    return (value + deadzone) / (1.0f - deadzone);
}

static void reset_runtime_log(void)
{
    FILE *log_file = fopen(LOADER_LOG, "w");
    if (log_file != NULL) fclose(log_file);
}

static void append_runtime_log(const char *message)
{
    FILE *log_file = fopen(LOADER_LOG, "a");
    if (log_file == NULL) return;
    fprintf(log_file, "%s\n", message);
    fclose(log_file);
}

static int compare_float_values(const void *left, const void *right)
{
    const GLfloat a = *(const GLfloat *)left;
    const GLfloat b = *(const GLfloat *)right;
    return (a > b) - (a < b);
}

static size_t compact_unique_coordinates(GLfloat *values, size_t count)
{
    size_t read_index;
    size_t write_index = 0U;

    qsort(values, count, sizeof(GLfloat), compare_float_values);
    for (read_index = 0U; read_index < count; ++read_index) {
        if (write_index == 0U ||
            fabsf(values[read_index] - values[write_index - 1U]) > 0.001f) {
            values[write_index++] = values[read_index];
        }
    }
    return write_index;
}

static int find_coordinate_index(const GLfloat *values,
                                 size_t count,
                                 GLfloat target,
                                 size_t *index_out)
{
    size_t low = 0U;
    size_t high = count;
    size_t candidate;

    while (low < high) {
        size_t middle = low + (high - low) / 2U;
        if (values[middle] < target)
            low = middle + 1U;
        else
            high = middle;
    }

    candidate = (low < count) ? low : (count - 1U);
    if (candidate > 0U &&
        fabsf(values[candidate - 1U] - target) <
        fabsf(values[candidate] - target)) {
        --candidate;
    }

    if (fabsf(values[candidate] - target) > 0.001f)
        return -1;

    *index_out = candidate;
    return 0;
}

/* Build a compact height table from the regular Oakvale ground grid. */
static int height_field_load(FvtHeightField *field, const char *path)
{
    FILE *file = NULL;
    FvtHeader header;
    FvtVertex *vertices = NULL;
    GLfloat *x_values = NULL;
    GLfloat *z_values = NULL;
    GLfloat *height_values = NULL;
    uint32_t vertex_index;
    size_t columns;
    size_t rows;
    uint64_t expected_size;
    long file_size;
    char message[192];

    if (field == NULL || path == NULL)
        return -1;

    field->ready = 0;
    file = fopen(path, "rb");
    if (file == NULL) {
        append_runtime_log("Height field: terrain file could not be opened; using flat fallback.");
        return -1;
    }

    if (fseek(file, 0, SEEK_END) != 0 ||
        (file_size = ftell(file)) < 0 ||
        fseek(file, 0, SEEK_SET) != 0 ||
        fread(&header, sizeof(header), 1U, file) != 1U) {
        append_runtime_log("Height field: unable to read terrain header; using flat fallback.");
        goto fail;
    }

    field->min_x = header.bounds_min[0];
    field->max_x = header.bounds_max[0];
    field->min_z = header.bounds_min[2];
    field->max_z = header.bounds_max[2];

    if (memcmp(header.magic, "FVT1", 4U) != 0 ||
        header.version != 1U ||
        header.header_size != sizeof(FvtHeader) ||
        header.vertex_stride != sizeof(FvtVertex) ||
        header.vertex_count < 4U ||
        header.vertex_count > 65535U ||
        header.index_count == 0U ||
        header.index_size != sizeof(uint16_t)) {
        append_runtime_log("Height field: unsupported terrain layout; using flat fallback.");
        goto fail;
    }

    expected_size = (uint64_t)sizeof(FvtHeader)
                  + (uint64_t)header.vertex_count * sizeof(FvtVertex)
                  + (uint64_t)header.index_count * sizeof(uint16_t);
    if (expected_size != (uint64_t)file_size) {
        append_runtime_log("Height field: terrain file size mismatch; using flat fallback.");
        goto fail;
    }

    vertices = (FvtVertex *)malloc((size_t)header.vertex_count * sizeof(FvtVertex));
    x_values = (GLfloat *)malloc((size_t)header.vertex_count * sizeof(GLfloat));
    z_values = (GLfloat *)malloc((size_t)header.vertex_count * sizeof(GLfloat));
    if (vertices == NULL || x_values == NULL || z_values == NULL) {
        append_runtime_log("Height field: insufficient memory; using flat fallback.");
        goto fail;
    }

    if (fread(vertices, sizeof(FvtVertex), header.vertex_count, file) != header.vertex_count) {
        append_runtime_log("Height field: truncated vertex array; using flat fallback.");
        goto fail;
    }

    for (vertex_index = 0U; vertex_index < header.vertex_count; ++vertex_index) {
        if (!isfinite(vertices[vertex_index].position[0]) ||
            !isfinite(vertices[vertex_index].position[1]) ||
            !isfinite(vertices[vertex_index].position[2])) {
            append_runtime_log("Height field: non-finite terrain vertex; using flat fallback.");
            goto fail;
        }
        x_values[vertex_index] = vertices[vertex_index].position[0];
        z_values[vertex_index] = vertices[vertex_index].position[2];
    }

    columns = compact_unique_coordinates(x_values, header.vertex_count);
    rows = compact_unique_coordinates(z_values, header.vertex_count);
    if (columns < 2U || rows < 2U ||
        columns * rows != (size_t)header.vertex_count) {
        append_runtime_log("Height field: terrain is not a one-vertex-per-grid-cell mesh; using flat fallback.");
        goto fail;
    }

    height_values = (GLfloat *)malloc(columns * rows * sizeof(GLfloat));
    if (height_values == NULL) {
        append_runtime_log("Height field: insufficient memory for height grid; using flat fallback.");
        goto fail;
    }
    for (size_t i = 0U; i < columns * rows; ++i)
        height_values[i] = NAN;

    for (vertex_index = 0U; vertex_index < header.vertex_count; ++vertex_index) {
        size_t column_index;
        size_t row_index;
        size_t grid_index;

        if (find_coordinate_index(x_values, columns,
                                  vertices[vertex_index].position[0],
                                  &column_index) != 0 ||
            find_coordinate_index(z_values, rows,
                                  vertices[vertex_index].position[2],
                                  &row_index) != 0) {
            append_runtime_log("Height field: terrain grid coordinate lookup failed; using flat fallback.");
            goto fail;
        }

        grid_index = row_index * columns + column_index;
        if (isfinite(height_values[grid_index])) {
            append_runtime_log("Height field: duplicate X/Z grid coordinate; using flat fallback.");
            goto fail;
        }
        height_values[grid_index] = vertices[vertex_index].position[1];
    }

    for (size_t i = 0U; i < columns * rows; ++i) {
        if (!isfinite(height_values[i])) {
            append_runtime_log("Height field: incomplete grid; using flat fallback.");
            goto fail;
        }
    }

    field->x_coords = x_values;
    field->z_coords = z_values;
    field->heights = height_values;
    field->columns = columns;
    field->rows = rows;
    field->min_x = x_values[0];
    field->max_x = x_values[columns - 1U];
    field->min_z = z_values[0];
    field->max_z = z_values[rows - 1U];
    field->ready = 1;

    snprintf(message, sizeof(message),
             "Height field: OK; grid=%lux%lu; vertices=%lu.",
             (unsigned long)columns, (unsigned long)rows,
             (unsigned long)header.vertex_count);
    append_runtime_log(message);

    free(vertices);
    fclose(file);
    return 0;

fail:
    if (file != NULL) fclose(file);
    free(vertices);
    free(x_values);
    free(z_values);
    free(height_values);
    return -1;
}

static int height_field_sample(const FvtHeightField *field,
                               GLfloat x,
                               GLfloat z,
                               GLfloat *height_out)
{
    size_t column;
    size_t row;
    GLfloat u;
    GLfloat v;
    GLfloat h00;
    GLfloat h10;
    GLfloat h01;
    GLfloat h11;

    if (field == NULL || height_out == NULL)
        return 0;

    if (x < field->min_x || x > field->max_x ||
        z < field->min_z || z > field->max_z)
        return 0;

    if (!field->ready) {
        *height_out = 0.0f;
        return 1;
    }

    if (x >= field->x_coords[field->columns - 1U])
        column = field->columns - 2U;
    else {
        size_t low = 0U;
        size_t high = field->columns - 1U;
        while (low + 1U < high) {
            size_t middle = low + (high - low) / 2U;
            if (field->x_coords[middle] <= x) low = middle;
            else high = middle;
        }
        column = low;
    }

    if (z >= field->z_coords[field->rows - 1U])
        row = field->rows - 2U;
    else {
        size_t low = 0U;
        size_t high = field->rows - 1U;
        while (low + 1U < high) {
            size_t middle = low + (high - low) / 2U;
            if (field->z_coords[middle] <= z) low = middle;
            else high = middle;
        }
        row = low;
    }

    u = (x - field->x_coords[column]) /
        (field->x_coords[column + 1U] - field->x_coords[column]);
    v = (z - field->z_coords[row]) /
        (field->z_coords[row + 1U] - field->z_coords[row]);

    h00 = field->heights[row * field->columns + column];
    h10 = field->heights[row * field->columns + column + 1U];
    h01 = field->heights[(row + 1U) * field->columns + column];
    h11 = field->heights[(row + 1U) * field->columns + column + 1U];

    *height_out = (h00 * (1.0f - u) * (1.0f - v)) +
                  (h10 * u * (1.0f - v)) +
                  (h01 * (1.0f - u) * v) +
                  (h11 * u * v);
    return 1;
}


/* Original Oakvale LEV walkability raster (NVG1, 0=blocked, 1=walkable, 2=switchable). */
static int navigation_map_load(FvtNavigationMap *map,
                               const char *path,
                               const char *log_path)
{
    FILE *file = NULL;
    FvtNavigationHeader header;
    long file_size;
    uint64_t expected_size;
    uint32_t i;
    uint32_t walkable = 0U;
    uint32_t switchable = 0U;
    char message[192];

    if (map == NULL || path == NULL)
        return -1;

    memset(map, 0, sizeof(*map));
    file = fopen(path, "rb");
    if (file == NULL) {
        snprintf(message, sizeof(message), "Navigation: cannot open %s", path);
        append_runtime_log(message);
        return -1;
    }

    if (fseek(file, 0, SEEK_END) != 0 ||
        (file_size = ftell(file)) < 0 ||
        fseek(file, 0, SEEK_SET) != 0 ||
        fread(&header, sizeof(header), 1U, file) != 1U) {
        append_runtime_log("Navigation: cannot read NVG1 header.");
        goto fail;
    }

    if (memcmp(header.magic, "NVG1", 4U) != 0 ||
        header.version != 1U ||
        !isfinite(header.resolution) ||
        header.resolution <= 0.0f ||
        header.width == 0U || header.height == 0U ||
        header.width > 1024U || header.height > 1024U) {
        append_runtime_log("Navigation: unsupported NVG1 header.");
        goto fail;
    }

    expected_size = (uint64_t)sizeof(header) +
                    (uint64_t)header.width * (uint64_t)header.height;
    if (expected_size != (uint64_t)file_size) {
        append_runtime_log("Navigation: NVG1 size does not match dimensions.");
        goto fail;
    }

    map->cells = (uint8_t *)malloc((size_t)header.width * header.height);
    if (map->cells == NULL) {
        append_runtime_log("Navigation: insufficient memory for walkability grid.");
        goto fail;
    }

    if (fread(map->cells, 1U, (size_t)header.width * header.height, file) !=
        (size_t)header.width * header.height) {
        append_runtime_log("Navigation: truncated walkability grid.");
        goto fail;
    }

    for (i = 0U; i < header.width * header.height; ++i) {
        if (map->cells[i] > 2U) {
            append_runtime_log("Navigation: invalid walkability cell value.");
            goto fail;
        }
        if (map->cells[i] == 1U) ++walkable;
        else if (map->cells[i] == 2U) ++switchable;
    }

    map->width = header.width;
    map->height = header.height;
    map->resolution = header.resolution;
    map->ready = 1;

    snprintf(message, sizeof(message),
             "Navigation: OK; grid=%lux%lu resolution=%.2f walkable=%lu switchable=%lu.",
             (unsigned long)map->width, (unsigned long)map->height,
             (double)map->resolution,
             (unsigned long)walkable, (unsigned long)switchable);
    append_runtime_log(message);

    fclose(file);
    return 0;

fail:
    if (file != NULL) fclose(file);
    free(map->cells);
    memset(map, 0, sizeof(*map));
    return -1;
}

static int navigation_map_is_walkable(const FvtNavigationMap *map,
                                      GLfloat local_x,
                                      GLfloat local_z)
{
    GLfloat map_x;
    GLfloat map_y;
    int column;
    int row;
    uint8_t value;

    if (map == NULL || !map->ready)
        return 0;

    /* LEV/TNG map Y is inverted relative to the exported GLB's local Z. */
    map_x = local_x + NAV_MAP_WIDTH * 0.5f;
    map_y = NAV_MAP_HEIGHT * 0.5f - local_z;

    if (map_x < 0.0f || map_y < 0.0f ||
        map_x > NAV_MAP_WIDTH || map_y > NAV_MAP_HEIGHT)
        return 0;

    column = (int)floorf(map_x / map->resolution);
    row = (int)floorf(map_y / map->resolution);
    if (column >= (int)map->width) column = (int)map->width - 1;
    if (row >= (int)map->height) row = (int)map->height - 1;
    if (column < 0 || row < 0)
        return 0;

    value = map->cells[(size_t)row * map->width + (size_t)column];
    /* Switchable cells may become traversable when their original door/state opens. */
    return value == 1U || value == 2U;
}


static int load_scene(FvtSceneObject *scene, size_t scene_count)
{
    size_t i;
    size_t part_index;
    char message[160];

    for (i = 0U; i < scene_count; ++i) {
        for (part_index = 0U; part_index < scene[i].part_count; ++part_index) {
            FvtScenePart *part = &scene[i].parts[part_index];
            if (fvt_mesh_load(&part->mesh, part->mesh_path, LOADER_LOG) != 0)
                return -1;
            if (fvt_texture_load(&part->texture, part->texture_path, LOADER_LOG) != 0)
                return -1;
        }

        snprintf(message, sizeof(message), "Scene: loaded %s (%lu parts).",
                 scene[i].name, (unsigned long)scene[i].part_count);
        append_runtime_log(message);
    }
    return 0;
}


#define OAK2_MAX_FILE_BYTES (96U * 1024U * 1024U)
#define OAK2_MAX_OBJECTS 256U
#define OAK2_MAX_PARTS 1024U
#define OAK2_MAX_TEXTURES 256U
#define OAK2_MAX_VERTICES 65535U
#define OAK2_MAX_INDICES 1000000U
#define OAK2_MAX_TEXTURE_DIMENSION 1024U

static int scene_bundle_read(FILE *file, void *target, size_t bytes)
{
    return fread(target, 1U, bytes, file) == bytes ? 0 : -1;
}

static int scene_bundle_read_u16(FILE *file, uint16_t *value)
{
    return scene_bundle_read(file, value, sizeof(*value));
}

static int scene_bundle_read_u32(FILE *file, uint32_t *value)
{
    return scene_bundle_read(file, value, sizeof(*value));
}

static int scene_bundle_read_f32(FILE *file, GLfloat *value)
{
    return scene_bundle_read(file, value, sizeof(*value));
}

static void scene_bundle_destroy(FvtSceneBundle *bundle)
{
    uint32_t i;
    if (bundle == NULL) return;

    if (bundle->parts != NULL) {
        for (i = 0U; i < bundle->part_count; ++i) {
            FvtScenePart *part = &bundle->parts[i];
            if (part->mesh.vertex_buffer != 0U)
                glDeleteBuffers(1, &part->mesh.vertex_buffer);
            if (part->mesh.index_buffer != 0U)
                glDeleteBuffers(1, &part->mesh.index_buffer);
            free(bundle->part_names != NULL ? bundle->part_names[i] : NULL);
        }
    }

    if (bundle->textures != NULL) {
        for (i = 0U; i < bundle->texture_count; ++i) {
            if (bundle->textures[i].texture_id != 0U)
                glDeleteTextures(1, &bundle->textures[i].texture_id);
        }
    }

    if (bundle->object_names != NULL) {
        for (i = 0U; i < bundle->object_count; ++i)
            free(bundle->object_names[i]);
    }

    free(bundle->objects);
    free(bundle->parts);
    free(bundle->object_names);
    free(bundle->part_names);
    free(bundle->textures);
    memset(bundle, 0, sizeof(*bundle));
}

static int scene_bundle_load(FvtSceneBundle *bundle, const char *path)
{
    FILE *file = NULL;
    char magic[4];
    uint32_t version;
    uint32_t object_count;
    uint32_t part_count;
    uint32_t texture_count;
    uint32_t flags;
    uint32_t i;
    uint32_t next_part = 0U;
    long file_size;
    uint64_t total_texture_bytes = 0U;
    char message[192];

    if (bundle == NULL || path == NULL)
        return -1;

    memset(bundle, 0, sizeof(*bundle));
    file = fopen(path, "rb");
    if (file == NULL) {
        snprintf(message, sizeof(message), "OAK2 loader: cannot open %s", path);
        append_runtime_log(message);
        return -1;
    }

    if (fseek(file, 0, SEEK_END) != 0 ||
        (file_size = ftell(file)) < 0 ||
        fseek(file, 0, SEEK_SET) != 0 ||
        file_size < 24L || (unsigned long)file_size > OAK2_MAX_FILE_BYTES) {
        append_runtime_log("OAK2 loader: invalid file size.");
        goto fail;
    }

    if (scene_bundle_read(file, magic, sizeof(magic)) != 0 ||
        scene_bundle_read_u32(file, &version) != 0 ||
        scene_bundle_read_u32(file, &object_count) != 0 ||
        scene_bundle_read_u32(file, &part_count) != 0 ||
        scene_bundle_read_u32(file, &texture_count) != 0 ||
        scene_bundle_read_u32(file, &flags) != 0) {
        append_runtime_log("OAK2 loader: truncated package header.");
        goto fail;
    }
    (void)flags;

    if (memcmp(magic, "OAK2", 4U) != 0 || version != 1U ||
        object_count == 0U || object_count > OAK2_MAX_OBJECTS ||
        part_count == 0U || part_count > OAK2_MAX_PARTS ||
        texture_count == 0U || texture_count > OAK2_MAX_TEXTURES) {
        append_runtime_log("OAK2 loader: unsupported magic, version or counts.");
        goto fail;
    }

    bundle->object_count = object_count;
    bundle->part_count = part_count;
    bundle->texture_count = texture_count;
    bundle->objects = (FvtSceneObject *)calloc(object_count, sizeof(FvtSceneObject));
    bundle->parts = (FvtScenePart *)calloc(part_count, sizeof(FvtScenePart));
    bundle->object_names = (char **)calloc(object_count, sizeof(char *));
    bundle->part_names = (char **)calloc(part_count, sizeof(char *));
    bundle->textures = (FvtTexture *)calloc(texture_count, sizeof(FvtTexture));
    if (bundle->objects == NULL || bundle->parts == NULL ||
        bundle->object_names == NULL || bundle->part_names == NULL ||
        bundle->textures == NULL) {
        append_runtime_log("OAK2 loader: out of memory for package tables.");
        goto fail;
    }

    /* Texture table comes first and each unique RGBA payload is stored once. */
    for (i = 0U; i < texture_count; ++i) {
        uint32_t width;
        uint32_t height;
        uint64_t pixel_bytes;
        unsigned char *pixels;
        GLenum gl_error;

        if (scene_bundle_read_u32(file, &width) != 0 ||
            scene_bundle_read_u32(file, &height) != 0) {
            append_runtime_log("OAK2 loader: truncated texture header.");
            goto fail;
        }

        if (width == 0U || height == 0U ||
            width > OAK2_MAX_TEXTURE_DIMENSION ||
            height > OAK2_MAX_TEXTURE_DIMENSION) {
            append_runtime_log("OAK2 loader: invalid texture dimensions.");
            goto fail;
        }

        pixel_bytes = (uint64_t)width * (uint64_t)height * 4U;
        total_texture_bytes += pixel_bytes;
        if (pixel_bytes > 4U * 1024U * 1024U ||
            total_texture_bytes > 64U * 1024U * 1024U) {
            append_runtime_log("OAK2 loader: texture memory budget exceeded.");
            goto fail;
        }

        pixels = (unsigned char *)malloc((size_t)pixel_bytes);
        if (pixels == NULL) {
            append_runtime_log("OAK2 loader: insufficient memory for RGBA texture.");
            goto fail;
        }
        if (scene_bundle_read(file, pixels, (size_t)pixel_bytes) != 0) {
            free(pixels);
            append_runtime_log("OAK2 loader: truncated texture pixels.");
            goto fail;
        }

        glGenTextures(1, &bundle->textures[i].texture_id);
        glBindTexture(GL_TEXTURE_2D, bundle->textures[i].texture_id);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                     (GLsizei)width, (GLsizei)height, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, pixels);
        glBindTexture(GL_TEXTURE_2D, 0);
        gl_error = glGetError();
        free(pixels);

        if (bundle->textures[i].texture_id == 0U || gl_error != GL_NO_ERROR) {
            snprintf(message, sizeof(message),
                     "OAK2 loader: texture upload failed at index %lu (GL 0x%04x).",
                     (unsigned long)i, (unsigned int)gl_error);
            append_runtime_log(message);
            goto fail;
        }

        bundle->textures[i].width = width;
        bundle->textures[i].height = height;
    }

    for (i = 0U; i < object_count; ++i) {
        FvtSceneObject *object = &bundle->objects[i];
        uint16_t name_length;
        uint16_t object_parts;

        if (scene_bundle_read_f32(file, &object->x) != 0 ||
            scene_bundle_read_f32(file, &object->y) != 0 ||
            scene_bundle_read_f32(file, &object->z) != 0 ||
            scene_bundle_read_u16(file, &name_length) != 0 ||
            scene_bundle_read_u16(file, &object_parts) != 0 ||
            name_length == 0U || name_length > 255U ||
            object_parts == 0U || object_parts > part_count - next_part ||
            !isfinite(object->x) || !isfinite(object->y) || !isfinite(object->z)) {
            append_runtime_log("OAK2 loader: invalid scene object header.");
            goto fail;
        }

        bundle->object_names[i] = (char *)calloc((size_t)name_length + 1U, 1U);
        if (bundle->object_names[i] == NULL ||
            scene_bundle_read(file, bundle->object_names[i], name_length) != 0) {
            append_runtime_log("OAK2 loader: truncated scene object name.");
            goto fail;
        }
        object->name = bundle->object_names[i];
        object->parts = &bundle->parts[next_part];
        object->part_count = object_parts;

        for (uint32_t local_part = 0U; local_part < object_parts; ++local_part) {
            FvtScenePart *part = &bundle->parts[next_part];
            FvtMesh *mesh = &part->mesh;
            uint32_t vertex_count;
            uint32_t index_count;
            uint32_t alpha_mode;
            GLfloat alpha_cutoff;
            uint16_t material_name_length;
            uint32_t texture_index;
            FvtVertex *vertices = NULL;
            uint16_t *indices = NULL;
            uint32_t vertex_index;
            uint32_t index_index;
            char *material_name = NULL;

            if (scene_bundle_read_u32(file, &vertex_count) != 0 ||
                scene_bundle_read_u32(file, &index_count) != 0 ||
                scene_bundle_read_u32(file, &alpha_mode) != 0 ||
                scene_bundle_read_f32(file, &alpha_cutoff) != 0 ||
                scene_bundle_read_u16(file, &material_name_length) != 0 ||
                scene_bundle_read_u32(file, &texture_index) != 0) {
                append_runtime_log("OAK2 loader: truncated material/part header.");
                goto fail;
            }

            if (vertex_count == 0U || vertex_count > OAK2_MAX_VERTICES ||
                index_count == 0U || index_count > OAK2_MAX_INDICES ||
                (index_count % 3U) != 0U || alpha_mode > FVT_ALPHA_BLEND ||
                !isfinite(alpha_cutoff) || alpha_cutoff < 0.0f || alpha_cutoff > 1.0f ||
                material_name_length == 0U || material_name_length > 255U ||
                texture_index >= texture_count) {
                append_runtime_log("OAK2 loader: invalid part counts, material or texture reference.");
                goto fail;
            }

            material_name = (char *)calloc((size_t)material_name_length + 1U, 1U);
            vertices = (FvtVertex *)malloc((size_t)vertex_count * sizeof(FvtVertex));
            indices = (uint16_t *)malloc((size_t)index_count * sizeof(uint16_t));
            if (material_name == NULL || vertices == NULL || indices == NULL) {
                free(material_name);
                free(vertices);
                free(indices);
                append_runtime_log("OAK2 loader: insufficient memory for mesh part.");
                goto fail;
            }

            if (scene_bundle_read(file, material_name, material_name_length) != 0 ||
                scene_bundle_read(file, vertices, (size_t)vertex_count * sizeof(FvtVertex)) != 0 ||
                scene_bundle_read(file, indices, (size_t)index_count * sizeof(uint16_t)) != 0) {
                free(material_name);
                free(vertices);
                free(indices);
                append_runtime_log("OAK2 loader: truncated scene mesh data.");
                goto fail;
            }
            bundle->part_names[next_part] = material_name;
            part->mesh_path = NULL;
            part->texture_path = material_name;
            part->alpha_mode = (FvtAlphaMode)alpha_mode;
            part->alpha_cutoff = alpha_cutoff;
            part->texture = bundle->textures[texture_index];

            mesh->header.version = 1U;
            mesh->header.header_size = sizeof(FvtHeader);
            mesh->header.vertex_count = vertex_count;
            mesh->header.index_count = index_count;
            mesh->header.vertex_stride = sizeof(FvtVertex);
            mesh->header.index_size = sizeof(uint16_t);
            mesh->header.flags = 0U;
            memcpy(mesh->header.magic, "FVT1", 4U);
            for (unsigned int axis = 0U; axis < 3U; ++axis) {
                mesh->header.bounds_min[axis] = 3.402823466e+38F;
                mesh->header.bounds_max[axis] = -3.402823466e+38F;
            }

            for (vertex_index = 0U; vertex_index < vertex_count; ++vertex_index) {
                const GLfloat *attributes = (const GLfloat *)&vertices[vertex_index];
                unsigned int attribute_index;
                for (attribute_index = 0U; attribute_index < 12U; ++attribute_index) {
                    if (!isfinite(attributes[attribute_index])) {
                        free(vertices);
                        free(indices);
                        append_runtime_log("OAK2 loader: non-finite scene vertex attribute.");
                        goto fail;
                    }
                }
                for (unsigned int axis = 0U; axis < 3U; ++axis) {
                    const GLfloat value = vertices[vertex_index].position[axis];
                    if (value < mesh->header.bounds_min[axis])
                        mesh->header.bounds_min[axis] = value;
                    if (value > mesh->header.bounds_max[axis])
                        mesh->header.bounds_max[axis] = value;
                }
            }

            for (index_index = 0U; index_index < index_count; ++index_index) {
                if ((uint32_t)indices[index_index] >= vertex_count) {
                    free(vertices);
                    free(indices);
                    append_runtime_log("OAK2 loader: mesh index outside vertex array.");
                    goto fail;
                }
            }

            glGenBuffers(1, &mesh->vertex_buffer);
            glBindBuffer(GL_ARRAY_BUFFER, mesh->vertex_buffer);
            glBufferData(GL_ARRAY_BUFFER,
                         (GLsizeiptr)((size_t)vertex_count * sizeof(FvtVertex)),
                         vertices, GL_STATIC_DRAW);
            glGenBuffers(1, &mesh->index_buffer);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->index_buffer);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                         (GLsizeiptr)((size_t)index_count * sizeof(uint16_t)),
                         indices, GL_STATIC_DRAW);
            free(vertices);
            free(indices);

            if (mesh->vertex_buffer == 0U || mesh->index_buffer == 0U) {
                append_runtime_log("OAK2 loader: failed to allocate scene VBO/EBO.");
                goto fail;
            }

            mesh->index_count = (GLsizei)index_count;
            ++next_part;
        }
    }

    if (next_part != part_count || fgetc(file) != EOF) {
        append_runtime_log("OAK2 loader: package part count mismatch or trailing bytes.");
        goto fail;
    }

    fclose(file);
    snprintf(message, sizeof(message),
             "OAK2 loader: OK; objects=%lu parts=%lu textures=%lu; RGBA bytes=%llu.",
             (unsigned long)object_count, (unsigned long)part_count,
             (unsigned long)texture_count,
             (unsigned long long)total_texture_bytes);
    append_runtime_log(message);
    return 0;

fail:
    if (file != NULL) fclose(file);
    scene_bundle_destroy(bundle);
    return -1;
}


static void camera_apply_view(const FvtCamera *camera)
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -camera->distance);
    glRotatef(camera->pitch, 1.0f, 0.0f, 0.0f);
    glRotatef(camera->yaw, 0.0f, 1.0f, 0.0f);
    glTranslatef(-camera->target_x * TERRAIN_SCALE,
                 -camera->target_y * TERRAIN_SCALE,
                 -camera->target_z * TERRAIN_SCALE);
}

static void draw_part(const FvtScenePart *part,
                      const FvtSceneObject *object,
                      const FvtCamera *camera)
{
    const FvtMesh *mesh = &part->mesh;
    const FvtTexture *texture = &part->texture;

    camera_apply_view(camera);
    glTranslatef(object->x * TERRAIN_SCALE,
                 object->y * TERRAIN_SCALE,
                 object->z * TERRAIN_SCALE);
    glScalef(TERRAIN_SCALE, TERRAIN_SCALE, TERRAIN_SCALE);

    switch (part->alpha_mode) {
    case FVT_ALPHA_MASK:
        glDisable(GL_BLEND);
        glEnable(GL_ALPHA_TEST);
        glAlphaFunc(GL_GEQUAL, part->alpha_cutoff);
        glDepthMask(GL_TRUE);
        break;
    case FVT_ALPHA_BLEND:
        glDisable(GL_ALPHA_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        break;
    case FVT_ALPHA_OPAQUE:
    default:
        glDisable(GL_ALPHA_TEST);
        glDisable(GL_BLEND);
        glDepthMask(GL_TRUE);
        break;
    }

    glBindTexture(GL_TEXTURE_2D, texture->texture_id);
    glBindBuffer(GL_ARRAY_BUFFER, mesh->vertex_buffer);
    glVertexPointer(3, GL_FLOAT, sizeof(FvtVertex),
                    BUFFER_OFFSET(offsetof(FvtVertex, position)));
    glTexCoordPointer(2, GL_FLOAT, sizeof(FvtVertex),
                      BUFFER_OFFSET(offsetof(FvtVertex, uv)));
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->index_buffer);
    glDrawElements(GL_TRIANGLES, mesh->index_count, GL_UNSIGNED_SHORT,
                   BUFFER_OFFSET(0));

    glDepthMask(GL_TRUE);
    glDisable(GL_ALPHA_TEST);
    glDisable(GL_BLEND);
}

static void draw_scene(const FvtSceneObject *scene,
                       size_t scene_count,
                       const FvtCamera *camera)
{
    size_t i;
    size_t part_index;

    for (i = 0U; i < scene_count; ++i) {
        for (part_index = 0U; part_index < scene[i].part_count; ++part_index)
            draw_part(&scene[i].parts[part_index], &scene[i], camera);
    }
}

static void player_reset(FvtPlayer *player)
{
    GLfloat ground_height = 0.0f;

    memset(player, 0, sizeof(*player));
    player->x = PLAYER_START_X;
    player->z = PLAYER_START_Z;
    if (height_field_sample(&g_height_field, player->x, player->z,
                            &ground_height)) {
        player->y = ground_height;
        player->grounded = 1;
    }
    player->yaw = 0.0f;
    if (!navigation_map_is_walkable(&g_navigation_map, player->x, player->z))
        append_runtime_log("Player warning: original StartOakValeHSP spawn is not walkable in the loaded state.");
    append_runtime_log("Player: spawned at original TNG marker StartOakValeHSP (pre-attack Oakvale).");
}

static int player_update(FvtPlayer *player,
                         const FvtCamera *camera,
                         const SceCtrlData *pad)
{
    const GLfloat dt = FRAME_SECONDS;
    const uint32_t pressed = pad->buttons & ~player->previous_buttons;
    GLfloat input_x = stick_axis(pad->lx);
    GLfloat input_forward = -stick_axis(pad->ly);
    GLfloat input_length = sqrtf(input_x * input_x +
                                 input_forward * input_forward);
    GLfloat move_x = 0.0f;
    GLfloat move_z = 0.0f;
    GLfloat ground_height = player->y;
    GLfloat speed = PLAYER_WALK_SPEED;
    int on_ground;

    if ((pressed & SCE_CTRL_TRIANGLE) != 0U) {
        player_reset(player);
        player->previous_buttons = pad->buttons;
        return 1;
    }

    if (input_length > 1.0f) {
        input_x /= input_length;
        input_forward /= input_length;
    }

    player->input_amount = input_length;
    if (input_length > 0.01f) {
        const GLfloat yaw_radians = camera->yaw * (PI_F / 180.0f);
        const GLfloat sine_yaw = sinf(yaw_radians);
        const GLfloat cosine_yaw = cosf(yaw_radians);

        move_x = sine_yaw * input_forward + cosine_yaw * input_x;
        move_z = -cosine_yaw * input_forward + sine_yaw * input_x;
        player->yaw = -atan2f(move_x, -move_z) * RAD_TO_DEG;
        player->moving = 1;
        if ((pad->buttons & SCE_CTRL_SQUARE) != 0U)
            speed = PLAYER_RUN_SPEED;
        else if (input_length > 0.72f)
            speed = PLAYER_JOG_SPEED;
    } else {
        player->moving = 0;
    }

    if (input_length > 0.01f) {
        GLfloat next_x = player->x + move_x * speed * dt;
        GLfloat candidate_ground;

        if (height_field_sample(&g_height_field, next_x, player->z,
                                &candidate_ground) &&
            navigation_map_is_walkable(&g_navigation_map, next_x, player->z)) {
            player->x = next_x;
        }

        {
            GLfloat next_z = player->z + move_z * speed * dt;
            if (height_field_sample(&g_height_field, player->x, next_z,
                                    &candidate_ground) &&
                navigation_map_is_walkable(&g_navigation_map, player->x, next_z)) {
                player->z = next_z;
            }
        }
    }

    if (!height_field_sample(&g_height_field, player->x, player->z,
                             &ground_height))
        ground_height = player->y;

    on_ground = (player->y <= ground_height + 0.25f &&
                 player->vertical_velocity <= 0.0f);

    if ((pressed & SCE_CTRL_CROSS) != 0U && on_ground) {
        player->vertical_velocity = PLAYER_JUMP_SPEED;
        on_ground = 0;
    }

    if (!on_ground) {
        player->vertical_velocity -= PLAYER_GRAVITY * dt;
        player->y += player->vertical_velocity * dt;
        if (player->y <= ground_height) {
            player->y = ground_height;
            player->vertical_velocity = 0.0f;
            on_ground = 1;
        }
    } else {
        player->y = ground_height;
        player->vertical_velocity = 0.0f;
    }

    player->grounded = on_ground;
    player->previous_buttons = pad->buttons;
    return 0;
}

static void camera_reset(FvtCamera *camera, const FvtPlayer *player)
{
    camera->target_x = player->x;
    camera->target_y = player->y + 7.0f;
    camera->target_z = player->z;
    camera->yaw = 0.0f;
    camera->pitch = 15.0f;
    camera->distance = 4.2f;
    camera->height = 7.0f;
}

static void camera_update(FvtCamera *camera,
                          const FvtPlayer *player,
                          const SceCtrlData *pad)
{
    const GLfloat dt = FRAME_SECONDS;
    const GLfloat right_x = stick_axis(pad->rx);
    const GLfloat right_y = stick_axis(pad->ry);

    camera->yaw += right_x * CAMERA_ORBIT_SPEED * dt;
    if (camera->yaw > 360.0f) camera->yaw -= 360.0f;
    if (camera->yaw < -360.0f) camera->yaw += 360.0f;
    camera->pitch = clampf(camera->pitch + right_y * CAMERA_PITCH_SPEED * dt,
                           8.0f, 52.0f);

    if ((pad->buttons & SCE_CTRL_LTRIGGER) != 0U)
        camera->distance -= CAMERA_ZOOM_SPEED * dt;
    if ((pad->buttons & SCE_CTRL_RTRIGGER) != 0U)
        camera->distance += CAMERA_ZOOM_SPEED * dt;
    if ((pad->buttons & SCE_CTRL_UP) != 0U)
        camera->height += 12.0f * dt;
    if ((pad->buttons & SCE_CTRL_DOWN) != 0U)
        camera->height -= 12.0f * dt;

    camera->distance = clampf(camera->distance, 1.8f, 8.0f);
    camera->height = clampf(camera->height, 4.0f, 14.0f);

    camera->target_x += (player->x - camera->target_x) * CAMERA_FOLLOW_SMOOTH;
    camera->target_y += ((player->y + camera->height) - camera->target_y) *
                        CAMERA_FOLLOW_SMOOTH;
    camera->target_z += (player->z - camera->target_z) * CAMERA_FOLLOW_SMOOTH;
}

static int animation_for_player(const FvtPlayer *player, uint32_t buttons)
{
    if (!player->grounded) return g_anim_jump;
    if (!player->moving) return g_anim_idle;
    if ((buttons & SCE_CTRL_SQUARE) != 0U) return g_anim_run;
    if (player->input_amount < 0.62f) return g_anim_walk;
    return g_anim_jog;
}

static void draw_hero(const FvtPlayer *player,
                      const FvtCamera *camera,
                      uint32_t buttons)
{
    int animation = animation_for_player(player, buttons);
    GLfloat dt = FRAME_SECONDS;

    if (animation < 0) animation = g_anim_idle;
    if (animation != g_last_animation) {
        g_animation_time = 0.0f;
        g_last_animation = animation;
    } else {
        g_animation_time += dt;
    }

    camera_apply_view(camera);
    glTranslatef(player->x * TERRAIN_SCALE,
                 player->y * TERRAIN_SCALE,
                 player->z * TERRAIN_SCALE);
    if (g_hero.implementation != NULL)
        (void)fch_character_draw(&g_hero, animation, g_animation_time,
                                 player->yaw, HERO_MODEL_SCALE);
}

static void show_load_error(void)
{
    glClearColor(0.42f, 0.025f, 0.035f, 1.0f);
    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        vglSwapBuffers(GL_FALSE);
    }
}

int main(void)
{
    FvtCamera camera;
    FvtPlayer player;
    SceCtrlData pad;

    reset_runtime_log();
    (void)vglInit(0x800000);
    vglWaitVblankStart(GL_TRUE);
    glViewport(0, 0, 960, 544);
    glClearDepth(1.0);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDisable(GL_CULL_FACE);

    if (load_scene(g_scene, SCENE_OBJECT_COUNT) != 0)
        show_load_error();

    if (height_field_load(&g_height_field,
                           "ux0:data/StartOakValeWest_terrain.fvt") != 0)
        show_load_error();

    if (navigation_map_load(&g_navigation_map,
                            "ux0:data/StartOakValeWest_Q_NewOakValeIntro_PreAttack_layer0_halfunit.nvg",
                            LOADER_LOG) != 0)
        show_load_error();

    if (scene_bundle_load(&g_oakvale_chunk,
                          "ux0:data/StartOakVale_HSP_scene.oak") != 0)
        show_load_error();

    if (fch_character_load(&g_hero, "ux0:data/StartOakValeYoungHero.fch",
                           LOADER_LOG) != 0)
        show_load_error();

    g_anim_idle = fch_character_find_animation(&g_hero, "ANIM_HERO_IDLE");
    g_anim_walk = fch_character_find_animation(&g_hero, "ANIM_HERO_WALK");
    g_anim_jog = fch_character_find_animation(&g_hero, "ANIM_HERO_JOG");
    g_anim_run = fch_character_find_animation(&g_hero, "ANIM_HERO_RUN");
    g_anim_jump = fch_character_find_animation(&g_hero, "ANIM_HERO_RUN_JUMP_01");
    if (g_anim_idle < 0 || g_anim_walk < 0 || g_anim_jog < 0 ||
        g_anim_run < 0 || g_anim_jump < 0) {
        append_runtime_log("Hero animation selection failed.");
        show_load_error();
    }

    if (sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG) < 0)
        append_runtime_log("Controller warning: analog sampling mode unavailable.");

    player_reset(&player);
    camera_reset(&camera, &player);
    append_runtime_log("Original Oakvale intro slice: StartOakValeHSP spawn and pre-attack LEV navigation. Left stick move; right stick camera; CROSS jump; SQUARE run; L/R zoom; Triangle respawn.");
    if (!g_height_field.ready)
        append_runtime_log("Gameplay warning: terrain grounding is using the flat fallback.");

    glClearColor(0.035f, 0.055f, 0.085f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-0.745f, 0.745f, -0.419f, 0.419f, 0.05f, 60.0f);
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    memset(&pad, 0, sizeof(pad));

    for (;;) {
        if (sceCtrlPeekBufferPositive(0, &pad, 1) > 0) {
            if (player_update(&player, &camera, &pad) != 0) {
                camera_reset(&camera, &player);
            }
            camera_update(&camera, &player, &pad);
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        draw_scene(g_scene, SCENE_OBJECT_COUNT, &camera);
        draw_scene(g_oakvale_chunk.objects, g_oakvale_chunk.object_count, &camera);
        draw_hero(&player, &camera, pad.buttons);
        vglSwapBuffers(GL_TRUE);
    }

    return 0;
}
