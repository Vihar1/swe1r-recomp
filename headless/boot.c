/* Runs the game's real startup with no display, then optionally a few frames. */
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <windows.h>
#include "types.h"
#include "globals.h"
#include "Main/swrMain.h"
#include "Main/swrMain2.h"

int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);
    static char cmdline[64] = "-s"; /* the game's own no-sound switch: audio is not ported yet */
    printf("startup returned %d\n", Main_Startup(cmdline));
    int frames = argc > 1 ? atoi(argv[1]) : 0;
    for (int i = 0; i < frames; i++) { printf("frame %d\n", i); swrMain2_GuiAdvance(); usleep(16000); }
    return 0;
}
