/* Android front end: finds the game files, runs the game's startup and main loop, shows each frame. */
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include "input.h"

int Main_Startup(char *cmdline);
void swrMain2_GuiAdvance(void);
int swrUI_IsTextEntryActive(void);

static SDL_Renderer *renderer;
static SDL_Texture *screen;

static void quit(int code);

/* DirectInput scan codes and Windows virtual key codes */
enum { K_ESC, K_ENTER, K_UP, K_DOWN, K_LEFT, K_RIGHT, K_SPACE, K_TAB, K_BACKSPACE, K_SHIFT, K_CTRL };
static const struct { int dik, vk; SDL_Scancode sc; } keys[] = {
    [K_ESC] = { 0x01, 0x1B, SDL_SCANCODE_ESCAPE }, [K_ENTER] = { 0x1C, 0x0D, SDL_SCANCODE_RETURN },
    [K_UP] = { 0xC8, 0x26, SDL_SCANCODE_UP }, [K_DOWN] = { 0xD0, 0x28, SDL_SCANCODE_DOWN },
    [K_LEFT] = { 0xCB, 0x25, SDL_SCANCODE_LEFT }, [K_RIGHT] = { 0xCD, 0x27, SDL_SCANCODE_RIGHT },
    [K_SPACE] = { 0x39, 0x20, SDL_SCANCODE_SPACE }, [K_TAB] = { 0x0F, 0x09, SDL_SCANCODE_TAB },
    [K_BACKSPACE] = { 0x0E, 0x08, SDL_SCANCODE_BACKSPACE }, [K_SHIFT] = { 0x2A, 0x10, SDL_SCANCODE_LSHIFT },
    [K_CTRL] = { 0x1D, 0x11, SDL_SCANCODE_LCTRL },
};
static void press(int k, int down) { input_key(keys[k].dik, keys[k].vk, down); }
#define KEY_W 0x11, 'W'
#define KEY_S 0x1F, 'S'

/* letters and digits: DirectInput codes in the order of the keys on the keyboard */
static int typed_key(SDL_Scancode sc, int *dik, int *vk) {
    static const unsigned char letters[26] = { 0x1E,0x30,0x2E,0x20,0x12,0x21,0x22,0x23,0x17,0x24,0x25,0x26,0x32,
                                               0x31,0x18,0x19,0x10,0x13,0x1F,0x14,0x16,0x2F,0x11,0x2D,0x15,0x2C };
    if (sc >= SDL_SCANCODE_A && sc <= SDL_SCANCODE_Z) { *dik = letters[sc - SDL_SCANCODE_A]; *vk = 'A' + (sc - SDL_SCANCODE_A); return 1; }
    if (sc >= SDL_SCANCODE_1 && sc <= SDL_SCANCODE_9) { *dik = 2 + (sc - SDL_SCANCODE_1); *vk = '1' + (sc - SDL_SCANCODE_1); return 1; }
    if (sc == SDL_SCANCODE_0) { *dik = 0x0B; *vk = '0'; return 1; }
    return 0;
}

/* Gamepad, matching the game's default keyboard bindings */
static void pad_button(int button, int down) {
    switch (button) {
    case SDL_CONTROLLER_BUTTON_A: press(K_ENTER, down); break;            /* accept, thrust */
    case SDL_CONTROLLER_BUTTON_B:
    case SDL_CONTROLLER_BUTTON_START: press(K_ESC, down); break;          /* back, pause */
    case SDL_CONTROLLER_BUTTON_X: input_key(KEY_S, down); break;          /* brake */
    case SDL_CONTROLLER_BUTTON_Y: press(K_SHIFT, down); break;            /* boost */
    case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: press(K_SPACE, down); break; /* slide */
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: press(K_TAB, down); break;   /* look back */
    case SDL_CONTROLLER_BUTTON_BACK: press(K_CTRL, down); break;          /* camera */
    case SDL_CONTROLLER_BUTTON_DPAD_UP: press(K_UP, down); break;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN: press(K_DOWN, down); break;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT: press(K_LEFT, down); break;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: press(K_RIGHT, down); break;
    }
}
static void pad_axis(int axis, int value) {
    int low = value < -16000, high = value > 16000;
    switch (axis) {
    case SDL_CONTROLLER_AXIS_LEFTX: press(K_LEFT, low); press(K_RIGHT, high); break;
    case SDL_CONTROLLER_AXIS_LEFTY: press(K_UP, low); press(K_DOWN, high); break;
    case SDL_CONTROLLER_AXIS_TRIGGERRIGHT: input_key(KEY_W, high); break; /* thrust */
    case SDL_CONTROLLER_AXIS_TRIGGERLEFT: input_key(KEY_S, high); break;  /* brake */
    }
}

static void pump(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        int dik, vk;
        switch (e.type) {
        case SDL_QUIT: quit(0); break;
        case SDL_KEYDOWN:
        case SDL_KEYUP: {
            int down = e.type == SDL_KEYDOWN;
            SDL_Scancode sc = e.key.keysym.scancode;
            if (sc == SDL_SCANCODE_AC_BACK) sc = SDL_SCANCODE_ESCAPE;
            if (typed_key(sc, &dik, &vk)) input_key(dik, vk, down);
            for (unsigned k = 0; k < SDL_arraysize(keys); k++)
                if (keys[k].sc == sc) press(k, down);
            break;
        }
        /* touches arrive as mouse events, already in 640x480 coordinates */
        case SDL_MOUSEMOTION: input_pointer(e.motion.x, e.motion.y); break;
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP:
            input_pointer(e.button.x, e.button.y);
            input_button(e.type == SDL_MOUSEBUTTONDOWN);
            break;
        case SDL_CONTROLLERDEVICEADDED: SDL_GameControllerOpen(e.cdevice.which); break;
        case SDL_CONTROLLERBUTTONDOWN:
        case SDL_CONTROLLERBUTTONUP: pad_button(e.cbutton.button, e.type == SDL_CONTROLLERBUTTONDOWN); break;
        case SDL_CONTROLLERAXISMOTION: pad_axis(e.caxis.axis, e.caxis.value); break;
        }
    }
    /* show the on-screen keyboard while the game has a text field open */
    static int typing;
    if (swrUI_IsTextEntryActive() != typing) {
        typing = !typing;
        if (typing) SDL_StartTextInput(); else SDL_StopTextInput();
    }
}

void platform_present(const uint8_t *rgb, int w, int h);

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

/* Always end the whole process: Android keeps it alive after main returns, and the next launch
   would inherit SDL's old window ("only one window") and the game's old global variables. */
static void quit(int code) {
    SDL_Quit();
    _exit(code);
}

static int fail(const char *text) {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SWE1 Racer", text, NULL);
    quit(1);
    return 1;
}

/* Creates the window and renderer, logging every failure; tries a few settings and waits
   for Android to hand over the surface. */
static int open_screen(void) {
    static const Uint32 flags[] = { SDL_WINDOW_FULLSCREEN_DESKTOP, SDL_WINDOW_FULLSCREEN, SDL_WINDOW_SHOWN };
    SDL_Window *window = NULL;
    for (int attempt = 0; !window && attempt < 15; attempt++) {
        window = SDL_CreateWindow("SWE1 Racer", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 640, 480, flags[attempt % 3]);
        if (window) break;
        fprintf(stderr, "window attempt %d (flags 0x%x): %s\n", attempt, (unsigned)flags[attempt % 3], SDL_GetError());
        SDL_PumpEvents();
        SDL_Delay(200);
    }
    if (!window) return 0;
    renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) {
        fprintf(stderr, "default renderer: %s\n", SDL_GetError());
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!renderer) { fprintf(stderr, "software renderer: %s\n", SDL_GetError()); return 0; }
    SDL_RenderSetLogicalSize(renderer, 640, 480);
    screen = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 640, 480);
    if (!screen) { fprintf(stderr, "screen texture: %s\n", SDL_GetError()); return 0; }
    SDL_RendererInfo info;
    if (SDL_GetRendererInfo(renderer, &info) == 0) fprintf(stderr, "screen ready, renderer %s\n", info.name);
    return 1;
}

/* Watchdog: if the game stops advancing, abort ON THE GAME THREAD so Android writes a crash
   report whose backtrace shows where it is stuck (adb logcat -b crash). */
static volatile unsigned heartbeat;
static volatile int in_background;
static pthread_t game_thread;

static int SDLCALL watch_app_state(void *unused, SDL_Event *e) {
    if (e->type == SDL_APP_WILLENTERBACKGROUND) in_background = 1;
    if (e->type == SDL_APP_DIDENTERFOREGROUND) in_background = 0;
    return 1;
}
static void *watchdog(void *unused) {
    unsigned seen = 0;
    int stuck = 0;
    for (;;) {
        sleep(1);
        stuck = (heartbeat == seen && !in_background) ? stuck + 1 : 0;
        seen = heartbeat;
        if (stuck >= 15) {
            fprintf(stderr, "watchdog: no progress for 15 s after %u frames, aborting\n", seen);
            pthread_kill(game_thread, SIGABRT);
            return NULL;
        }
    }
}

int main(int argc, char **argv) {
    const char *dir = SDL_AndroidGetExternalStoragePath();
    if (!dir || chdir(dir) != 0) _exit(1);
    freopen("log.txt", "w", stderr);
    setvbuf(stderr, NULL, _IONBF, 0);

    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) { fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); _exit(1); }
    if (!open_screen()) return fail("Could not open the screen. See log.txt.");

    if (access("data/lev01/out_modelblock.bin", R_OK) != 0) {
        char text[512];
        snprintf(text, sizeof text, "Copy your game's data folder into:\n%s\nthen start the app again.", dir);
        return fail(text);
    }

    SDL_StopTextInput(); /* SDL starts with it on */
    static char cmdline[] = "-s"; /* no sound yet */
    if (!Main_Startup(cmdline)) return fail("The game's startup failed. See log.txt.");
    game_thread = pthread_self();
    SDL_AddEventWatch(watch_app_state, NULL);
    pthread_t dog;
    pthread_create(&dog, NULL, watchdog, NULL);
    for (;;) {
        Uint32 start = SDL_GetTicks();
        heartbeat++;
        pump();
        static unsigned loops;
        if (++loops <= 3 || loops % 300 == 0) fprintf(stderr, "loop %u, frames shown %u\n", loops, presented);
        swrMain2_GuiAdvance();
        Uint32 spent = SDL_GetTicks() - start;
        if (spent < 16) SDL_Delay(16 - spent);
    }
}
