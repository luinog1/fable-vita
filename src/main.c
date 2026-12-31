#include <vitaGL.h>
#include <stddef.h>
#include <stdint.h>

#include "fvt_mesh.h"

#define TERRAIN_FILE "ux0:data/StartOakValeWest_terrain.fvt"
#define LOADER_LOG   "ux0:data/FableVita_loader.log"

#define BUFFER_OFFSET(bytes) ((const void *)(uintptr_t)(bytes))

int main(void)
{
    FvtMesh terrain;

    /* The return value is a display-resolution fallback flag, not init status. */
    (void)vglInit(0x800000);

    vglWaitVblankStart(GL_TRUE);
    glViewport(0, 0, 960, 544);
    glClearDepth(1.0);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDisable(GL_CULL_FACE);

    /*
     * The game mesh is kept outside the public repository. Transfer the local
     * .fvt file to ux0:data over VitaShell FTP before launching this build.
     */
    if (fvt_mesh_load(&terrain, TERRAIN_FILE, LOADER_LOG) != 0) {
        /* Red screen means the external terrain file failed validation/loading. */
        glClearColor(0.42f, 0.025f, 0.035f, 1.0f);
        for (;;) {
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            vglSwapBuffers(GL_FALSE);
        }
    }

    glClearColor(0.035f, 0.055f, 0.085f, 1.0f);

    /* 45-degree vertical field of view, far plane accommodates the terrain. */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-0.745f, 0.745f, -0.419f, 0.419f, 1.0f, 300.0f);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);

    glBindBuffer(GL_ARRAY_BUFFER, terrain.vertex_buffer);
    glVertexPointer(3, GL_FLOAT, sizeof(FvtVertex),
                    BUFFER_OFFSET(offsetof(FvtVertex, position)));
    glColorPointer(4, GL_FLOAT, sizeof(FvtVertex),
                   BUFFER_OFFSET(offsetof(FvtVertex, color)));

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, terrain.index_buffer);

    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0.0f, -0.45f, -19.0f);
        glRotatef(45.0f, 1.0f, 0.0f, 0.0f);
        glScalef(0.10f, 0.10f, 0.10f);

        glDrawElements(GL_TRIANGLES, terrain.index_count, GL_UNSIGNED_SHORT,
                       BUFFER_OFFSET(0));
        vglSwapBuffers(GL_FALSE);
    }

    return 0;
}
