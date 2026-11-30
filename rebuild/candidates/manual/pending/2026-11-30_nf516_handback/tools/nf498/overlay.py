#!/usr/bin/env python3
"""overlay.py <rows dir> <overlay root>: place <addr>.cpp files at <overlay>/rebuild/src/compiled/<Source> for a sandbox tracker run."""
import sys, os, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); A = sys.argv; sys.argv = [A[0]]
import ns498 as ns
ent = ns.landed_rows()
for f in sorted(os.listdir(A[1])):
    if not f.endswith(".cpp") or f.endswith("_test.cpp"): continue
    a = f[:-4]; d = os.path.join(A[2], "rebuild", "src", "compiled", ent[a]["Source"])
    os.makedirs(os.path.dirname(d), exist_ok=True); shutil.copyfile(os.path.join(A[1], f), d)
print("overlaid")
