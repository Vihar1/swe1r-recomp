/* Runs the game's real startup with no display, then optionally a few frames. */
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <windows.h>
#include "types.h"
#include "globals.h"
#include "Main/swrMain.h"
#include "Main/swrMain2.h"
#include "input.h"
#include "audio.h"
#include <string.h>

static void scripted(int frame) {
    for (const char *p = getenv("INPUT"); p && *p; p = strchr(p, ' ') ? strchr(p, ' ') + 1 : NULL) {
        int at, x, y, dik, vk;
        if (sscanf(p, "%d:key:%x,%x", &at, &dik, &vk) == 3) { if (frame == at) input_key(dik, vk, 1); if (frame == at + 3) input_key(dik, vk, 0); }
        else if (sscanf(p, "%d:click:%d,%d", &at, &x, &y) == 3) { if (frame == at) { input_pointer(x, y); input_button(1); } if (frame == at + 5) input_button(0); }
    }
}

int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);
    static char cmdline[64] = "";
    printf("startup returned %d\n", Main_Startup(cmdline));
    int frames = argc > 1 ? atoi(argv[1]) : 0;
    for (int i = 0; i < frames; i++) { printf("frame %d\n", i); scripted(i); swrMain2_GuiAdvance(); audio_update(); if (getenv("SOUND")) { static FILE *out; static int16_t pcm[2 * 736]; if (!out) out = fopen(getenv("SOUND"), "wb"); audio_mix(pcm, 736, 44100); fwrite(pcm, 4, 736, out); } usleep(16000); }
    return 0;
}
