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

void platform_present(const uint8_t *rgb, int w, int h) {
    SDL_UpdateTexture(screen, NULL, rgb, w * 3);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, screen, NULL, NULL);
    SDL_RenderPresent(renderer);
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
    screen = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, 640, 480);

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
    if (!Main_Startup(cmdline)) return fail("The game's startup failed. See log.txt.");
    for (;;) {
        Uint32 start = SDL_GetTicks();
        pump();
        swrMain2_GuiAdvance();
        Uint32 spent = SDL_GetTicks() - start;
        if (spent < 16) SDL_Delay(16 - spent);
    }
}
