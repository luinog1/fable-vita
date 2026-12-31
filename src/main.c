#include <vitaGL.h>
#include <math.h>
#include <stdint.h>

/*
 * Procedural terrain-grid diagnostic.
 *
 * A 41 x 41 heightfield is generated locally. A single interleaved VBO stores
 * position + RGB vertex color, and an EBO stores the grid's triangle indices.
 * The scene exercises perspective, depth testing and indexed rendering over a
 * larger mesh than the earlier cube test. No Fable assets or shaders are used.
 */

#define BUFFER_OFFSET(bytes) ((const void *)(uintptr_t)(bytes))

enum {
    GRID_SEGMENTS = 40,
    GRID_SIDE = GRID_SEGMENTS + 1,
    GRID_VERTEX_COUNT = GRID_SIDE * GRID_SIDE,
    GRID_INDEX_COUNT = GRID_SEGMENTS * GRID_SEGMENTS * 6
};

typedef struct {
    GLfloat x, y, z;
    GLfloat r, g, b;
} TerrainVertex;

static TerrainVertex terrain_vertices[GRID_VERTEX_COUNT];
static uint16_t terrain_indices[GRID_INDEX_COUNT];

static GLfloat clamp01(GLfloat value)
{
    if (value < 0.0f) return 0.0f;
    if (value > 1.0f) return 1.0f;
    return value;
}

static GLfloat mixf(GLfloat a, GLfloat b, GLfloat t)
{
    return a + (b - a) * t;
}

static void terrain_color(GLfloat height, GLfloat *r, GLfloat *g, GLfloat *b)
{
    GLfloat t;

    if (height < -0.35f) {
        /* Low ground: muted earth/olive. */
        t = clamp01((height + 1.25f) / 0.90f);
        *r = mixf(0.16f, 0.25f, t);
        *g = mixf(0.22f, 0.31f, t);
        *b = mixf(0.12f, 0.16f, t);
    } else if (height < 0.40f) {
        /* Grassland: darker green rising to brighter grass. */
        t = clamp01((height + 0.35f) / 0.75f);
        *r = mixf(0.20f, 0.36f, t);
        *g = mixf(0.43f, 0.61f, t);
        *b = mixf(0.18f, 0.27f, t);
    } else if (height < 0.95f) {
        /* High ground: green gradually blends into exposed stone. */
        t = clamp01((height - 0.40f) / 0.55f);
        *r = mixf(0.36f, 0.61f, t);
        *g = mixf(0.61f, 0.56f, t);
        *b = mixf(0.27f, 0.43f, t);
    } else {
        /* Highest points: pale rock. */
        *r = 0.64f;
        *g = 0.60f;
        *b = 0.49f;
    }
}

static GLfloat terrain_height(GLfloat x, GLfloat z)
{
    /* Overlapping low-frequency waves create broad, rolling hills. */
    return 0.82f * sinf(x * 0.38f) * cosf(z * 0.34f)
         + 0.34f * sinf((x + z) * 0.62f)
         + 0.18f * cosf((x * x + z * z) * 0.12f);
}

static void build_terrain(void)
{
    int row;
    int col;
    int next_index = 0;

    for (row = 0; row < GRID_SIDE; ++row) {
        for (col = 0; col < GRID_SIDE; ++col) {
            const int index = row * GRID_SIDE + col;
            const GLfloat x = ((GLfloat)col / (GLfloat)GRID_SEGMENTS - 0.5f) * 16.0f;
            const GLfloat z = ((GLfloat)row / (GLfloat)GRID_SEGMENTS - 0.5f) * 16.0f;
            const GLfloat y = terrain_height(x, z);

            terrain_vertices[index].x = x;
            terrain_vertices[index].y = y;
            terrain_vertices[index].z = z;
            terrain_color(y,
                          &terrain_vertices[index].r,
                          &terrain_vertices[index].g,
                          &terrain_vertices[index].b);
        }
    }

    /*
     * Each cell becomes two indexed triangles. Winding is consistent across
     * the grid; face culling stays disabled for this first terrain proof.
     */
    for (row = 0; row < GRID_SEGMENTS; ++row) {
        for (col = 0; col < GRID_SEGMENTS; ++col) {
            const uint16_t top_left = (uint16_t)(row * GRID_SIDE + col);
            const uint16_t top_right = (uint16_t)(top_left + 1);
            const uint16_t bottom_left = (uint16_t)(top_left + GRID_SIDE);
            const uint16_t bottom_right = (uint16_t)(bottom_left + 1);

            terrain_indices[next_index++] = top_left;
            terrain_indices[next_index++] = bottom_left;
            terrain_indices[next_index++] = top_right;

            terrain_indices[next_index++] = top_right;
            terrain_indices[next_index++] = bottom_left;
            terrain_indices[next_index++] = bottom_right;
        }
    }
}

int main(void)
{
    GLuint buffers[2] = {0, 0};

    /* The return value is a display-resolution fallback flag, not init status. */
    (void)vglInit(0x800000);

    vglWaitVblankStart(GL_TRUE);
    glViewport(0, 0, 960, 544);
    glClearColor(0.035f, 0.055f, 0.085f, 1.0f);
    glClearDepth(1.0);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    /* 60-degree perspective projection, with room for the full terrain depth. */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-1.018f, 1.018f, -0.577f, 0.577f, 1.0f, 50.0f);

    build_terrain();

    /* One VBO contains 1,681 interleaved position + color vertices. */
    glGenBuffers(2, buffers);

    glBindBuffer(GL_ARRAY_BUFFER, buffers[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(terrain_vertices),
                 terrain_vertices, GL_STATIC_DRAW);

    /* EBO: 9,600 uint16 indices, representing 3,200 triangles. */
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[1]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(terrain_indices),
                 terrain_indices, GL_STATIC_DRAW);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);

    glBindBuffer(GL_ARRAY_BUFFER, buffers[0]);
    glVertexPointer(3, GL_FLOAT, sizeof(TerrainVertex), BUFFER_OFFSET(0));
    glColorPointer(3, GL_FLOAT, sizeof(TerrainVertex),
                   BUFFER_OFFSET(3 * sizeof(GLfloat)));
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[1]);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0f, -2.3f, -20.0f);
    glRotatef(34.0f, 1.0f, 0.0f, 0.0f);

    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glDrawElements(GL_TRIANGLES, GRID_INDEX_COUNT, GL_UNSIGNED_SHORT,
                       BUFFER_OFFSET(0));
        vglSwapBuffers(GL_FALSE);
    }

    return 0;
}
