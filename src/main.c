#include <vitaGL.h>
#include <psp2/ctrl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "fvt_mesh.h"
#include "fvt_texture.h"

#define LOADER_LOG "ux0:data/FableVita_loader.log"
#define BUFFER_OFFSET(bytes) ((const void *)(uintptr_t)(bytes))
#define TERRAIN_SCALE 0.10f

#define CAMERA_DEFAULT_PITCH    45.0f
#define CAMERA_DEFAULT_DISTANCE 19.0f
#define CAMERA_FRAME_SECONDS    (1.0f / 60.0f)
#define CAMERA_PAN_SPEED        42.0f
#define CAMERA_ORBIT_SPEED      65.0f
#define CAMERA_PITCH_SPEED      50.0f
#define CAMERA_ZOOM_SPEED       8.0f
#define CAMERA_FOCUS_Y_SPEED    18.0f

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
} FvtCamera;

/* A part is one FVT primitive paired with the texture of its glTF material. */
typedef struct {
    const char *mesh_path;
    const char *texture_path;
    FvtMesh mesh;
    FvtTexture texture;
    FvtAlphaMode alpha_mode;
    GLfloat alpha_cutoff;
} FvtScenePart;

/*
 * A scene object can contain any number of independently textured parts.
 * Every part belonging to one object is converted around the same world origin,
 * so all of them share the same object transform on the Vita.
 */
typedef struct {
    const char *name;
    GLfloat x;
    GLfloat y;
    GLfloat z;
    uint32_t focus_button;
    GLfloat focus_distance;
    FvtScenePart *parts;
    size_t part_count;
} FvtSceneObject;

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
    {
        "Oakvale terrain", 0.0f, 0.0f, 0.0f, 0U, 19.0f,
        g_terrain_parts, sizeof(g_terrain_parts) / sizeof(g_terrain_parts[0])
    },
    {
        "Oakvale rock", -48.0585077f, -4.3792631f, 5.8594452f,
        SCE_CTRL_SQUARE, 4.8f,
        g_rock_parts, sizeof(g_rock_parts) / sizeof(g_rock_parts[0])
    },
    {
        "Oakvale bench", 15.7943438f, -12.4484792f, -20.8105115f,
        SCE_CTRL_CIRCLE, 4.8f,
        g_bench_parts, sizeof(g_bench_parts) / sizeof(g_bench_parts[0])
    },
    {
        "Oakvale trader bridge", 23.5423642f, -4.1563283f, -36.7222434f,
        SCE_CTRL_CROSS, 9.0f,
        g_bridge_parts, sizeof(g_bridge_parts) / sizeof(g_bridge_parts[0])
    },
    {
        "Oakvale house 02", -41.2300000f, -0.6507262f, -5.9750000f,
        SCE_CTRL_START, 14.0f,
        g_house02_parts, sizeof(g_house02_parts) / sizeof(g_house02_parts[0])
    }
};

#define SCENE_OBJECT_COUNT (sizeof(g_scene) / sizeof(g_scene[0]))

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

static void camera_reset(FvtCamera *camera)
{
    camera->target_x = 0.0f;
    camera->target_y = 0.0f;
    camera->target_z = 0.0f;
    camera->yaw = 0.0f;
    camera->pitch = CAMERA_DEFAULT_PITCH;
    camera->distance = CAMERA_DEFAULT_DISTANCE;
}

static void camera_focus_object(FvtCamera *camera, const FvtSceneObject *object)
{
    camera->target_x = object->x;
    camera->target_y = object->y;
    camera->target_z = object->z;
    camera->yaw = 0.0f;
    camera->pitch = 42.0f;
    camera->distance = object->focus_distance;
}

static void camera_update(FvtCamera *camera,
                          const SceCtrlData *pad,
                          const FvtSceneObject *scene,
                          size_t scene_count)
{
    const GLfloat dt = CAMERA_FRAME_SECONDS;
    const GLfloat left_x = stick_axis(pad->lx);
    const GLfloat left_y = stick_axis(pad->ly);
    const GLfloat right_x = stick_axis(pad->rx);
    const GLfloat right_y = stick_axis(pad->ry);
    size_t i;

    if ((pad->buttons & SCE_CTRL_TRIANGLE) != 0U) {
        camera_reset(camera);
        return;
    }

    for (i = 0; i < scene_count; ++i) {
        if (scene[i].focus_button != 0U &&
            (pad->buttons & scene[i].focus_button) != 0U) {
            camera_focus_object(camera, &scene[i]);
            return;
        }
    }

    camera->target_x += left_x * CAMERA_PAN_SPEED * dt;
    camera->target_z -= left_y * CAMERA_PAN_SPEED * dt;
    camera->yaw += right_x * CAMERA_ORBIT_SPEED * dt;
    camera->pitch -= right_y * CAMERA_PITCH_SPEED * dt;

    if ((pad->buttons & SCE_CTRL_LTRIGGER) != 0U)
        camera->distance -= CAMERA_ZOOM_SPEED * dt;
    if ((pad->buttons & SCE_CTRL_RTRIGGER) != 0U)
        camera->distance += CAMERA_ZOOM_SPEED * dt;
    if ((pad->buttons & SCE_CTRL_UP) != 0U)
        camera->target_y += CAMERA_FOCUS_Y_SPEED * dt;
    if ((pad->buttons & SCE_CTRL_DOWN) != 0U)
        camera->target_y -= CAMERA_FOCUS_Y_SPEED * dt;

    camera->target_x = clampf(camera->target_x, -64.0f, 64.0f);
    camera->target_y = clampf(camera->target_y, -22.6f, 22.6f);
    camera->target_z = clampf(camera->target_z, -112.0f, 112.0f);
    camera->pitch = clampf(camera->pitch, 18.0f, 78.0f);
    camera->distance = clampf(camera->distance, 4.0f, 48.0f);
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

static void show_load_error(void)
{
    glClearColor(0.42f, 0.025f, 0.035f, 1.0f);
    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        vglSwapBuffers(GL_FALSE);
    }
}

static int load_scene(FvtSceneObject *scene, size_t scene_count)
{
    size_t i;
    size_t part_index;
    char message[160];

    for (i = 0; i < scene_count; ++i) {
        for (part_index = 0; part_index < scene[i].part_count; ++part_index) {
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

static void draw_part(const FvtScenePart *part,
                      const FvtSceneObject *object,
                      const FvtCamera *camera)
{
    const FvtMesh *mesh = &part->mesh;
    const FvtTexture *texture = &part->texture;

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -camera->distance);
    glRotatef(camera->pitch, 1.0f, 0.0f, 0.0f);
    glRotatef(camera->yaw, 0.0f, 1.0f, 0.0f);
    glTranslatef(-camera->target_x, -camera->target_y, -camera->target_z);
    glTranslatef(object->x, object->y, object->z);
    glScalef(TERRAIN_SCALE, TERRAIN_SCALE, TERRAIN_SCALE);

    switch (part->alpha_mode) {
    case FVT_ALPHA_MASK:
        glDisable(GL_BLEND);
        glEnable(GL_ALPHA_TEST);
        glAlphaFunc(GL_GREATER, part->alpha_cutoff);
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

    /* Do not leak material state into the next part of the static scene. */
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

    for (i = 0; i < scene_count; ++i) {
        for (part_index = 0; part_index < scene[i].part_count; ++part_index)
            draw_part(&scene[i].parts[part_index], &scene[i], camera);
    }
}

int main(void)
{
    FvtCamera camera;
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

    camera_reset(&camera);
    if (sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG) < 0)
        append_runtime_log("Controller warning: analog sampling mode unavailable.");
    append_runtime_log("Camera: left stick pan; right stick orbit; L2/R2 zoom; D-pad up/down focus height; TRIANGLE reset; SQUARE rock; CIRCLE bench; CROSS trader bridge; START house 02.");

    glClearColor(0.035f, 0.055f, 0.085f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-0.745f, 0.745f, -0.419f, 0.419f, 1.0f, 300.0f);
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);

    for (;;) {
        if (sceCtrlPeekBufferPositive(0, &pad, 1) > 0)
            camera_update(&camera, &pad, g_scene, SCENE_OBJECT_COUNT);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        draw_scene(g_scene, SCENE_OBJECT_COUNT, &camera);
        vglSwapBuffers(GL_TRUE);
    }

    return 0;
}
