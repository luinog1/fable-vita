#include <psp2/ctrl.h>
#include <psp2/kernel/processmgr.h>
#include <vita2d.h>

#define SCREEN_WIDTH 960.0f
#define SCREEN_HEIGHT 544.0f
#define TITLE_IMAGE_PATH "ux0:data/fablevita/title.png"

static void draw_text(vita2d_pgf *font, int x, int y, unsigned int color, const char *text)
{
    if (font != NULL && text != NULL) {
        (void)vita2d_pgf_draw_text(font, x, y, color, 1.0f, text);
    }
}

static void draw_fallback(vita2d_pgf *font)
{
    const unsigned int gold = RGBA8(230, 190, 105, 255);
    const unsigned int pale = RGBA8(225, 228, 235, 255);
    const unsigned int muted = RGBA8(155, 166, 185, 255);

    vita2d_draw_rectangle(0.0f, 0.0f, SCREEN_WIDTH, 8.0f, gold);
    vita2d_draw_rectangle(72.0f, 124.0f, 816.0f, 2.0f, RGBA8(75, 88, 112, 255));
    vita2d_draw_rectangle(72.0f, 378.0f, 816.0f, 2.0f, RGBA8(75, 88, 112, 255));

    draw_text(font, 74, 100, gold, "FABLE VITA");
    draw_text(font, 74, 166, pale, "Native PlayStation Vita port - Stage 2 prototype");
    draw_text(font, 74, 220, muted, "No title image has been installed yet.");
    draw_text(font, 74, 252, pale, "Copy your own PNG to:");
    draw_text(font, 74, 284, gold, TITLE_IMAGE_PATH);
    draw_text(font, 74, 344, muted, "This screen confirms the app shell and input/render loop are running.");
    draw_text(font, 74, 430, pale, "START: exit");
}

static void draw_title_image(const vita2d_texture *image, vita2d_pgf *font)
{
    const float image_width = (float)vita2d_texture_get_width(image);
    const float image_height = (float)vita2d_texture_get_height(image);
    const float max_width = 848.0f;
    const float max_height = 390.0f;
    float scale;
    float draw_width;
    float draw_height;
    float x;
    float y;

    if (image_width <= 0.0f || image_height <= 0.0f) {
        draw_fallback(font);
        return;
    }

    scale = max_width / image_width;
    if ((max_height / image_height) < scale) {
        scale = max_height / image_height;
    }

    draw_width = image_width * scale;
    draw_height = image_height * scale;
    x = (SCREEN_WIDTH - draw_width) * 0.5f;
    y = (SCREEN_HEIGHT - draw_height) * 0.5f - 12.0f;

    vita2d_draw_rectangle(0.0f, 0.0f, SCREEN_WIDTH, 8.0f, RGBA8(230, 190, 105, 255));
    vita2d_draw_texture_scale(image, x, y, scale, scale);
    draw_text(font, 24, 520, RGBA8(220, 224, 232, 255), "Fable Vita asset viewer  |  START: exit");
}

int main(void)
{
    SceCtrlData pad;
    vita2d_texture *title_image = NULL;
    vita2d_pgf *font = NULL;
    int running = 1;

    if (vita2d_init() < 0) {
        sceKernelExitProcess(1);
        return 1;
    }

    vita2d_set_clear_color(RGBA8(13, 18, 30, 255));
    vita2d_set_vblank_wait(1);
    (void)sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);

    font = vita2d_load_default_pgf();
    title_image = vita2d_load_PNG_file(TITLE_IMAGE_PATH);

    while (running) {
        pad = (SceCtrlData){0};
        (void)sceCtrlPeekBufferPositive(0, &pad, 1);
        if ((pad.buttons & SCE_CTRL_START) != 0) {
            running = 0;
        }

        vita2d_start_drawing();
        vita2d_clear_screen();

        if (title_image != NULL) {
            draw_title_image(title_image, font);
        } else {
            draw_fallback(font);
        }

        vita2d_end_drawing();
        vita2d_swap_buffers();
    }

    vita2d_fini();
    if (title_image != NULL) {
        vita2d_free_texture(title_image);
    }
    if (font != NULL) {
        vita2d_free_pgf(font);
    }

    sceKernelExitProcess(0);
    return 0;
}
