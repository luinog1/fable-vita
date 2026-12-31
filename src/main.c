#include <vitaGL.h>

/*
 * Depth-buffer diagnostic.
 * Keeps the known-working client-array drawing path and adds only Z testing.
 * No VBOs, controller input, animation or Fable assets are used here.
 */

/*
 * Smaller, nearer triangle: drawn first and should remain visible.
 * Note: glOrtho(..., near=-1, far=1) negates eye-space Z, so +0.5
 * maps to the nearer depth value in this projection.
 */
static const GLfloat near_vertices[] = {
    330.0f, 190.0f, 0.5f,
    630.0f, 190.0f, 0.5f,
    480.0f, 385.0f, 0.5f
};

static const GLfloat near_colors[] = {
    1.00f, 0.82f, 0.12f,
    1.00f, 0.82f, 0.12f,
    1.00f, 0.82f, 0.12f
};

/* Larger, farther triangle: drawn second and should not cover the near one. */
static const GLfloat far_vertices[] = {
    150.0f, 110.0f, -0.5f,
    810.0f, 110.0f, -0.5f,
    480.0f, 470.0f, -0.5f
};

static const GLfloat far_colors[] = {
    0.95f, 0.20f, 0.16f,
    0.18f, 0.82f, 0.34f,
    0.20f, 0.42f, 1.00f
};

int main(void)
{
    /*
     * vitaGL's return value reports whether it had to fall back to a smaller
     * display resolution; it is not a generic initialization success flag.
     */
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

    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);

        /* Draw the near triangle first. */
        glVertexPointer(3, GL_FLOAT, 0, near_vertices);
        glColorPointer(3, GL_FLOAT, 0, near_colors);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        /* Draw the far triangle second; depth testing should preserve the near one. */
        glVertexPointer(3, GL_FLOAT, 0, far_vertices);
        glColorPointer(3, GL_FLOAT, 0, far_colors);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_VERTEX_ARRAY);

        vglSwapBuffers(GL_FALSE);
    }

    return 0;
}
