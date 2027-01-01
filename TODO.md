# SWE1 Racer Android port: to do

## In progress
- [ ] Confirm sound and music on the phone
- [ ] Sound: Doppler effect and smoother resampling (not implemented in the mixer)

## Controls
- [ ] Confirm proportional steering and pitch on the phone; adjust the stick curve if needed
- [ ] Confirm Special (right stick click) on the phone
- [ ] Touch controls for driving (touch only works in menus)
- [ ] Controller rumble

## Picture and video
- [ ] Intro videos and cutscenes (currently skipped)
- [ ] Widescreen: check lens flare and other 2D effects line up near the screen edges
- [ ] Check the flickering seen on vehicle selection is gone with the new renderer
- [ ] Confirm shadows, fog and sky color on the phone
- [ ] HD versions of the other 2D art (menu buttons, HUD)
- [x] Shadows and see-through walls: the game edits textures after loading; now implemented

## Installing and data
- [ ] Confirm that an update installs over the old app and keeps saves (fixed signing key added)
- [ ] Get game files in without adb (import from Download)

## Testing and cleanup
- [ ] Test on the OnePlus Pad
- [ ] Model 156 (cutscene27b_scene) crashes the loader; see whether the game ever loads it
- [ ] Remove the diagnostic logging and unused test code

## Later
- [ ] Multiplayer

- [ ] Opponent AI: harder difficulty or better behavior (not started; wait until asked)

## Reported on the OnePlus Pad (not started)
- [ ] Confirm on the phone: engine status at the left edge, map and speedometer at the right
- [x] Digit 0 missing from the speed dial (start-up data had a pointer where a font entry belongs)
- [x] LB (boost) also switches boost off again
- [x] A toggles boost charging in a race and confirms in menus (tested on the phone)
- [x] Depth fix confirmed on the device
- [ ] Confirm on the phone: the blue bar reaches both edges; fog and draw distance look like the original again

## Parked: fog and pop-in (work kept on the git branch `fog-popin`)
- [ ] The 3x draw distance, shorter fog and far-scenery fade were removed: the fog looked thick and the scenery behind it did not clear gradually
- [ ] Confirm on the phone: per-pixel fog looks like the PC game
- [ ] Confirm on the phone: own shadow sits under the pod in widescreen
- [ ] Confirm on the phone: other pods have shadows (AI racers now load the full pod model), and load times and frame rate are still fine
