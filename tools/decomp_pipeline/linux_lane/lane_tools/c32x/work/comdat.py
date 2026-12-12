#!/usr/bin/env python3
"""comdat.py <symbol> <obj>...: per object, the COMDAT selection, raw size and sha1 (12 hex) of the section that defines <symbol>
(`<obj> sel <n> size <bytes> <sha1>`, or `<obj> undefined/absent`). Equal sha1 = byte-identical copies (the gained-copy waiver)."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
import coff
sym = sys.argv[1]
for o in sys.argv[2:]:
    hit = [s for s in coff.read(o) if s["name"] == sym]
    d = [s for s in hit if s["sec"] > 0]
    if d: s = d[0]; print(f"{os.path.basename(o)} sel {s['sel']} size {s['size']} {s['sha1']}")
    else: print(f"{os.path.basename(o)} {'undefined' if hit else 'absent'}")
