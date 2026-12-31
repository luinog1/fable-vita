#include <vitaGL.h>
#include <stdint.h>

/*
 * Animated indexed-cube diagnostic.
 *
 * One VBO stores positions followed by per-face vertex colors. One EBO stores
 * 36 uint16 indices (12 triangles). The cube exercises perspective projection,
 * model-view transforms, depth testing and continuous rendering on the Vita.
 * It deliberately uses no shaders, textures, game assets or controller input.
 */

#define BUFFER_OFFSET(bytes) ((const void *)(uintptr_t)(bytes))

enum {
    CUBE_VERTEX_COUNT = 24,
    POSITION_FLOATS = CUBE_VERTEX_COUNT * 3
};

/*
 * Four independent vertices per face keep each face a solid color.
 * Face order: front, back, right, left, top, bottom.
 */
static const GLfloat cube_vertices[] = {
    /* Front (+Z). */
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,

    /* Back (-Z). */
     1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,

    /* Right (+X). */
     1.0f, -1.0f,  1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
     1.0f,  1.0f,  1.0f,

    /* Left (-X). */
    -1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f, -1.0f,

    /* Top (+Y). */
    -1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,

    /* Bottom (-Y). */
    -1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f
};

static const GLfloat cube_colors[] = {
    /* Front: red. */
    0.95f, 0.20f, 0.16f,  0.95f, 0.20f, 0.16f,
    0.95f, 0.20f, 0.16f,  0.95f, 0.20f, 0.16f,

    /* Back: green. */
    0.18f, 0.82f, 0.34f,  0.18f, 0.82f, 0.34f,
    0.18f, 0.82f, 0.34f,  0.18f, 0.82f, 0.34f,

    /* Right: blue. */
    0.20f, 0.42f, 1.00f,  0.20f, 0.42f, 1.00f,
    0.20f, 0.42f, 1.00f,  0.20f, 0.42f, 1.00f,

    /* Left: yellow. */
    1.00f, 0.82f, 0.12f,  1.00f, 0.82f, 0.12f,
    1.00f, 0.82f, 0.12f,  1.00f, 0.82f, 0.12f,

    /* Top: purple. */
    0.72f, 0.28f, 0.94f,  0.72f, 0.28f, 0.94f,
    0.72f, 0.28f, 0.94f,  0.72f, 0.28f, 0.94f,

    /* Bottom: cyan. */
    0.12f, 0.82f, 0.88f,  0.12f, 0.82f, 0.88f,
    0.12f, 0.82f, 0.88f,  0.12f, 0.82f, 0.88f
};

/* Two triangles for each of the six faces. */
static const uint16_t cube_indices[] = {
     0,  1,  2,   0,  2,  3,
     4,  5,  6,   4,  6,  7,
     8,  9, 10,   8, 10, 11,
    12, 13, 14,  12, 14, 15,
    16, 17, 18,  16, 18, 19,
    20, 21, 22,  20, 22, 23
};

int main(void)
{
    GLuint buffers[2] = {0, 0};
    GLfloat angle = 0.0f;
    const GLsizei index_count =
        (GLsizei)(sizeof(cube_indices) / sizeof(cube_indices[0]));

    /* The return value is a display-resolution fallback flag, not init status. */
    (void)vglInit(0x800000);

    vglWaitVblankStart(GL_TRUE);
    glViewport(0, 0, 960, 544);
    glClearColor(0.035f, 0.055f, 0.085f, 1.0f);
    glClearDepth(1.0);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    /* 60-degree vertical field of view, 16:9-ish Vita display, near=1, far=20. */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-1.018f, 1.018f, -0.577f, 0.577f, 1.0f, 20.0f);

    /* Build a single VBO: all positions, then all RGB colors. */
    glGenBuffers(2, buffers);

    glBindBuffer(GL_ARRAY_BUFFER, buffers[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices) + sizeof(cube_colors),
                 NULL, GL_STATIC_DRAW);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(cube_vertices), cube_vertices);
    glBufferSubData(GL_ARRAY_BUFFER, sizeof(cube_vertices),
                    sizeof(cube_colors), cube_colors);

    /* EBO: 36 16-bit indices, 12 triangles. */
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[1]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cube_indices),
                 cube_indices, GL_STATIC_DRAW);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);

    glBindBuffer(GL_ARRAY_BUFFER, buffers[0]);
    glVertexPointer(3, GL_FLOAT, 0, BUFFER_OFFSET(0));
    glColorPointer(3, GL_FLOAT, 0,
                   BUFFER_OFFSET(POSITION_FLOATS * sizeof(GLfloat)));
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[1]);

    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, -5.0f);
        glRotatef(25.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(angle, 0.0f, 1.0f, 0.0f);
        glRotatef(angle * 0.35f, 0.0f, 0.0f, 1.0f);

        glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_SHORT,
                       BUFFER_OFFSET(0));
        vglSwapBuffers(GL_FALSE);

        angle += 0.45f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
    }

    return 0;
}
