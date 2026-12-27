# Run from the repo root after compat/check_compile.sh and header generation.
F="-std=gnu11 -fshort-wchar -D_GNU_SOURCE -fms-extensions -Icompat -Isrc -Isrc/generated -Istandalone -Ibuild/owned -DSWR_STANDALONE=1 -DSWR_DATA_RELOC=1 -DSWR_GLOBALS_OWNED=1 -w -O2 -fsigned-char -fno-strict-aliasing"
rm -rf build/obj; mkdir -p build/obj
arm-linux-gnueabihf-gcc -g $F -c headless/video.c -o build/video.o
arm-linux-gnueabihf-gcc -O2 -g $F -c headless/fonts.c -o build/fonts.o
arm-linux-gnueabihf-gcc -O2 -g $F -c headless/audio.c -o build/audio.o
arm-linux-gnueabihf-gcc -g $F -c headless/input.c -o build/input.o
arm-linux-gnueabihf-gcc -O2 -g $F -c headless/render.c -o build/render.o
for f in $(cat /tmp/ok.txt) build/owned/globals_owned.c; do arm-linux-gnueabihf-gcc -c $F -fno-toplevel-reorder -fno-common $f -o build/obj/$(echo $f | tr / _).o || exit 1; done
arm-linux-gnueabihf-gcc -std=gnu11 -fshort-wchar -fno-builtin -w -static build/obj/*.o headless/crt.c build/video.o build/render.o build/input.o build/audio.o build/fonts.o headless/stubs.c headless/main.c -lm -lpthread -o build/racer_headless
arm-linux-gnueabihf-gcc -g $F -c headless/video.c -o build/video.o
arm-linux-gnueabihf-gcc -O2 -g $F -c headless/fonts.c -o build/fonts.o
arm-linux-gnueabihf-gcc -O2 -g $F -c headless/audio.c -o build/audio.o
arm-linux-gnueabihf-gcc -g $F -c headless/input.c -o build/input.o
arm-linux-gnueabihf-gcc -O2 -g $F -c headless/render.c -o build/render.o
arm-linux-gnueabihf-gcc -g $F -w -c headless/load_test.c -o build/load_test.o
arm-linux-gnueabihf-gcc -std=gnu11 -fshort-wchar -fno-builtin -g -w -static build/obj/*.o build/load_test.o headless/crt.c build/video.o build/render.o build/input.o build/audio.o build/fonts.o headless/stubs.c -lm -lpthread -o build/load_test
arm-linux-gnueabihf-gcc -g $F -c headless/boot.c -o build/boot.o
arm-linux-gnueabihf-gcc -std=gnu11 -fshort-wchar -fno-builtin -g -w -static build/obj/*.o build/boot.o build/video.o build/render.o build/input.o build/audio.o build/fonts.o headless/crt.c headless/stubs.c -lm -lpthread -o build/boot
