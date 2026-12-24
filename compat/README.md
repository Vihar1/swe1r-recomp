# Android port: step 1 (compile the game code without Windows)

Base: elraro/swe1r-recomp @ cf0439f
Checked with arm-linux-gnueabihf-gcc (Linux, not the Android NDK). Compile only: nothing is linked or run.

Apply: git apply android-step1.patch

Required flags: -fshort-wchar (keeps Windows' 2-byte wchar_t layouts). The C library's wide-string
functions assume 4 bytes on Android, so they must not be used on game strings.

Before checking, generate headers as CMakeLists.txt does:
  python3 scripts/GenerateGlobalHeaderFromSymbols.py
  gen_owned_globals.py sizes (run the result on the target or under qemu-arm), then gen_owned_globals.py owned

Then: bash compat/check_compile.sh   (errors go to /tmp/err.txt)

src/generated/globals.c is deliberately unused and always fails.

# Step 2: headless link
bash compat/check_compile.sh && bash headless/link.sh
headless/stubs.c is the list of functions Android still has to provide. main() is empty:
this proves the objects link, not that the game runs.

# Step 3: load test
link.sh also builds build/load_test. Run it under qemu-arm from a folder holding data/lev01/*.bin:
  qemu-arm load_test spline|model|sprite [first_index]
Results with the GOG data: splines 91/91; models 322/323 (156, cutscene27b_scene, crashes on header
entry 0x80000002, cause not yet known); sprites 179/179 (needs data/default.mat).
It sets stdPlatform_hostServices_ptr by hand because startup is not wired up yet.

# Step 5: real startup
link.sh also builds build/boot, which calls Main_Startup (with the game's "-s" no-sound switch) and then
N frames of swrMain2_GuiAdvance: qemu-arm boot 300
headless/render.c is a software renderer; every 50th frame is saved as frameNNN.ppm. With the GOG data
images and config, frame100 shows the main menu.
headless/video.c fakes one 640x480 display and an empty depth buffer. 
Run without data/images or data/config: startup returns 1 and 300 frames complete.

# Step 7: Android app (not yet built with the NDK or run on a device)
android/build.sh makes build/swe1r-debug.apk (32-bit ARM); .github/workflows/android.yml runs it.
Copy the game's data folder to Android/data/org.swe1r.port/files/. Shows frames; no input or sound.
android/global_sizes.txt must be regenerated if the global declarations change.
