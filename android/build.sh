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
assert 'PORT_ROOT' in s and "path 'jni/CMakeLists.txt'" in s and 'org.swe1r.port' in s, 'SDL template changed'
open(p, 'w').write(s)
PY

# Controller sticks, triggers and D-pad are "motion" events, which Android gives only to the focused
# view; SDL listens on its surface alone. Hand them to SDL from the activity instead.
python3 - <<'PY'
p = 'app/src/main/java/org/libsdl/app/SDLActivity.java'; s = open(p).read()
anchor = '    @Override\n    public boolean dispatchKeyEvent(KeyEvent event) {'
assert s.count(anchor) == 1, 'SDL template changed'
s = s.replace(anchor, """    @Override
    public boolean dispatchGenericMotionEvent(android.view.MotionEvent event) {
        if (motionLogged < 80 && (motionSkip++ % 10) == 0) {
            motionLogged++;
            StringBuilder b = new StringBuilder("motion source=0x" + Integer.toHexString(event.getSource()) + " action=" + event.getActionMasked());
            int[] axes = { 0, 1, 11, 14, 15, 16, 17, 18, 22, 23 }; /* X Y Z RZ HAT_X HAT_Y LTRIGGER RTRIGGER GAS BRAKE */
            for (int a : axes) b.append(" a").append(a).append('=').append(Math.round(event.getAxisValue(a) * 100));
            android.util.Log.i("SWE1R", b.toString());
        }
        if ((event.getSource() & android.view.InputDevice.SOURCE_JOYSTICK) == android.view.InputDevice.SOURCE_JOYSTICK
                && event.getActionMasked() == android.view.MotionEvent.ACTION_MOVE) {
            SDLControllerManager.handleJoystickMotionEvent(event);
            return true;
        }
        return super.dispatchGenericMotionEvent(event);
    }

""" + anchor)
s = s.replace("    public boolean dispatchGenericMotionEvent(", "    private int motionLogged, motionSkip;\n\n    @Override\n    public boolean dispatchGenericMotionEvent(", 1).replace("    @Override\n    private int motionLogged", "    private int motionLogged",1)
open(p, 'w').write(s)
PY
[ "${STAGE_ONLY:-}" = 1 ] && exit 0
chmod +x gradlew
./gradlew assembleDebug --no-daemon
cp app/build/outputs/apk/debug/app-debug.apk "$ROOT/build/swe1r-debug.apk"
echo "APK: build/swe1r-debug.apk"
