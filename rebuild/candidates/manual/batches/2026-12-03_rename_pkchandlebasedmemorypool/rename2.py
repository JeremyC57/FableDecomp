#!/usr/bin/env python3
"""Rename the libpk pool class CHandleBasedMemoryPool_012b4098 -> PKCHandleBasedMemoryPool (owner 2026-12-03).
Run from the repo root. Live areas only; dated batches, journals, naming logs, old labels and decision text stay as history."""
import os, re, sys, subprocess

OLD, NEW = "CHandleBasedMemoryPool_012b4098", "PKCHandleBasedMemoryPool"
OLDF = "CHandleBasedMemoryPool012b4098"
GUARD_OLD, GUARD_NEW = "FABLE_LIBPK_CHANDLEBASEDMEMORYPOOL_012B4098_H", "FABLE_LIBPK_PKCHANDLEBASEDMEMORYPOOL_H"
W = os.path.dirname(os.path.abspath(__file__))
SRC, TST = "rebuild/src/compiled/", "rebuild/tests/"

def sub(t): return t.replace(GUARD_OLD, GUARD_NEW).replace(OLD, NEW).replace(OLDF, NEW)

def rd(p):
    b = open(p, "rb").read()
    try: return b.decode("utf-8"), "utf-8"
    except UnicodeDecodeError: return b.decode("latin-1"), "latin-1"
def wr(p, t, enc): open(p, "wb").write(t.encode(enc))

changed = set()
def edit(p, fn=sub):
    t, enc = rd(p); n = fn(t)
    if n != t: wr(p, n, enc); changed.add(p)

# ---- 0. catalog plan for the class rows (module + name), from class_rows.tsv
rows = [l.rstrip("\n").split("\t") for l in open(W + "/class_rows.tsv") if l.strip()]
relabel, moves = [], {}
san = lambda s: re.sub(r"[^A-Za-z0-9]", "", s)
for a, mod, src, cat, leaf in rows:
    if a == "00c295b0":
        newsrc = "00/c2/stdvectorPKCHandleBasedMemoryPoolCHeader_Insertn_00c295b0.cpp"
    else:
        name = "GrowFreeArea" if a == "00c286f0" else cat.split("::")[-1]
        relabel.append((a, NEW, name))
        newsrc = "00/c2/%s_%s_%s.cpp" % (NEW, san(name), a)
    if src != newsrc: moves[src] = newsrc

# ---- 1. header + row files move
subprocess.run(["git", "mv", "rebuild/include/libpk/%s.h" % OLD, "rebuild/include/libpk/%s.h" % NEW], check=True)
pathmap = {}
for o, n in sorted(moves.items()):
    ot, nt = o[:-4] + "_test.cpp", n[:-4] + "_test.cpp"
    subprocess.run(["git", "mv", SRC + o, SRC + n], check=True); pathmap[o] = n
    if os.path.exists(TST + ot):
        subprocess.run(["git", "mv", TST + ot, TST + nt], check=True); pathmap[ot] = nt
open(W + "/pathmap.tsv", "w").write("".join("%s\t%s\n" % kv for kv in sorted(pathmap.items())))

# ---- 2. path references: every file that names an old path (ps1, manifest, catalog, includes in tests/funclets)
def pathsub(t):
    for o, n in pathmap.items():
        t = t.replace(o, n)
        bo, bn = o.split("/")[-1], n.split("/")[-1]
        t = t.replace(bo, bn)
    return t
refs = set()
for o in pathmap:
    bo = o.split("/")[-1]
    r = subprocess.run(["rg", "-l", "-F", bo, "rebuild/src", "rebuild/tests", "rebuild/include", "rebuild/build_candidates.ps1",
                        "rebuild/manifest", "rebuild/oracles"], capture_output=True, text=True)
    refs |= set(x for x in r.stdout.split() if x)
for p in sorted(refs): edit(p, pathsub)

# ---- 3. token rename in live files (census list with moved paths mapped) + tables
files = [l.strip() for l in open(W + "/live_files.txt") if l.strip()]
def mapped(f):
    for pre in (SRC, TST):
        if f.startswith(pre) and f[len(pre):] in pathmap: return pre + pathmap[f[len(pre):]]
    if f == "rebuild/include/libpk/%s.h" % OLD: return "rebuild/include/libpk/%s.h" % NEW
    return f
for f in map(mapped, files):
    if os.path.exists(f): edit(f)
for f in ["rebuild/oracles/self_symbols.tsv", "rebuild/oracles/reloc_bindings.tsv", "rebuild/oracles/data_vas.tsv",
          "rebuild/oracles/auto-re-candidates.tsv", "rebuild/manifest/functions.tsv", "rebuild/build_candidates.ps1"]:
    edit(f)

# ---- 4. the queue: only the tracked symbol column (field 3) of NAME_FIXES-shape lines; free-text decisions stay as written
def qsub(t):
    out = []
    for l in t.split("\n"):
        f = l.split("\t")
        if len(f) >= 3 and f[2].startswith("?") and OLD in f[2]:
            f[2] = f[2].replace(OLD, NEW); l = "\t".join(f)
        out.append(l)
    return "\n".join(out)
edit("rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv", qsub)

# ---- 5. catalog relabel (module + name) for the class rows
open(W + "/relabel.tsv", "w").write("".join("\t".join(r) + "\n" for r in relabel))
subprocess.run([sys.executable, "tools/decomp_pipeline/linux_lane/lane_tools/coordinator/relabel_tab.py", W + "/relabel.tsv"], check=True)

print("\n".join(sorted(changed))); print(len(changed), "files changed;", len(pathmap), "files moved;", len(relabel), "relabels", file=sys.stderr)
