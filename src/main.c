#include <vitaGL.h>

/*
 * Minimal vitaGL hardware test.
 * Deliberately excludes VBOs, depth testing, input and game assets.
 * This isolates vitaGL initialization and the basic draw/swap path.
 */

static const GLfloat vertices[] = {
    180.0f, 140.0f, 0.0f,
    780.0f, 140.0f, 0.0f,
    480.0f, 420.0f, 0.0f,
    180.0f, 140.0f, 0.0f,
    780.0f, 140.0f, 0.0f,
    480.0f, 420.0f, 0.0f
};

static const GLfloat colors[] = {
    0.95f, 0.25f, 0.15f,
    0.20f, 0.85f, 0.35f,
    0.20f, 0.45f, 1.00f,
    0.95f, 0.25f, 0.15f,
    0.20f, 0.85f, 0.35f,
    0.20f, 0.45f, 1.00f
};

int main(void)
{
    /*
     * vitaGL returns GL_TRUE when it had to fall back to a smaller display
     * resolution; GL_FALSE is the normal native-resolution case. It does
     * not report generic initialization success, so do not use it as an
     * application-startup condition.
     */
    (void)vglInit(0x800000);

    vglWaitVblankStart(GL_TRUE);
    glViewport(0, 0, 960, 544);
    glClearColor(0.035f, 0.055f, 0.085f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 960.0, 544.0, 0.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT);

        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);
        glVertexPointer(3, GL_FLOAT, 0, vertices);
        glColorPointer(3, GL_FLOAT, 0, colors);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_VERTEX_ARRAY);

        vglSwapBuffers(GL_FALSE);
    }

    return 0;
}
