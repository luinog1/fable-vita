#include <vitaGL.h>
#include <stdint.h>

/*
 * EBO diagnostic.
 * Uses one VBO for the two triangles' vertices and colors and one EBO for
 * their indices. The depth test and geometry are the already verified path.
 * No controller input, animation or Fable assets are used here.
 */

#define BUFFER_OFFSET(bytes) ((const void *)(uintptr_t)(bytes))

enum {
    FLOATS_PER_ATTRIBUTE = 18
};

/*
 * VBO layout:
 *   [near vertices: 9]
 *   [far vertices: 9]
 *   [near colors: 9]
 *   [far colors: 9]
 *
 * With this orthographic projection (near=-1, far=1), +0.5 maps nearer
 * than -0.5 in the depth buffer.
 */
static const GLfloat vbo_data[] = {
    /* Near yellow triangle vertices. */
    330.0f, 190.0f, 0.5f,
    630.0f, 190.0f, 0.5f,
    480.0f, 385.0f, 0.5f,

    /* Far RGB triangle vertices. */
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

/* First triangle is near/yellow; second is far/RGB. */
static const uint16_t index_data[] = {
    0, 1, 2,
    3, 4, 5
};

int main(void)
{
    GLuint buffers[2] = {0, 0};
    const GLsizei index_count = (GLsizei)(sizeof(index_data) / sizeof(index_data[0]));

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

    /* Buffer 0: vertex/color data. Buffer 1: index data. */
    glGenBuffers(2, buffers);

    glBindBuffer(GL_ARRAY_BUFFER, buffers[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vbo_data), vbo_data, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[1]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(index_data), index_data, GL_STATIC_DRAW);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);

    /* Configure both attributes once; indices select the six vertices. */
    glBindBuffer(GL_ARRAY_BUFFER, buffers[0]);
    glVertexPointer(3, GL_FLOAT, 0, BUFFER_OFFSET(0));
    glColorPointer(3, GL_FLOAT, 0,
                   BUFFER_OFFSET(FLOATS_PER_ATTRIBUTE * sizeof(GLfloat)));

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[1]);

    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        /* Indexed draw: yellow triangle first, RGB triangle second. */
        glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_SHORT, BUFFER_OFFSET(0));

        vglSwapBuffers(GL_FALSE);
    }

    return 0;
}
