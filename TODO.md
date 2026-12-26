# SWE1 Racer Android port: to do

## In progress
- [ ] Confirm sound and music on the phone
- [ ] Sound: Doppler effect and smoother resampling (not implemented in the mixer)

## Controls
- [ ] Confirm proportional steering and pitch on the phone; adjust the stick curve if needed
- [ ] Confirm roll (right stick left/right) and Special (right stick click) on the phone
- [ ] Touch controls for driving (touch only works in menus)
- [ ] Controller rumble

## Picture and video
- [ ] Intro videos and cutscenes (currently skipped)
- [ ] Widescreen instead of 4:3 with black side bars
- [ ] Check the flickering seen on vehicle selection is gone with the new renderer

## Installing and data
- [ ] Confirm that an update installs over the old app and keeps saves (fixed signing key added)
- [ ] Get game files in without adb (import from Download)

## Testing and cleanup
- [ ] Test on the OnePlus Pad
- [ ] Model 156 (cutscene27b_scene) crashes the loader; see whether the game ever loads it
- [ ] Remove the diagnostic logging and unused test code

## Later
- [ ] Multiplayer
