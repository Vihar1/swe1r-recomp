#!/bin/bash
# Builds a debug APK (32-bit ARM). Needs: Android SDK + NDK, JDK 17, python3 with jinja2.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SDL_TAG=release-2.30.9
OUT="$ROOT/build/android"

cd "$ROOT"
mkdir -p build/owned
python3 scripts/GenerateGlobalHeaderFromSymbols.py
python3 standalone/tools/gen_owned_globals.py owned src/generated/globals.h android/global_sizes.txt \
    standalone/owned_extents.txt build/owned/globals_owned.h build/owned/globals_owned.c data=src/data
python3 android/align_blocks.py

rm -rf "$OUT"
git clone --depth 1 --branch $SDL_TAG https://github.com/libsdl-org/SDL.git "$OUT/SDL"
cp -r "$OUT/SDL/android-project" "$OUT/app-project"
cp -r "$OUT/SDL" "$OUT/app-project/app/jni/SDL"
cd "$OUT/app-project"
cp "$ROOT/android/CMakeLists.txt" app/jni/src/CMakeLists.txt

# switch the template from ndk-build to CMake, 32-bit only, with our own app id
python3 - "$ROOT" <<'PY'
import re, sys
p = 'app/build.gradle'; s = open(p).read()
s = re.sub(r"ndkBuild \{\s*arguments \"APP_PLATFORM=android-19\"\s*abiFilters [^\n]*\n\s*\}",
           'cmake {\n                arguments "-DANDROID_PLATFORM=android-21", "-DPORT_ROOT=%s"\n                abiFilters \'armeabi-v7a\'\n            }' % sys.argv[1], s, count=1)
s = re.sub(r"ndkBuild \{\s*path 'jni/Android.mk'\s*\}", "cmake {\n                path 'jni/CMakeLists.txt'\n            }", s, count=1)
s = s.replace('minSdkVersion 19', 'applicationId "org.swe1r.port"\n        minSdkVersion 21', 1)
# one fixed signing key, so a new build installs over the old one and keeps saves and game files
assert s.count('android {\n') == 1, 'SDL template changed'
s = s.replace('android {\n', 'android {\n    signingConfigs {\n        debug {\n            storeFile file("%s/android/debug.keystore")\n'
              '            storePassword "android"\n            keyAlias "androiddebugkey"\n            keyPassword "android"\n        }\n    }\n' % sys.argv[1], 1)
assert 'PORT_ROOT' in s and "path 'jni/CMakeLists.txt'" in s and 'org.swe1r.port' in s, 'SDL template changed'
open(p, 'w').write(s)
PY

# Controller sticks, triggers and D-pad are "motion" events. Android delivers them to the activity,
# but they never came out of SDL on a OnePlus 9, so the activity hands the values to the game itself.
python3 - <<'PY'
p = 'app/src/main/java/org/libsdl/app/SDLActivity.java'; s = open(p).read()
anchor = '    @Override\n    public boolean dispatchKeyEvent(KeyEvent event) {'
assert s.count(anchor) == 1, 'SDL template changed'
s = s.replace(anchor, """    public static native void nativeSweAxes(float steer, float pitch, float brake, float thrust, float hatX, float hatY, float roll);

    @Override
    public boolean dispatchGenericMotionEvent(android.view.MotionEvent event) {
        if (!mBrokenLibraries
                && (event.getSource() & android.view.InputDevice.SOURCE_JOYSTICK) == android.view.InputDevice.SOURCE_JOYSTICK
                && event.getActionMasked() == android.view.MotionEvent.ACTION_MOVE) {
            nativeSweAxes(event.getAxisValue(android.view.MotionEvent.AXIS_X),
                    event.getAxisValue(android.view.MotionEvent.AXIS_RZ),
                    Math.max(event.getAxisValue(android.view.MotionEvent.AXIS_LTRIGGER), event.getAxisValue(android.view.MotionEvent.AXIS_BRAKE)),
                    Math.max(event.getAxisValue(android.view.MotionEvent.AXIS_RTRIGGER), event.getAxisValue(android.view.MotionEvent.AXIS_GAS)),
                    event.getAxisValue(android.view.MotionEvent.AXIS_HAT_X),
                    event.getAxisValue(android.view.MotionEvent.AXIS_HAT_Y),
                    event.getAxisValue(android.view.MotionEvent.AXIS_Z));
            return true;
        }
        return super.dispatchGenericMotionEvent(event);
    }

""" + anchor)
open(p, 'w').write(s)
PY
# High resolution fonts, fetched from the decompilation project at a fixed version.
# With git, not raw file downloads: those failed on GitHub's build machines (curl exit 22).
FONT_COMMIT=07235cbc6181156d2f2a05d65c63f98076da3e26
git init -q "$OUT/upstream"
git -C "$OUT/upstream" remote add origin https://github.com/tim-tim707/SW_RACER_RE.git
git -C "$OUT/upstream" sparse-checkout set assets/textures/fonts
git -C "$OUT/upstream" fetch -q --depth 1 --filter=blob:none origin $FONT_COMMIT
git -C "$OUT/upstream" checkout -q FETCH_HEAD
mkdir -p app/src/main/assets/fonts
python3 "$ROOT/android/hd_fonts.py" "$OUT/upstream/assets/textures/fonts" app/src/main/assets/fonts

[ "${STAGE_ONLY:-}" = 1 ] && exit 0
chmod +x gradlew
./gradlew assembleDebug --no-daemon
cp app/build/outputs/apk/debug/app-debug.apk "$ROOT/build/swe1r-debug.apk"
echo "APK: build/swe1r-debug.apk"
