#include <psp2/ctrl.h>
#include <psp2/kernel/processmgr.h>
#include <vitaGL.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SCREEN_WIDTH 960
#define SCREEN_HEIGHT 544
#define GRID_SIZE 40
#define VERTEX_SIDE (GRID_SIZE + 1)
#define VERTEX_COUNT (VERTEX_SIDE * VERTEX_SIDE)
#define INDEX_COUNT (GRID_SIZE * GRID_SIZE * 6)

typedef struct {
    float x;
    float y;
    float z;
    float r;
    float g;
    float b;
} TerrainVertex;

static TerrainVertex g_vertices[VERTEX_COUNT];
static uint16_t g_indices[INDEX_COUNT];
static GLuint g_buffers[2];

static float clamp01(float value)
{
    if (value < 0.0f) return 0.0f;
    if (value > 1.0f) return 1.0f;
    return value;
}

static float terrain_height(float x, float z)
{
    return 0.22f * sinf(x * 0.82f) * cosf(z * 0.71f)
         + 0.09f * sinf(x * 1.55f + z * 0.48f)
         + 0.05f * cosf(z * 1.8f);
}

static void terrain_color(float height, float *r, float *g, float *b)
{
    const float t = clamp01((height + 0.34f) / 0.68f);

    if (t < 0.48f) {
        const float k = t / 0.48f;
        *r = 0.20f + 0.08f * k;
        *g = 0.29f + 0.25f * k;
        *b = 0.13f + 0.05f * k;
    } else {
        const float k = (t - 0.48f) / 0.52f;
        *r = 0.28f + 0.22f * k;
        *g = 0.54f + 0.18f * k;
        *b = 0.18f + 0.12f * k;
    }
}

static void build_terrain(void)
{
    int index = 0;

    for (int z = 0; z <= GRID_SIZE; ++z) {
        for (int x = 0; x <= GRID_SIZE; ++x) {
            const float world_x = ((float)x / (float)GRID_SIZE - 0.5f) * 7.0f;
            const float world_z = ((float)z / (float)GRID_SIZE - 0.5f) * 7.0f;
            const float height = terrain_height(world_x, world_z);
            TerrainVertex *vertex = &g_vertices[z * VERTEX_SIDE + x];

            vertex->x = world_x;
            vertex->y = height;
            vertex->z = world_z;
            terrain_color(height, &vertex->r, &vertex->g, &vertex->b);
        }
    }

    for (int z = 0; z < GRID_SIZE; ++z) {
        for (int x = 0; x < GRID_SIZE; ++x) {
            const uint16_t a = (uint16_t)(z * VERTEX_SIDE + x);
            const uint16_t b = (uint16_t)(a + 1);
            const uint16_t c = (uint16_t)(a + VERTEX_SIDE);
            const uint16_t d = (uint16_t)(c + 1);

            g_indices[index++] = a;
            g_indices[index++] = c;
            g_indices[index++] = b;
            g_indices[index++] = b;
            g_indices[index++] = c;
            g_indices[index++] = d;
        }
    }
}

static int init_terrain_buffers(void)
{
    build_terrain();
    glGenBuffers(2, g_buffers);

    glBindBuffer(GL_ARRAY_BUFFER, g_buffers[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(g_vertices), g_vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_buffers[1]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(g_indices), g_indices, GL_STATIC_DRAW);

    return glGetError() == GL_NO_ERROR;
}

static void draw_terrain(float yaw, float pitch)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0f, -0.10f, -7.6f);
    glRotatef(pitch, 1.0f, 0.0f, 0.0f);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);

    glBindBuffer(GL_ARRAY_BUFFER, g_buffers[0]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_buffers[1]);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);
    glVertexPointer(3, GL_FLOAT, sizeof(TerrainVertex),
                    (const void *)(uintptr_t)offsetof(TerrainVertex, x));
    glColorPointer(3, GL_FLOAT, sizeof(TerrainVertex),
                   (const void *)(uintptr_t)offsetof(TerrainVertex, r));
    glDrawElements(GL_TRIANGLES, INDEX_COUNT, GL_UNSIGNED_SHORT, (const void *)0);
    glDisableClientState(GL_COLOR_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
}

int main(void)
{
    SceCtrlData pad;
    float yaw = 0.0f;
    float pitch = 55.0f;
    int running = 1;

    if (!vglInit(0x800000)) {
        sceKernelExitProcess(1);
        return 1;
    }

    (void)sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    vglWaitVblankStart(GL_TRUE);

    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    glClearColor(0.045f, 0.065f, 0.095f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glShadeModel(GL_SMOOTH);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(48.0f, (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT, 0.1f, 80.0f);
    glMatrixMode(GL_MODELVIEW);

    if (!init_terrain_buffers()) {
        sceKernelExitProcess(2);
        return 2;
    }

    while (running) {
        memset(&pad, 0, sizeof(pad));
        (void)sceCtrlPeekBufferPositive(0, &pad, 1);

        if ((pad.buttons & SCE_CTRL_START) != 0) {
            running = 0;
        }
        if ((pad.buttons & SCE_CTRL_LEFT) != 0) yaw -= 1.2f;
        if ((pad.buttons & SCE_CTRL_RIGHT) != 0) yaw += 1.2f;
        if ((pad.buttons & SCE_CTRL_UP) != 0 && pitch > 25.0f) pitch -= 0.8f;
        if ((pad.buttons & SCE_CTRL_DOWN) != 0 && pitch < 78.0f) pitch += 0.8f;

        draw_terrain(yaw, pitch);
        vglSwapBuffers(GL_FALSE);
    }

    glDeleteBuffers(2, g_buffers);
    sceKernelExitProcess(0);
    return 0;
}
