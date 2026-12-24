/* Android front end: finds the game files, runs the game's startup and main loop, shows each frame. */
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int Main_Startup(char *cmdline);
void swrMain2_GuiAdvance(void);

static SDL_Renderer *renderer;
static SDL_Texture *screen;

static void pump(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e))
        if (e.type == SDL_QUIT) exit(0);
}

static unsigned presented;

/* diagnostics: what did the game draw, and did SDL accept it? */
static void report(const uint8_t *rgb, int w, int h, int rc_update, int rc_copy) {
    unsigned lit = 0;
    for (int i = 0; i < w * h; i++)
        if (rgb[3 * i] | rgb[3 * i + 1] | rgb[3 * i + 2]) lit++;
    int ow = 0, oh = 0;
    SDL_GetRendererOutputSize(renderer, &ow, &oh);
    fprintf(stderr, "frame %u: %u lit pixels, update=%d copy=%d screen=%dx%d error='%s'\n",
            presented, lit, rc_update, rc_copy, ow, oh, SDL_GetError());
    if (presented >= 100 && lit) {
        FILE *f = fopen("frame.ppm", "wb");
        if (f) { fprintf(f, "P6\n%d %d\n255\n", w, h); fwrite(rgb, 3, (size_t)w * h, f); fclose(f); }
    }
}

void platform_present(const uint8_t *rgb, int w, int h) {
    static uint32_t argb[640 * 480];
    for (int i = 0; i < w * h; i++)
        argb[i] = 0xff000000u | (uint32_t)rgb[3 * i] << 16 | (uint32_t)rgb[3 * i + 1] << 8 | rgb[3 * i + 2];
    int rc_update = SDL_UpdateTexture(screen, NULL, argb, w * 4);
    SDL_RenderClear(renderer);
    int rc_copy = SDL_RenderCopy(renderer, screen, NULL, NULL);
    SDL_RenderPresent(renderer);
    ++presented;
    if (presented <= 3 || presented % 100 == 0) report(rgb, w, h, rc_update, rc_copy);
}

static int fail(const char *text) {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SWE1 Racer", text, NULL);
    return 1;
}

int main(int argc, char **argv) {
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;
    SDL_Window *window = SDL_CreateWindow("SWE1 Racer", 0, 0, 640, 480, SDL_WINDOW_FULLSCREEN_DESKTOP);
    renderer = SDL_CreateRenderer(window, -1, 0);
    SDL_RenderSetLogicalSize(renderer, 640, 480);
    screen = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 640, 480);

    const char *dir = SDL_AndroidGetExternalStoragePath();
    if (!dir || chdir(dir) != 0) return fail("No app storage folder.");
    freopen("log.txt", "w", stderr);
    setvbuf(stderr, NULL, _IONBF, 0);
    if (access("data/lev01/out_modelblock.bin", R_OK) != 0) {
        char text[512];
        snprintf(text, sizeof text, "Copy your game's data folder into:\n%s\nthen start the app again.", dir);
        return fail(text);
    }

    static char cmdline[] = "-s"; /* no sound yet */
    fprintf(stderr, "window=%p renderer=%p texture=%p error='%s'\n", (void *)window, (void *)renderer, (void *)screen, SDL_GetError());
    if (!Main_Startup(cmdline)) return fail("The game's startup failed. See log.txt.");
    for (;;) {
        Uint32 start = SDL_GetTicks();
        pump();
        static unsigned loops;
        if (++loops <= 3 || loops % 300 == 0) fprintf(stderr, "loop %u, frames shown %u\n", loops, presented);
        swrMain2_GuiAdvance();
        Uint32 spent = SDL_GetTicks() - start;
        if (spent < 16) SDL_Delay(16 - spent);
    }
}
