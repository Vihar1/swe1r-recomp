/* Input without DirectInput: the front end reports keys and a pointer, the game reads them
   through the same functions as on PC. The three readers are copied from Platform/stdControl.c. */
#include <windows.h>
#include <string.h>
#include "types.h"
#include "globals.h"
#include <macros.h>
#include "engine_config.h"
#include "Platform/stdControl.h"
#include "Swr/swrUI.h"
#include "input.h"

#define NKEYS 528 /* size of stdControl_aKeyInfos; writing past it corrupts other globals */
static unsigned char wanted[NKEYS], tapped[NKEYS];
static float strength[NKEYS]; /* analog amount per key, see input_strength */
static int pointer_x = 632, pointer_y = 8, click_delay, click_held, click_release;

/* Window_AddKeyEvent from Win95/Window.c, which is not built here */
static void add_window_event(int vk, int dik, int down) {
    if (!enableWindowInput || WindowsInputStackSize >= 64u) return;
    WindowsInputItem *items = &WindowsInputStack;
    items[WindowsInputStackSize++] = (WindowsInputItem){
        .virtualKeyCode = vk,
        .keystrokeMessageFlags = (dik & 0x7f) | (dik & 0x80 ? 0x100 : 0),
        .keydown = down,
    };
}

void input_key(int dik, int vk, int down) {
    if (dik <= 0 || dik >= 0x100 || wanted[dik] == !!down) return;
    wanted[dik] = !!down;
    if (down) tapped[dik] = 1;
    add_window_event(vk, dik, down);
    swrUI_HandleKeyEvent(vk, down);
}

/* The A button. In menus it is Enter. While driving (RT does the throttle) it toggles "boost fill":
   the game charges boost while the stick is held forward, so hold it forward for the player. */
static int driving, fill_on, enter_down;
void port_player_driving(void) { driving = 2; } /* the game, every frame the player's pod is controlled */
void port_boost_started(void) { fill_on = 0; }
int input_boost_fill(void) { return fill_on; }
int input_driving(void) { return driving > 0; }
void input_accept_button(int down) {
    if (down && driving) {
        fill_on = !fill_on;
    } else if (down || enter_down) {
        enter_down = down;
        input_key(0x1C, 0x0D, down);
    }
}


/* A touch moves the cursor at once and clicks two frames later, after the menu has noticed
   which item is under it. */
void input_pointer(int x, int y) { pointer_x = x; pointer_y = y; }
void input_button(int down) {
    if (down) { click_delay = 2; click_release = 0; } else click_release = 1;
}

int stdConsole_GetCursorPos(int *x, int *y) {
    if (!x || !y) return 0;
    *x = pointer_x; *y = pointer_y;
    return 1;
}

static void set_key(int key, int down) {
    if (down && !stdControl_aKeyInfos[key]) {
        stdControl_aKeyInfos[key] = 1;
        stdControl_g_aKeyPressCounter[key]++;
    } else if (!down) {
        stdControl_aKeyInfos[key] = 0;
    }
}

void stdControl_ReadControls(void) {
    stdControl_bControlsActive = 1;
    if (driving) driving--;
    /* off when the race stops controlling the pod (pause, finish) or the player pulls back */
    if (!driving || strength[0xD0] > 0.5f || wanted[0xD0]) fill_on = 0;
    memset(stdControl_aKeyIdleTimes, 0, sizeof(stdControl_aKeyIdleTimes));
    memset(stdControl_g_aKeyPressCounter, 0, sizeof(stdControl_g_aKeyPressCounter));
    stdControl_bControlsIdle = 1;
    stdControl_curReadTime = timeGetTime();
    stdControl_readDeltaTime = stdControl_curReadTime - stdControl_lastReadTime;
    if (stdControl_readDeltaTime == 0) stdControl_readDeltaTime = 1;
    memset(stdControl_aAxisPos, 0, 0xF0u);
    sithControl_secFPS = 1.0 / (double)stdControl_readDeltaTime;
    sithControl_msecFPS = 1000.0 / (double)stdControl_readDeltaTime;

    if (click_delay > 0 && --click_delay == 0) wanted[STDCONTROL_MOUSE_KEY_BASE] = tapped[STDCONTROL_MOUSE_KEY_BASE] = 1;
    else if (click_release && click_delay == 0) wanted[STDCONTROL_MOUSE_KEY_BASE] = click_release = 0;

    /* a press shorter than one frame still counts for that frame */
    for (int k = 0; k < NKEYS; k++) {
        set_key(k, wanted[k] || tapped[k]);
        tapped[k] = 0;
    }
    stdControl_lastReadTime = stdControl_curReadTime;
}

// 0x00485880
int stdControl_ReadKey(unsigned int keyNum, int* pNumPressed)
{
    if (keyNum < 0)
        return 0;
    if (!stdControl_bControlsActive)
    {
        if (pNumPressed)
            *pNumPressed = 0;
        return 0;
    }

    if (pNumPressed)
        *pNumPressed += stdControl_g_aKeyPressCounter[keyNum];

    if (stdControl_bControlsIdle && stdControl_aKeyInfos[keyNum])
        stdControl_bControlsIdle = 0;

    return stdControl_aKeyInfos[keyNum];
}

// 0x004857b0
static RETAIL_FP long double read_digital_key(unsigned int keyId)
{
    unsigned int heldMs;
    long double value; // retail returns the product unrounded

    if (stdControl_bControlsActive == 0) {
        return 0.0f;
    }
    heldMs = stdControl_aKeyIdleTimes[keyId];
    if (heldMs == 0) {
        if (stdControl_aKeyInfos[keyId] == 0) {
            return 0.0f;
        }
        heldMs = stdControl_readDeltaTime;
    }
    if (heldMs >= (unsigned int)stdControl_readDeltaTime) {
        heldMs = stdControl_readDeltaTime;
    }
    value = (long double)heldMs * sithControl_secFPS;
    if (stdControl_bControlsIdle != 0 && value != 0.0f) {
        stdControl_bControlsIdle = 0;
    }
    return value;
}

/* A stick reports how far it is pushed; the game's steering takes that in place of a full key press. */
void input_strength(int dik, float amount) { if (dik > 0 && dik < NKEYS) strength[dik] = amount; }

RETAIL_FP long double stdControl_ReadKeyAsAxis(unsigned int keyId) {
    if (fill_on && keyId == 0xC8) return 1.0f; /* boost fill: stick forward (the Up arrow) */
    if (keyId < NKEYS && strength[keyId] > 0) return strength[keyId];
    return read_digital_key(keyId);
}

// 0x004856e0
RETAIL_FP long double stdControl_ReadAxis(int controlId)
{
    int delta;
    int magnitude;
    long double value; // retail returns the product unrounded

    if (stdControl_bControlsActive == 0) {
        return 0.0f;
    }
    if ((stdControl_aAxes[controlId].flags & STDCONTROL_AXIS_ENABLED) == 0) {
        return 0.0f;
    }
    delta = stdControl_aAxisPos[controlId] - stdControl_aAxes[controlId].xOffset;
    if (delta == 0) {
        return 0.0f;
    }
    if ((stdControl_aAxes[controlId].flags & STDCONTROL_AXIS_UNKNOWN_8) == 0 && stdControl_aAxes[controlId].yOffset != 0) {
        magnitude = delta < 0 ? -delta : delta;
        if (magnitude < stdControl_aAxes[controlId].yOffset) {
            return 0.0f;
        }
    }
    value = stdControl_aAxes[controlId].fltMedian * delta;
    if ((value < 0.0f ? -value : value) <= (float)STDCONTROL_AXIS_MIN_VALUE) {
        value = 0.0f;
    }
    if (stdControl_bControlsIdle != 0 && value != 0.0f) {
        stdControl_bControlsIdle = 0;
    }
    return value;
}

/* keyboard navigation warps the cursor onto the focused item; without this the focus is lost */
void stdConsole_SetCursorPos(int x, int y) { pointer_x = x; pointer_y = y; }
