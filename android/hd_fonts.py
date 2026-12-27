#!/usr/bin/env python3
"""Packs SW_RACER_RE's high resolution font pages (512x1024 PNG) into the game's 4-bit format.
Usage: hd_fonts.py <folder with the .png files> <output folder>"""
import struct, sys, zlib

def read_png(path):
    d = open(path, 'rb').read()
    assert d[:8] == b'\x89PNG\r\n\x1a\n', path
    i, idat = 8, b''
    while i < len(d):
        n, kind = struct.unpack('>I4s', d[i:i + 8])
        body = d[i + 8:i + 8 + n]
        if kind == b'IHDR':
            w, h, depth, color, _, _, interlace = struct.unpack('>IIBBBBB', body)
        elif kind == b'IDAT':
            idat += body
        i += 12 + n
    assert depth == 8 and color in (0, 2, 4, 6) and not interlace, 'unsupported PNG: ' + path
    bpp = {0: 1, 2: 3, 4: 2, 6: 4}[color]
    raw, stride = zlib.decompress(idat), w * bpp
    rows, prev = [], bytearray(stride)
    for y in range(h):
        f = raw[y * (stride + 1)]
        row = bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for x in range(stride):
            a = row[x - bpp] if x >= bpp else 0
            b, c = prev[x], prev[x - bpp] if x >= bpp else 0
            if f == 1: row[x] = (row[x] + a) & 255
            elif f == 2: row[x] = (row[x] + b) & 255
            elif f == 3: row[x] = (row[x] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                row[x] = (row[x] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(row)
        prev = row
    return w, h, bpp, rows

for name in ('font0_0', 'font1_0', 'font1_1', 'font1_2', 'font4_0'):
    w, h, bpp, rows = read_png('%s/%s.png' % (sys.argv[1], name))
    assert (w, h) == (512, 1024), name
    out = bytearray()
    for row in rows:
        gray = [sum(row[x * bpp:x * bpp + 3]) // 3 if bpp >= 3 else row[x * bpp] for x in range(w)]
        out += bytes((gray[x] & 0xF0) | (gray[x + 1] >> 4) for x in range(0, w, 2))
    open('%s/%s.i4' % (sys.argv[2], name), 'wb').write(out)
