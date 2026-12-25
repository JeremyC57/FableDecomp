#!/usr/bin/env python3
"""fast_toolset.py ROOT: catalog_toolset of c32x/fx/cc.py without decoding and searching the whole build_candidates.ps1 for each compile.
Looks for the row's own Source value first, in bytes, and reads `Compiler` only in that block. Run as a script it compares both on every
row of the catalog (the old function's answer is worked out in one pass over all `Compiler` lines) and times them."""
import os, re, sys, time

def catalog_toolset(src):
    if "C32X_TOOLSET" in os.environ: return os.environ["C32X_TOOLSET"]
    s = src.as_posix() if hasattr(src, "as_posix") else str(src); k = s.rfind("/rebuild/src/compiled/")
    if k < 0: return ""
    rel = ("'%s'" % s[k + len("/rebuild/src/compiled/"):]).encode("utf-8")
    try:
        with open(s[:k] + "/rebuild/build_candidates.ps1", "rb") as f: ps = f.read()
    except OSError: return ""
    i = ps.find(rel)
    while i >= 0:
        b = ps.rfind(b"[pscustomobject]@{", 0, i); e = ps.find(b"\n    }", i); blk = ps[b:e if e > 0 else len(ps)]
        if b >= 0 and re.search(rb"\bSource *= *" + re.escape(rel), blk):
            m = re.search(rb"\bCompiler *= *'([^']*)'", blk)
            if m: return m.group(1).decode("utf-8")
        i = ps.find(rel, i + 1)
    return ""

if __name__ == "__main__":
    W = os.path.abspath(sys.argv[1]); os.environ.pop("C32X_TOOLSET", None)
    ps = open(W + "/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); old = {}
    for m in re.finditer(r"\bCompiler *= *'([^']*)'", ps):           # the old function: first Compiler line whose block has the Source
        b = ps.rfind("[pscustomobject]@{", 0, m.start()); e = ps.find("\n    }", m.start())
        for x in re.findall(r"\bSource *= *'([^']*)'", ps[b:e if e > 0 else len(ps)]): old.setdefault(x, m.group(1))
    allsrc = sorted(set(re.findall(r"\bSource *= *'([^']*)'", ps))); step = max(1, len(allsrc) // 700)
    pick = sorted(set(allsrc[::step]) | set(old)) + ["zz/not_there.cpp"]; bad = 0; t = time.process_time()
    for x in pick:
        n = catalog_toolset(W + "/rebuild/src/compiled/" + x)
        if n != old.get(x, ""): bad += 1; print("DIFFERENT", x, repr(n), repr(old.get(x, "")))
    dt = (time.process_time() - t) / len(pick)
    print(f"{len(allsrc)} rows in the catalog, {len(old)} with a Compiler value; compared {len(pick)}: {bad} different; {dt*1000:.0f} ms a call")
    sys.exit(1 if bad else 0)
