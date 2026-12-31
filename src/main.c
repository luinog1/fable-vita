#include <vitaGL.h>
#include <stdint.h>

/*
 * VBO diagnostic.
 * Reproduces the known-working two-triangle depth test, but stores all
 * vertices and colors in one GPU array buffer instead of client-side arrays.
 * No EBO, controller input, animation or Fable assets are used here.
 */

#define BUFFER_OFFSET(bytes) ((const void *)(uintptr_t)(bytes))

enum {
    FLOATS_PER_TRIANGLE = 9,
    FLOATS_PER_ATTRIBUTE = 18
};

/*
 * Buffer layout:
 *   [near vertices: 9]
 *   [far vertices: 9]
 *   [near colors: 9]
 *   [far colors: 9]
 *
 * The near triangle uses +0.5 because the orthographic projection has
 * near=-1 and far=1, which reverses eye-space Z.
 */
static const GLfloat vbo_data[] = {
    /* Near triangle vertices (yellow, in front). */
    330.0f, 190.0f, 0.5f,
    630.0f, 190.0f, 0.5f,
    480.0f, 385.0f, 0.5f,

    /* Far triangle vertices (RGB, behind). */
    150.0f, 110.0f, -0.5f,
    810.0f, 110.0f, -0.5f,
    480.0f, 470.0f, -0.5f,

    /* Near triangle colors (yellow). */
    1.00f, 0.82f, 0.12f,
    1.00f, 0.82f, 0.12f,
    1.00f, 0.82f, 0.12f,

    /* Far triangle colors (red, green, blue). */
    0.95f, 0.20f, 0.16f,
    0.18f, 0.82f, 0.34f,
    0.20f, 0.42f, 1.00f
};

int main(void)
{
    GLuint vertex_buffer = 0;

    /* The return value is a display-resolution fallback flag, not init status. */
    (void)vglInit(0x800000);

    vglWaitVblankStart(GL_TRUE);
    glViewport(0, 0, 960, 544);
    glClearColor(0.035f, 0.055f, 0.085f, 1.0f);
    glClearDepth(1.0);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 960.0, 544.0, 0.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    /* Create and upload one static vertex buffer. */
    glGenBuffers(1, &vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vbo_data), vbo_data, GL_STATIC_DRAW);

    /* From this point, gl*Pointer arguments are byte offsets into the VBO. */
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);

    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        /* Near yellow triangle. */
        glVertexPointer(3, GL_FLOAT, 0, BUFFER_OFFSET(0));
        glColorPointer(3, GL_FLOAT, 0,
                       BUFFER_OFFSET(FLOATS_PER_ATTRIBUTE * sizeof(GLfloat)));
        glDrawArrays(GL_TRIANGLES, 0, 3);

        /* Far RGB triangle; depth testing must keep the yellow triangle in front. */
        glVertexPointer(3, GL_FLOAT, 0,
                       BUFFER_OFFSET(FLOATS_PER_TRIANGLE * sizeof(GLfloat)));
        glColorPointer(3, GL_FLOAT, 0,
                       BUFFER_OFFSET((FLOATS_PER_ATTRIBUTE + FLOATS_PER_TRIANGLE) * sizeof(GLfloat)));
        glDrawArrays(GL_TRIANGLES, 0, 3);

        vglSwapBuffers(GL_FALSE);
    }

    return 0;
}
