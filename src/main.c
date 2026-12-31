#include <vitaGL.h>
#include <psp2/ctrl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "fvt_mesh.h"
#include "fvt_texture.h"

#define TERRAIN_FILE "ux0:data/StartOakValeWest_terrain.fvt"
#define TEXTURE_FILE "ux0:data/StartOakValeWest_terrain.ftx"
#define ROCK_FILE    "ux0:data/StartOakValeWest_rock.fvt"
#define ROCK_TEXTURE_FILE "ux0:data/StartOakValeWest_rock.ftx"
#define BENCH_FILE   "ux0:data/StartOakValeWest_bench.fvt"
#define BENCH_TEXTURE_FILE "ux0:data/StartOakValeWest_bench.ftx"
#define LOADER_LOG   "ux0:data/FableVita_loader.log"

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

/* Object centers in FVT terrain-local world units, from local GLB reports. */
#define ROCK_CENTER_X  (-48.0585077f)
#define ROCK_CENTER_Y  (-4.3792631f)
#define ROCK_CENTER_Z  (5.8594452f)

#define BENCH_CENTER_X (15.7943438f)
#define BENCH_CENTER_Y (-12.4484792f)
#define BENCH_CENTER_Z (-20.8105115f)

typedef struct {
    GLfloat target_x;
    GLfloat target_y;
    GLfloat target_z;
    GLfloat yaw;
    GLfloat pitch;
    GLfloat distance;
} FvtCamera;

static GLfloat clampf(GLfloat value, GLfloat minimum, GLfloat maximum)
{
    if (value < minimum) {
        return minimum;
    }
    if (value > maximum) {
        return maximum;
    }
    return value;
}

static GLfloat stick_axis(uint8_t raw_value)
{
    const GLfloat deadzone = 0.18f;
    GLfloat value = ((GLfloat)raw_value - 128.0f) / 127.0f;

    if (value > -deadzone && value < deadzone) {
        return 0.0f;
    }
    if (value > 0.0f) {
        return (value - deadzone) / (1.0f - deadzone);
    }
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

static void camera_focus_rock(FvtCamera *camera)
{
    camera->target_x = ROCK_CENTER_X;
    camera->target_y = ROCK_CENTER_Y;
    camera->target_z = ROCK_CENTER_Z;
    camera->yaw = 0.0f;
    camera->pitch = 42.0f;
    camera->distance = 4.8f;
}

static void camera_focus_bench(FvtCamera *camera)
{
    camera->target_x = BENCH_CENTER_X;
    camera->target_y = BENCH_CENTER_Y;
    camera->target_z = BENCH_CENTER_Z;
    camera->yaw = 0.0f;
    camera->pitch = 42.0f;
    camera->distance = 4.8f;
}

static void camera_update(FvtCamera *camera, const SceCtrlData *pad)
{
    const GLfloat dt = CAMERA_FRAME_SECONDS;
    const GLfloat left_x = stick_axis(pad->lx);
    const GLfloat left_y = stick_axis(pad->ly);
    const GLfloat right_x = stick_axis(pad->rx);
    const GLfloat right_y = stick_axis(pad->ry);

    if ((pad->buttons & SCE_CTRL_TRIANGLE) != 0U) {
        camera_reset(camera);
        return;
    }
    if ((pad->buttons & SCE_CTRL_SQUARE) != 0U) {
        camera_focus_rock(camera);
        return;
    }
    if ((pad->buttons & SCE_CTRL_CIRCLE) != 0U) {
        camera_focus_bench(camera);
        return;
    }

    /* The FVT mesh is centered; pan the camera's focus across its local bounds. */
    camera->target_x += left_x * CAMERA_PAN_SPEED * dt;
    camera->target_z -= left_y * CAMERA_PAN_SPEED * dt;

    camera->yaw += right_x * CAMERA_ORBIT_SPEED * dt;
    camera->pitch -= right_y * CAMERA_PITCH_SPEED * dt;

    if ((pad->buttons & SCE_CTRL_LTRIGGER) != 0U) {
        camera->distance -= CAMERA_ZOOM_SPEED * dt;
    }
    if ((pad->buttons & SCE_CTRL_RTRIGGER) != 0U) {
        camera->distance += CAMERA_ZOOM_SPEED * dt;
    }

    if ((pad->buttons & SCE_CTRL_UP) != 0U) {
        camera->target_y += CAMERA_FOCUS_Y_SPEED * dt;
    }
    if ((pad->buttons & SCE_CTRL_DOWN) != 0U) {
        camera->target_y -= CAMERA_FOCUS_Y_SPEED * dt;
    }

    camera->target_x = clampf(camera->target_x, -64.0f, 64.0f);
    camera->target_y = clampf(camera->target_y, -22.6f, 22.6f);
    camera->target_z = clampf(camera->target_z, -112.0f, 112.0f);
    camera->pitch = clampf(camera->pitch, 18.0f, 78.0f);
    camera->distance = clampf(camera->distance, 4.0f, 36.0f);
}

static void reset_runtime_log(void)
{
    FILE *log_file = fopen(LOADER_LOG, "w");

    if (log_file != NULL) {
        fclose(log_file);
    }
}

static void append_runtime_log(const char *message)
{
    FILE *log_file = fopen(LOADER_LOG, "a");

    if (log_file == NULL) {
        return;
    }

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

static void draw_mesh(const FvtMesh *mesh,
                      const FvtTexture *texture,
                      const FvtCamera *camera,
                      GLfloat offset_x,
                      GLfloat offset_y,
                      GLfloat offset_z)
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -camera->distance);
    glRotatef(camera->pitch, 1.0f, 0.0f, 0.0f);
    glRotatef(camera->yaw, 0.0f, 1.0f, 0.0f);
    glTranslatef(-camera->target_x, -camera->target_y, -camera->target_z);
    glTranslatef(offset_x, offset_y, offset_z);
    glScalef(TERRAIN_SCALE, TERRAIN_SCALE, TERRAIN_SCALE);

    glBindTexture(GL_TEXTURE_2D, texture->texture_id);

    glBindBuffer(GL_ARRAY_BUFFER, mesh->vertex_buffer);
    glVertexPointer(3, GL_FLOAT, sizeof(FvtVertex),
                    BUFFER_OFFSET(offsetof(FvtVertex, position)));
    glTexCoordPointer(2, GL_FLOAT, sizeof(FvtVertex),
                      BUFFER_OFFSET(offsetof(FvtVertex, uv)));

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->index_buffer);
    glDrawElements(GL_TRIANGLES, mesh->index_count, GL_UNSIGNED_SHORT,
                   BUFFER_OFFSET(0));
}

int main(void)
{
    FvtMesh terrain;
    FvtMesh rock;
    FvtMesh bench;
    FvtTexture terrain_texture;
    FvtTexture rock_texture;
    FvtTexture bench_texture;
    FvtCamera camera;
    SceCtrlData pad;

    reset_runtime_log();

    /* The return value is a display-resolution fallback flag, not init status. */
    (void)vglInit(0x800000);

    vglWaitVblankStart(GL_TRUE);
    glViewport(0, 0, 960, 544);
    glClearDepth(1.0);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDisable(GL_CULL_FACE);

    /*
     * Game-derived files stay outside this repository.
     * Transfer terrain, rock and bench FVT/FTX pairs to ux0:data over VitaShell FTP.
     */
    if (fvt_mesh_load(&terrain, TERRAIN_FILE, LOADER_LOG) != 0) {
        show_load_error();
    }
    if (fvt_texture_load(&terrain_texture, TEXTURE_FILE, LOADER_LOG) != 0) {
        show_load_error();
    }
    if (fvt_mesh_load(&rock, ROCK_FILE, LOADER_LOG) != 0) {
        show_load_error();
    }
    if (fvt_texture_load(&rock_texture, ROCK_TEXTURE_FILE, LOADER_LOG) != 0) {
        show_load_error();
    }
    if (fvt_mesh_load(&bench, BENCH_FILE, LOADER_LOG) != 0) {
        show_load_error();
    }
    if (fvt_texture_load(&bench_texture, BENCH_TEXTURE_FILE, LOADER_LOG) != 0) {
        show_load_error();
    }

    camera_reset(&camera);
    if (sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG) < 0) {
        append_runtime_log("Controller warning: analog sampling mode unavailable.");
    }
    append_runtime_log("Camera: left stick pan; right stick orbit; L2/R2 zoom; D-pad up/down focus height; TRIANGLE reset; SQUARE focus rock; CIRCLE focus bench.");

    glClearColor(0.035f, 0.055f, 0.085f, 1.0f);

    /* 45-degree vertical field of view, far plane accommodates the terrain. */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-0.745f, 0.745f, -0.419f, 0.419f, 1.0f, 300.0f);

    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);

    for (;;) {
        if (sceCtrlPeekBufferPositive(0, &pad, 1) > 0) {
            camera_update(&camera, &pad);
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        /* The ground, rock and bench retain their original Oakvale placements. */
        draw_mesh(&terrain, &terrain_texture, &camera, 0.0f, 0.0f, 0.0f);
        draw_mesh(&rock, &rock_texture, &camera,
                  ROCK_CENTER_X, ROCK_CENTER_Y, ROCK_CENTER_Z);
        draw_mesh(&bench, &bench_texture, &camera,
                  BENCH_CENTER_X, BENCH_CENTER_Y, BENCH_CENTER_Z);

        vglSwapBuffers(GL_TRUE);
    }

    return 0;
}
