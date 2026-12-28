/* Android front end: finds the game files, runs the game's startup and main loop, shows each frame. */
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include "input.h"
#include "gpu.h"
#include "audio.h"
#include <GLES2/gl2.h>

int gles_init(int width, int height);
void gles_draw(GpuTex *, int, int, int, const void *, const uint16_t *, int, const uint8_t *, int);
void gles_background(uint8_t, uint8_t, uint8_t);
void gles_clear(void);
void gles_resize(int width, int height);

int Main_Startup(char *cmdline);
void swrMain2_GuiAdvance(void);
int swrUI_IsTextEntryActive(void);

static SDL_Window *window;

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
    case SDL_CONTROLLER_BUTTON_A: input_accept_button(down); break;       /* accept; boost fill in a race */
    case SDL_CONTROLLER_BUTTON_B:
    case SDL_CONTROLLER_BUTTON_START: press(K_ESC, down); break;          /* back, pause */
    case SDL_CONTROLLER_BUTTON_X: input_key(0x13, 'R', down); break;      /* repair */
    case SDL_CONTROLLER_BUTTON_Y: press(K_TAB, down); break;              /* look back */
    case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: press(K_SPACE, down); break; /* slide */
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: press(K_SHIFT, down); break; /* boost */
    case SDL_CONTROLLER_BUTTON_RIGHTSTICK: input_key(0x12, 'E', down); break; /* special */
    case SDL_CONTROLLER_BUTTON_BACK: press(K_CTRL, down); break;          /* camera */
    case SDL_CONTROLLER_BUTTON_DPAD_UP: press(K_UP, down); break;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN: press(K_DOWN, down); break;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT: press(K_LEFT, down); break;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: press(K_RIGHT, down); break;
    }
}
/* Sticks, triggers and D-pad, sent by the activity from Android's UI thread (see build.sh).
   Values are -1..1, triggers 0..1. The game thread picks them up in apply_axes(). */
static volatile float axis_steer, axis_pitch, axis_brake, axis_thrust, axis_hat_x, axis_hat_y, axis_roll;

__attribute__((visibility("default"))) void Java_org_libsdl_app_SDLActivity_nativeSweAxes(
    void *env, void *cls, float steer, float pitch, float brake, float thrust, float hat_x, float hat_y, float roll) {
    axis_steer = steer; axis_pitch = pitch; axis_brake = brake; axis_thrust = thrust;
    axis_hat_x = hat_x; axis_hat_y = hat_y; axis_roll = roll;
}

/* Stick position to steering amount: a small dead zone, then gentle near the middle. */
static float deflection(float v) {
    const float dead = 0.12f;
    if (v <= dead) return 0.0f;
    float t = (v - dead) / (0.95f - dead); /* full lock slightly before the end of travel */
    if (t > 1.0f) t = 1.0f;
    return t * (0.4f + 0.6f * t);
}

/* Only changes are reported, so a resting stick never releases a key held on a button. */
static void apply_axes(void) {
    /* proportional steering and pitch; the D-pad stays full strength */
    input_strength(keys[K_LEFT].dik, axis_hat_x < -0.5f ? 1.0f : deflection(-axis_steer));
    input_strength(keys[K_RIGHT].dik, axis_hat_x > 0.5f ? 1.0f : deflection(axis_steer));
    input_strength(keys[K_UP].dik, axis_hat_y < -0.5f ? 1.0f : deflection(-axis_pitch));
    input_strength(keys[K_DOWN].dik, axis_hat_y > 0.5f ? 1.0f : deflection(axis_pitch));

    static int held[8];
    int now[8] = {
        axis_steer < -0.4f || axis_hat_x < -0.5f, axis_steer > 0.4f || axis_hat_x > 0.5f,
        axis_pitch < -0.4f || axis_hat_y < -0.5f, axis_pitch > 0.4f || axis_hat_y > 0.5f,
        axis_brake > 0.4f, axis_thrust > 0.3f,
        axis_roll < -0.6f, axis_roll > 0.6f, /* a firm push, so pitching does not roll by accident */
    };
    for (int i = 0; i < 8; i++) {
        if (now[i] == held[i]) continue;
        held[i] = now[i];
        if (i < 4) press((const int[]){ K_LEFT, K_RIGHT, K_UP, K_DOWN }[i], now[i]);
        else if (i == 4) input_key(KEY_S, now[i]);
        else if (i == 5) input_key(KEY_W, now[i]);
        else if (i == 6) input_key(0x1E, 'A', now[i]); /* roll left */
        else input_key(0x20, 'D', now[i]);             /* roll right */
    }
}

static void touch(int x, int y) {
    int w, h;
    SDL_GetWindowSize(window, &w, &h);
    int pw = w, ph = w * 3 / 4;
    if (ph > h) { ph = h; pw = h * 4 / 3; }
    input_pointer((x - (w - pw) / 2) * 640 / pw, (y - (h - ph) / 2) * 480 / ph);
}

/* Diagnostics: what does the controller actually send? (first 400 events) */
static void log_input(const SDL_Event *e) {
    static int left = 400;
    static signed char last_axis[SDL_CONTROLLER_AXIS_MAX];
    if (left <= 0) return;
    switch (e->type) {
    case SDL_JOYDEVICEADDED: {
        SDL_Joystick *j = SDL_JoystickOpen(e->jdevice.which);
        if (j) { fprintf(stderr, "input: %d axes, %d hats, %d buttons\n", SDL_JoystickNumAxes(j), SDL_JoystickNumHats(j), SDL_JoystickNumButtons(j)); SDL_JoystickClose(j); }
        fprintf(stderr, "input: device '%s', recognised as gamepad: %d\n", SDL_JoystickNameForIndex(e->jdevice.which), (int)SDL_IsGameController(e->jdevice.which));
        break;
    }
    case SDL_KEYDOWN: case SDL_KEYUP:
        fprintf(stderr, "input: key scancode=%d android-or-sdl sym=0x%x %s\n", (int)e->key.keysym.scancode, (unsigned)e->key.keysym.sym, e->type == SDL_KEYDOWN ? "down" : "up");
        break;
    case SDL_CONTROLLERBUTTONDOWN: case SDL_CONTROLLERBUTTONUP:
        fprintf(stderr, "input: pad button %s %s\n", SDL_GameControllerGetStringForButton(e->cbutton.button), e->type == SDL_CONTROLLERBUTTONDOWN ? "down" : "up");
        break;
    case SDL_CONTROLLERAXISMOTION: {
        int now = e->caxis.value > 16000 ? 1 : e->caxis.value < -16000 ? -1 : 0;
        if (e->caxis.axis >= SDL_CONTROLLER_AXIS_MAX || last_axis[e->caxis.axis] == now) return;
        last_axis[e->caxis.axis] = now;
        fprintf(stderr, "input: pad axis %s now %d\n", SDL_GameControllerGetStringForAxis(e->caxis.axis), now);
        break;
    }
    case SDL_JOYBUTTONDOWN: fprintf(stderr, "input: raw button %d\n", e->jbutton.button); break;
    case SDL_JOYAXISMOTION:
        if (e->jaxis.value < 24000 && e->jaxis.value > -24000) return;
        { static unsigned seen; if (seen & (1u << (e->jaxis.axis & 31))) return; seen |= 1u << (e->jaxis.axis & 31); }
        fprintf(stderr, "input: raw axis %d moved\n", e->jaxis.axis); break;
    case SDL_JOYHATMOTION: fprintf(stderr, "input: raw hat %d\n", e->jhat.value); break;
    default: return;
    }
    left--;
}

static int sound_rate = 44100;
static void SDLCALL sound_callback(void *unused, Uint8 *stream, int len) {
    audio_mix((int16_t *)stream, len / 4, sound_rate);
}
static int open_sound(void) {
    SDL_AudioSpec want = { 0 }, have;
    want.freq = 44100; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = 1024; want.callback = sound_callback;
    SDL_AudioDeviceID device = 0;
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) == 0)
        device = SDL_OpenAudioDevice(NULL, 0, &want, &have, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
    if (!device) { fprintf(stderr, "no sound: %s\n", SDL_GetError()); return 0; }
    sound_rate = have.freq;
    SDL_PauseAudioDevice(device, 0);
    fprintf(stderr, "sound: %d Hz\n", have.freq);
    return 1;
}

/* files packed into the APK (the HD fonts) */
extern size_t (*port_read_asset)(const char *name, void *out, size_t size);
static size_t read_asset(const char *name, void *out, size_t size) {
    SDL_RWops *f = SDL_RWFromFile(name, "rb");
    if (!f) return 0;
    size_t got = SDL_RWread(f, out, 1, size);
    SDL_RWclose(f);
    return got;
}

static void pump(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        int dik, vk;
        log_input(&e);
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
        /* touches arrive as mouse events */
        case SDL_MOUSEMOTION: touch(e.motion.x, e.motion.y); break;
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP:
            touch(e.button.x, e.button.y);
            input_button(e.type == SDL_MOUSEBUTTONDOWN);
            break;
        case SDL_CONTROLLERDEVICEADDED: SDL_GameControllerOpen(e.cdevice.which); break;
        case SDL_CONTROLLERBUTTONDOWN:
        case SDL_CONTROLLERBUTTONUP: pad_button(e.cbutton.button, e.type == SDL_CONTROLLERBUTTONDOWN); break;
        }
    }
    apply_axes();
    /* show the on-screen keyboard while the game has a text field open */
    static int typing;
    if (swrUI_IsTextEntryActive() != typing) {
        typing = !typing;
        if (typing) SDL_StartTextInput(); else SDL_StopTextInput();
    }
}

static unsigned presented;

static void present(void) {
    SDL_GL_SwapWindow(window);
    int w, h;
    SDL_GL_GetDrawableSize(window, &w, &h);
    gles_resize(w, h); /* follows rotation */
    gles_clear();
    if (++presented % 300 == 0) {
        static Uint32 last;
        Uint32 now = SDL_GetTicks();
        fprintf(stderr, "frames %u, %.1f per second, GL error 0x%x\n", presented, 300000.0 / (now - last), glGetError());
        last = now;
    }
}
static const GpuBackend backend = { gles_draw, gles_background, present };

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

/* Creates the window and GL context, logging every failure; waits for Android's surface. */
static int open_screen(void) {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3); /* textures of any size may repeat */
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    for (int attempt = 0; !window && attempt < 15; attempt++) {
        window = SDL_CreateWindow("SWE1 Racer", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 640, 480,
                                  SDL_WINDOW_OPENGL | SDL_WINDOW_FULLSCREEN_DESKTOP);
        if (window) break;
        fprintf(stderr, "window attempt %d: %s\n", attempt, SDL_GetError());
        SDL_PumpEvents();
        SDL_Delay(200);
    }
    if (!window || !SDL_GL_CreateContext(window)) { fprintf(stderr, "GL context: %s\n", SDL_GetError()); return 0; }
    SDL_GL_SetSwapInterval(1);
    int w, h;
    SDL_GL_GetDrawableSize(window, &w, &h);
    fprintf(stderr, "screen %dx%d, GPU %s, %s\n", w, h, (const char *)glGetString(GL_RENDERER), (const char *)glGetString(GL_VERSION));
    if (!gles_init(w, h)) { fprintf(stderr, "shader setup failed\n"); return 0; }
    gpu_backend = &backend;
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
    SDL_SetHint(SDL_HINT_ACCELEROMETER_AS_JOYSTICK, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) { fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); _exit(1); }
    if (!open_screen()) return fail("Could not open the screen. See log.txt.");

    if (access("data/lev01/out_modelblock.bin", R_OK) != 0) {
        char text[512];
        snprintf(text, sizeof text, "Copy your game's data folder into:\n%s\nthen start the app again.", dir);
        return fail(text);
    }

    SDL_StopTextInput(); /* SDL starts with it on */
    port_read_asset = read_asset;
    static char with_sound[] = "", silent[] = "-s"; /* -s: the game's own no-sound switch */
    char *cmdline = open_sound() ? with_sound : silent;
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
        audio_update();
        Uint32 spent = SDL_GetTicks() - start;
        if (spent < 16) SDL_Delay(16 - spent);
    }
}
