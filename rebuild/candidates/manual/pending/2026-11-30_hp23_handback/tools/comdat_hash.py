#!/usr/bin/env python3
"""comdat_hash.py <symbol> <obj...>: for each object that defines <symbol>, a sha1 of its raw bytes plus its relocation list
(offset, type, target symbol name): equal hashes = byte-and-reloc identical copies (R1 / R10). Prints hash, length, object. No bytes."""
import sys, os, hashlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
sym = sys.argv[1]
for p in sys.argv[2:]:
    syms, secs, raw, relocs = K.coff(p); fns = K.functions(syms, secs)
    if sym not in fns: continue
    sc, a0, a1, cls = fns[sym]; b = raw(sc)[a0:a1]
    rl = [(o - a0, t, str(x)) for o, x, t in relocs(sc) if a0 <= o < a1]
    print(hashlib.sha1(b + repr(rl).encode()).hexdigest()[:16], len(b), os.path.basename(p))
