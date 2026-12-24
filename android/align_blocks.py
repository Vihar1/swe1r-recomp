#!/usr/bin/env python3
"""The owned-global blocks are placed on 16-byte boundaries, but a few start at odd addresses in the
original EXE, which misaligns every word inside them (fatal on ARM). Pad those so that each block's
contents keep their original address modulo 16. Run from the repo root after generating headers."""
import glob, re

files = glob.glob('src/data/*.c') + ['build/owned/globals_owned.c', 'build/owned/globals_owned.h']
text = {f: open(f).read() for f in files}
rows = re.findall(r'\{0x([0-9a-f]+), \(void\*\)&swr_own_(\w+),', text['build/owned/globals_owned.c'])
for addr, name in rows:
    if int(addr, 16) % 4 == 0:
        continue
    pad, block = int(addr, 16) % 16, 'swr_own_' + name
    for f, s in text.items():
        marker = '/* padded %s */' % block
        if marker in s:
            continue  # done by an earlier run (regenerated headers lack the marker)
        d = re.search(r'struct __attribute__\(\(packed\)\) %s \{\n' % block, s)
        if d:
            s = s[:d.end()] + '    unsigned char _lead[%d];\n' % pad + s[d.end():]
        shift = lambda m: m[1] + hex(int(m[2], 16) + pad)
        s = re.sub(r'(&%s \+ )(0x[0-9a-f]+)' % block, shift, s)
        s = re.sub(r'(sizeof\(struct %s\) == )(0x[0-9a-f]+)' % block, shift, s)
        s = re.sub(r'(offsetof\(struct %s, \w+\) == )(0x[0-9a-f]+)' % block, shift, s)
        s = s.replace('(void*)&%s,' % block, '(void*)((unsigned char*)&%s + %s),' % (block, hex(pad)))
        if s != text[f]:
            text[f] = s + marker + '\n'
    print('padded', name, 'by', pad)
for f, s in text.items():
    open(f, 'w').write(s)
