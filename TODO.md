# SWE1 Racer Android port: to do

## In progress
- [ ] Confirm sound and music on the phone
- [ ] Sound: Doppler effect and smoother resampling (not implemented in the mixer)

## Controls
- [ ] Confirm proportional steering and pitch on the phone; adjust the stick curve if needed
- [ ] Roll on right stick left/right
- [ ] Button for the "Special" action
- [ ] Touch controls for driving (touch only works in menus)
- [ ] Controller rumble

## Picture and video
- [ ] Intro videos and cutscenes (currently skipped)
- [ ] Widescreen instead of 4:3 with black side bars
- [ ] Check the flickering seen on vehicle selection is gone with the new renderer

## Installing and data
- [ ] Sign builds with a fixed key, so updates install over the old app without losing saves
- [ ] Get game files in without adb (import from Download)

## Testing and cleanup
- [ ] Test on the OnePlus Pad
- [ ] Model 156 (cutscene27b_scene) crashes the loader; see whether the game ever loads it
- [ ] Remove the diagnostic logging and unused test code

## Later
- [ ] Multiplayer
