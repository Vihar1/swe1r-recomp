cd "$(dirname "$0")/.."; rm -f /tmp/err.txt; ok=0; n=0; : > /tmp/ok.txt
for f in $(find src -name '*.c' | sort); do n=$((n+1))
 if arm-linux-gnueabihf-gcc -c -std=gnu11 -fshort-wchar -D_GNU_SOURCE -fms-extensions -fmax-errors=20 $EXTRA -Isrc -Isrc/generated -Icompat -Istandalone -Ibuild/owned -DSWR_STANDALONE=1 -DSWR_DATA_RELOC=1 -DSWR_GLOBALS_OWNED=1 -Werror=implicit-function-declaration $f -o /tmp/o.o 2>>/tmp/err.txt; then ok=$((ok+1)); echo $f >>/tmp/ok.txt; fi
done; echo "$ok of $n compile"
