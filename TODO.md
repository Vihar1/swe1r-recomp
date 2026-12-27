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
- [ ] Confirm widescreen and the 3x draw distance on the phone
- [ ] Widescreen: check lens flare and other 2D effects line up near the screen edges
- [ ] Check the flickering seen on vehicle selection is gone with the new renderer
- [ ] Confirm shadows, fog and sky color on the phone
- [ ] Confirm on the phone: canyon stripes and white blocks gone, pods no longer cut off, fog distance, HD fonts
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
- [ ] Widescreen: move map, engine status and speedometer out towards the screen edges (check which side each belongs to)
- [ ] Speedometer does not show 0 when the pod is stopped
- [ ] Pop-in still visible in the fog: restore the original fog distance, and check how far objects are really drawn (the original setting here is DRAWDISTANCE=3)
- [ ] LB (boost) should also switch boost off again, without releasing the throttle for a moment
- [ ] Confirm the depth fix: no sky showing through walls, no flicker where ground meets walls or columns
