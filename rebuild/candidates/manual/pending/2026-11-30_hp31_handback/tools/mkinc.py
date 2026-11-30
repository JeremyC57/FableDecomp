#!/usr/bin/env python3
"""mkinc.py <dest> [<overlay-root> [token]]: per-entry mirror of the repo's rebuild/include (RHP26-4: never a symlink to the tree itself):
top-level entries and every engine/ / stlport/ file symlinked (`ln -sfn`), then each file under <overlay-root> copied in as a real file;
with `token`, a line `int HP31_TOKEN_<n>;` is appended to each overlay file (the planted control)."""
import os, sys, subprocess, shutil
R = '/home/user/FableDecomp/rebuild/include'; d = sys.argv[1]; ov = sys.argv[2] if len(sys.argv) > 2 else None; tok = len(sys.argv) > 3
assert not os.path.exists(d), d
def ln(src, dst):
    os.makedirs(dst, exist_ok=True); es = [src + '/' + e for e in sorted(os.listdir(src))]
    for i in range(0, len(es), 500): subprocess.run(['ln', '-sfn', '-t', dst] + es[i:i + 500], check=True)
subs = set()
if ov:
    for root, _, fs in os.walk(ov):
        for f in fs: subs.add(os.path.relpath(root, ov).split('/')[0])
os.makedirs(d)
for e in sorted(os.listdir(R)):
    if e in subs and os.path.isdir(R + '/' + e): ln(R + '/' + e, d + '/' + e)
    else: subprocess.run(['ln', '-sfn', R + '/' + e, d + '/' + e], check=True)
n = 0
if ov:
    for root, _, fs in os.walk(ov):
        for f in fs:
            rel = os.path.relpath(os.path.join(root, f), ov); t = d + '/' + rel
            os.unlink(t) if os.path.islink(t) else None
            shutil.copy(os.path.join(root, f), t)
            if tok:
                n += 1; open(t, 'a').write('\nint HP31_TOKEN_%d;\n' % n)
            print('real', rel)
print('INC_OK', d)
