/* Sound without Aureal A3D: the game drives audio.c through the A3D interfaces. */
#include <stdint.h>
void audio_update(void);                                 /* game thread, once per frame: refills music */
void audio_mix(int16_t *out, int frames, int out_rate);  /* any thread: stereo output */
