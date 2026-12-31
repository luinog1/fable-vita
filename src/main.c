#include <vitaGL.h>
#include <stddef.h>
#include <stdint.h>

#include "fvt_mesh.h"
#include "fvt_texture.h"

#define TERRAIN_FILE "ux0:data/StartOakValeWest_terrain.fvt"
#define TEXTURE_FILE "ux0:data/StartOakValeWest_terrain.ftx"
#define LOADER_LOG   "ux0:data/FableVita_loader.log"

#define BUFFER_OFFSET(bytes) ((const void *)(uintptr_t)(bytes))

static void show_load_error(void)
{
    glClearColor(0.42f, 0.025f, 0.035f, 1.0f);
    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        vglSwapBuffers(GL_FALSE);
    }
}

int main(void)
{
    FvtMesh terrain;
    FvtTexture terrain_texture;

    /* The return value is a display-resolution fallback flag, not init status. */
    (void)vglInit(0x800000);

    vglWaitVblankStart(GL_TRUE);
    glViewport(0, 0, 960, 544);
    glClearDepth(1.0);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDisable(GL_CULL_FACE);

    /*
     * The game-derived mesh and texture stay outside this repository.
     * Transfer both local files to ux0:data over VitaShell FTP before launch.
     */
    if (fvt_mesh_load(&terrain, TERRAIN_FILE, LOADER_LOG) != 0) {
        show_load_error();
    }

    if (fvt_texture_load(&terrain_texture, TEXTURE_FILE, LOADER_LOG) != 0) {
        show_load_error();
    }

    glClearColor(0.035f, 0.055f, 0.085f, 1.0f);

    /* 45-degree vertical field of view, far plane accommodates the terrain. */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-0.745f, 0.745f, -0.419f, 0.419f, 1.0f, 300.0f);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, terrain_texture.texture_id);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);

    glBindBuffer(GL_ARRAY_BUFFER, terrain.vertex_buffer);
    glVertexPointer(3, GL_FLOAT, sizeof(FvtVertex),
                    BUFFER_OFFSET(offsetof(FvtVertex, position)));
    glTexCoordPointer(2, GL_FLOAT, sizeof(FvtVertex),
                      BUFFER_OFFSET(offsetof(FvtVertex, uv)));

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
