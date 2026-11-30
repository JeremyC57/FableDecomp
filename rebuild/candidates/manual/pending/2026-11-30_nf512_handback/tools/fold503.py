#!/usr/bin/env python3
"""fold503.py: the R498-5 fold tool (NF501 FOLD.md form, by script). For each split_pdb_multi address t:
  body A = the self row's HEAD source compiled with its catalog flags, leaf = the self spelling;
  body B = each other PDB-named spelling s of t: a landed BINDER of s (a row whose relocation binds s at t) compiled with ITS catalog flags
           (RHP3-1); B is graded only when that object DEFINES s (the pick-any COMDAT the binder's TU emits; no source is written by hand).
  grade(obj, sym): the .text section defining sym, its length v the retail function (catalog bytes, trailing int3 / nop trimmed), bytes
           equal outside relocation fields, and each relocation's retail target (reloc_identity.retail_target, addend taken from the
           compiled bytes) -> symbol.
  FOLD when A and B are both byte-equal at t, list the same (offset, kind, retail target) relocations, and each B symbol at a target
           equals that target's tracker self / PDB spelling, or A's symbol at that offset, or the pair is itself a listed fold.
usage: nohup python3 tools/fold503.py run <tag> <targets.txt> <rec.json> &   ->  work/fold_<tag>/FOLD.tsv, objects in work/fold_<tag>/obj
       (census compiles: no locks, R coordinator 2026-11-28; each compile has the verify_and_land 180 s limit; launch under timeout 900 x n)"""
import sys, os, re, json, struct, shutil, subprocess, collections
from pathlib import Path
A = Path(__file__).resolve().parent.parent; sys.path.insert(0, str(A / "tools")); import nf
R = Path("/home/user/FableDecomp"); sys.path.insert(0, str(R / "tools/decomp_pipeline"))
import verify_and_land as V, reloc_identity as RI
CLEAN = R / "tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py"
tag, tl, recp = sys.argv[2], sys.argv[3], sys.argv[4]
OUT = A / "work" / ("fold_" + tag); (OUT / "obj").mkdir(parents=True, exist_ok=True)
rec = json.load(open(recp)); cat = nf.catalog()
pdbs = set()
for fn, col in (("egor_pdb_names.tsv", 1), ("fablewin_pdb_names.tsv", 1), ("egod_carved_names.tsv", 0)):
    for l in open(R / "ghidra_out" / fn, encoding="utf-8", errors="replace"):
        f = l.rstrip("\n").split("\t")
        if len(f) > col: pdbs.add(f[col])
PRE_OK = {l.split()[1][2:] for l in open(A / "work" / "pre_fold.log") if len(l.split()) > 2 and l.split()[2] == "PASS"}   # clang precheck in an earlier call
TAB = collections.defaultdict(list)
for l in open(R / "rebuild/oracles/reloc_bindings.tsv", encoding="utf-8"):
    x = l.rstrip("\n").split("\t")
    if len(x) > 2: TAB[(x[0], x[1].lower())].append(x[2].lower())
folds = collections.defaultdict(set)
for l in open(R / "rebuild/oracles/fold_list.tsv", encoding="utf-8").read().splitlines()[1:]:
    x = l.split("\t")
    if len(x) > 2: folds[x[0].lower()].add(x[2]); folds[x[0].lower()].add(x[1])
def retail(t):
    b = bytes.fromhex(cat[t]["bytes"])
    while b and b[-1] in (0xCC, 0x90): b = b[:-1]
    return b
def build(a, key):
    """the HEAD object of landed row a (its catalog flags), cached as obj/<a>.obj"""
    dst = OUT / "obj" / (a + ".obj")
    if dst.exists(): return dst
    if a not in PRE_OK: print("PRECHECK_NOT_PASSED", a, file=sys.stderr); return None
    src = nf.src_of(a)
    if not src or not src.exists(): return None
    try:
        st, leaf, fl, obj, wd = nf.compile_one(a, src, "f" + key)
    except Exception as e:
        print("BUILD_ERROR", a, type(e).__name__, e, file=sys.stderr); return None
    if obj.exists(): shutil.copy(obj, dst)
    subprocess.run(["python3", str(CLEAN), str(A), str(wd)], capture_output=True)
    return dst if dst.exists() else None
def grade(obj, sym, t):
    secs, sl = nf.coff(obj)
    hit = [(v, s_) for i, n, v, s_, typ, scl in sl if n == sym and s_ > 0 and secs[s_ - 1]["name"].startswith(".text")]
    if not hit: return dict(v="NOT_DEFINED")
    v, s_ = hit[0]; sec = secs[s_ - 1]; data = sec["data"][v:]
    rb = retail(t); n = len(rb)
    # the function's own extent in its section: up to the next defined symbol in that section, else the section end
    nxt = sorted(vv for i, nn, vv, ss, typ, scl in sl if ss == s_ and vv > v and scl in (2, 3) and not nn.startswith("$"))
    fn = data[: (nxt[0] - v) if nxt else len(data)]
    while fn and fn[-1] in (0xCC, 0x90) and len(fn) > n: fn = fn[:-1]
    if len(fn) != n: return dict(v="SIZE %dv%d" % (len(fn), n))
    mask = bytearray(n); rel = []
    for off, s2, typ in sec["rel"]:
        o = off - v
        if o < 0 or o + 4 > n: continue
        for k in range(4): mask[o + k] = 1
        kind = "DISP32" if typ == 0x14 else "dir32"
        tgt = RI.retail_target(int(t, 16), o, kind, rb, fn)
        rel.append((o, kind, "%08x" % tgt, s2))
    eq = all(mask[i] or fn[i] == rb[i] for i in range(n))
    return dict(v="EQ" if eq else "BYTES_DIFF", rel=rel, sha=__import__("hashlib").sha1(bytes(0 if mask[i] else fn[i] for i in range(n))).hexdigest()[:12])
def self_of(x):
    r = rec.get(x, {}); return r.get("self_leaf") or r.get("pdb_spelling") or ""
res = []
for t in [x.strip().lower() for x in open(tl).read().split() if x.strip()]:
    r = rec[t]; names = r["names"] if isinstance(r["names"], list) else eval(r["names"])
    sp = r["spellings"]; selfs = r["self_leaf"]
    def binders(s):
        m = re.search(re.escape(s) + r" \(([^)]*)\)", sp); got = [b for b in (m.group(1).split(",") if m else []) if re.fullmatch(r"[0-9a-f]{8}", b)]
        return got + [w for w in TAB.get((s, t), []) if w not in got]      # the spellings column can be truncated: the table's witnesses too
    P = [s for s in names if s in pdbs or os.environ.get("FOLD_ALLNAMES") == "1"]   # FOLD_ALLNAMES=1: STL spellings no PDB set holds (NF501 SURFACED_KINDS)
    if t not in cat or not selfs:
        res.append((t, "-", "-", "NO_SELF_OR_ORACLE", "", "")); continue
    oa = build(t, "A"); ga = grade(oa, selfs, t) if oa else dict(v="BUILD_FAIL")
    for s in P:
        if s == selfs: continue
        gb, via = dict(v="NO_DEFINER"), "-"
        for bnd in binders(s):
            if bnd not in cat or bnd == t: continue
            ob = build(bnd, "B")
            if not ob: continue
            g = grade(ob, s, t)
            if g["v"] != "NOT_DEFINED": gb, via = g, bnd; break
        verdict = "RESEARCH"
        why = f"A {ga['v']} B {gb['v']}"
        if ga["v"] == "EQ" and gb["v"] == "EQ":
            ra = [(o, k, tg) for o, k, tg, _ in ga["rel"]]; rb_ = [(o, k, tg) for o, k, tg, _ in gb["rel"]]
            if ra != rb_: why += "; relocation targets differ"
            else:
                bad = []
                for (o, k, tg, sa), (_, _, _, sb) in zip(ga["rel"], gb["rel"]):
                    if sb == sa or sb == self_of(tg) or sb == rec.get(tg, {}).get("pdb_spelling") or sb in folds.get(tg, ()): continue
                    bad.append(f"+{o:x} {sb} -> {tg} (self {self_of(tg)[:50] or '-'})")
                if bad: verdict = "EQUAL_BUT_CALLEE"; why += "; B binds " + "; ".join(bad[:3])
                else: verdict = "FOLD"; why += f"; same masked sha1 {ga['sha']} / {gb['sha']}, {len(ra)} relocations same targets"
        res.append((t, selfs, s, verdict, via, why))
        print(t, verdict, via, why[:200], flush=True)
open(OUT / "FOLD.tsv", "w").write("address\tkept(self)\tfolded\tverdict\tbody_B_object\tdetail\n" + "".join("\t".join(x) + "\n" for x in res))
print("FOLD_DONE", flush=True)
