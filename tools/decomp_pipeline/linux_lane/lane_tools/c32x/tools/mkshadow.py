#!/usr/bin/env python3
"""mkshadow.py <dst> <src_root> [rel=file ...]: a cheap shadow of a repo tree. <dst> is recreated; every top-level entry of
<src_root> becomes a symlink, and each overlay `rel=file` replaces the file at <rel> with a copy of <file>: the directories on
the way to <rel> become real directories whose other entries stay symlinks into <src_root>. A missing <rel> is created (new rows).
Used for tracker dry runs (tools/trksim2.sh) and for grading / pk_all against edited sources (fx/grade.sh new)."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import os, sys, shutil
dst, src = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
if os.path.lexists(dst): shutil.rmtree(dst) if os.path.isdir(dst) and not os.path.islink(dst) else os.unlink(dst)
os.makedirs(dst)
for n in os.listdir(src): os.symlink(os.path.join(src, n), os.path.join(dst, n))
def materialize(rel):
    """make dst/rel a real directory mirroring src/rel with symlinked children"""
    parts = [p for p in rel.split("/") if p]; cur = ""
    for p in parts:
        cur = f"{cur}/{p}" if cur else p; d = os.path.join(dst, cur)
        if os.path.islink(d):
            os.unlink(d); os.makedirs(d); s = os.path.join(src, cur)
            if os.path.isdir(s):
                for n in os.listdir(s): os.symlink(os.path.join(s, n), os.path.join(d, n))
        elif not os.path.exists(d): os.makedirs(d)
n = 0
for ov in sys.argv[3:]:
    if "=" not in ov: continue
    rel, f = ov.split("=", 1); rel = rel.strip("/")
    materialize(os.path.dirname(rel)); t = os.path.join(dst, rel)
    if os.path.lexists(t): os.unlink(t)
    shutil.copyfile(f, t); n += 1
print(f"shadow {dst}: {n} overlays")
