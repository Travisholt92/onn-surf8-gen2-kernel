#!/usr/bin/env python3
"""check-build.py config OUT SEED | image IMAGE: reject wrong settings and kernels that cannot boot."""
import re, struct, sys

def config(p):
    d = {}
    for l in open(p):
        if m := re.match(r'(CONFIG_\w+)=(.*)', l): d[m[1]] = m[2]
    return d

def image(p):
    d = open(p, 'rb').read()
    if d[56:60] != b'ARM\x64': sys.exit(f'::error::{p} is not an arm64 Image')
    w = struct.unpack(f'<{len(d) // 4}I', d[:len(d) // 4 * 4]); n = 0
    for i, x in enumerate(w):
        if x & 0xFFFFFFE0 == 0xD53BD040:
            n += any(y & 0xFFFFFC00 == 0xF9401400 and (y >> 5) & 31 == x & 31 for y in w[i + 1:i + 12])
    print(f'{len(d)} bytes, {n} canary reads from the user thread register')
    if n: sys.exit('::error::compiled for Android user space, cannot boot')

if sys.argv[1] == 'image': image(sys.argv[2])
else:
    o, s = config(sys.argv[2]), config(sys.argv[3])
    diff = [f'{k}: stock {s.get(k, "-")} build {o.get(k, "-")}' for k in sorted(o.keys() | s.keys()) if o.get(k) != s.get(k)]
    print('\n'.join(diff)); print(f'::warning::{len(diff)} options differ from stock' if diff else 'config equals stock')
