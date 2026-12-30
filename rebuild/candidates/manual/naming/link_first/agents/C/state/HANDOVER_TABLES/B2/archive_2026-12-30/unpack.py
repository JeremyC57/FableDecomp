"""unpack.py OUTDIR [TEXT] : writes the files of the bundles beside it to OUTDIR (only those whose path holds TEXT, if given) and checks every sha1. Last line UNPACKED n bad m."""
import glob, hashlib, os, sys
here = os.path.dirname(os.path.abspath(__file__)); out = sys.argv[1]; want = sys.argv[2] if len(sys.argv) > 2 else ''; n = bad = 0
for b in sorted(glob.glob(here + '/*_[0-9][0-9].txt')):
    t = open(b, 'rb').read(); i = 0
    while i < len(t):
        e = t.index(b'\n', i); tag, path, size, sha = t[i:e].decode('latin1').split('\t'); assert tag == '@@FILE'
        x = t[e + 1:e + 1 + int(size)]; i = e + 1 + int(size) + 1
        bad += hashlib.sha1(x).hexdigest() != sha
        path = os.path.normpath(path); assert not path.startswith(('/', '..'))
        if want in path: os.makedirs(os.path.dirname(os.path.join(out, path)) or '.', exist_ok=True); open(os.path.join(out, path), 'wb').write(x); n += 1
print('UNPACKED', n, 'bad', bad)
