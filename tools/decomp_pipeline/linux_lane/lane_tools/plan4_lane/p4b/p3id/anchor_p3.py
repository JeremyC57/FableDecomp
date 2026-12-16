#!/usr/bin/env python3
"""anchor502.py <rec.json> <pairs.tsv> <out dir> [--plant addr]: the initializer anchor (R498-2 / R501, the R497-1 method on `_$E` rows).

The PDB sets name each dynamic initializer / atexit destructor as a proc (`dynamic initializer for 'X'`, `dynamic atexit destructor for
'X'`) inside its object. Retail keeps them in two runs (initializers 0x01219E90.., atexit thunks 0x012288B0..), each in object (link)
order; Ego_r (release) keeps the same two runs in its own object order. So:
  1. Ego_r: the procs of each kind sorted by va (object, X, size, file-static = `anonymous namespace'::` or a C-named datum).
  2. Retail: every catalog row of each run (address, size), keyed by the datum it binds when known: reloc_bindings.tsv data lines
     witnessed by the row, datum_witnesses.tsv, and the compiled relocations of the open rows (NF501's PAIRS_e253.tsv, reloc_identity).
     A key is the datum's source name (`?GGame@@3..` -> GGame, `?PClass@CUserProfileManager@@2..` -> CUserProfileManager::PClass,
     `_WATER_MESH_VERT_SPAN_COSINE` -> WATER_MESH_VERT_SPAN_COSINE).
  3. Global alignment (DP) of the retail run against the Ego_r run: a key match scores, a key mismatch is forbidden, a pair outside the
     0.67x-1.5x size band scores below a gap; Ego_r-only objects (the editor's) are cheap gaps.
  4. A retail row is ANCHORED by Ego_r when it sits in a gap-free aligned run between two key-matched rows (every pair in the run in
     the size band): object, size and order agree (R497-1).
  5. FableWin (debug, its initializers inside each object): the same object basename holds a proc of that kind for the same X, at the
     same ordinal among that object's procs of that kind for X. Both = ANCHORED in both sets.
Output: <out>/ANCHORS.tsv (target, kind, egor_object, egor_proc, X, fablewin_object, verdict, key, basis). --plant <addr>: the control
moves that row's Ego_r object to its neighbour's (a wrong object) in the written file, marked `planted`.
Reads only; no compile."""
import sys, os, re, json, csv, collections
R = "/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_p4b3"
rec = json.load(open(sys.argv[1])); pairs_f = sys.argv[2]; out = sys.argv[3]; os.makedirs(out, exist_ok=True)
PLANT = sys.argv[sys.argv.index("--plant") + 1].lower() if "--plant" in sys.argv else ""
RUNS = {"I": (0x01219E90, 0x012288AF), "D": (0x012288B0, 0x0122AFFF)}

def procs(fn):
    o = []
    for l in open(f"{R}/ghidra_out/{fn}", encoding="utf-8", errors="replace"):
        if l.startswith("#"): continue
        f = l.rstrip("\n").split("\t")
        if len(f) < 6: continue
        m = re.search(r"`dynamic (initializer|atexit destructor) for '(.*)''$", f[5])
        if not m: continue
        pre = f[5][:m.start()]
        if pre and not pre.startswith("`anonymous namespace'::"): continue      # function-local statics: not a `_$E` row
        o.append(dict(obj=f[0], base=re.split(r"[\\/]", f[0])[-1].lower(), idx=int(f[1]), va=int(f[2], 16), size=int(f[3]) if f[3].isdigit() else 0,
                      kind="I" if m.group(1) == "initializer" else "D", X=m.group(2), anon=bool(pre)))
    return o
EG, FW = procs("egor_obj_functions.tsv"), procs("fablewin_obj_functions.tsv")
fw_by = collections.defaultdict(list)
for p in sorted(FW, key=lambda p: (p["base"], p["idx"])): fw_by[(p["base"], p["kind"], p["X"])].append(p)

def key_of(sym):
    if re.match(r"^_[A-Za-z]\w*$", sym) and not sym.startswith("_$"): return sym[1:]
    m = re.match(r"^\?([^@?]+)@((?:[^@]+@)*)@[0-4]", sym)
    if not m: return ""
    scopes = [s for s in m.group(2).split("@") if s and not s.startswith("?A0x")]
    return "::".join(list(reversed(scopes)) + [m.group(1)])
cand = [l.split("\t") for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8").read().splitlines()[1:] if l.strip()]
size = {f[0].lower().zfill(8): int(f[2]) for f in cand if len(f) > 2 and f[2].isdigit()}
keys = collections.defaultdict(set); ksrc = collections.defaultdict(set)
for l in open(f"{R}/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
    f = l.split("\t")
    if len(f) > 2 and f[1].lower() not in size and key_of(f[0]): keys[f[2]].add(key_of(f[0])); ksrc[f[2]].add("table")
for r in csv.DictReader(open(f"{R}/rebuild/oracles/datum_witnesses.tsv"), delimiter="\t"):
    keys[r["row"]].add(key_of(r["symbol"])); ksrc[r["row"]].add("sidecar")
for r in csv.DictReader(open(pairs_f), delimiter="\t"):
    if r.get("sym_kind") in ("data", "c") and r["target"] not in size and key_of(r["symbol"]): keys[r["witness"]].add(key_of(r["symbol"])); ksrc[r["witness"]].add("compiled")

# a key the Ego_r sets never name (a stand-in datum spelling, an input the initializer only reads) carries no order information
EGX = {p["X"] for p in EG}
EXCL = set(open(os.environ["EXCL"]).read().split()) if os.environ.get("EXCL") else set()
for _a in EXCL: keys.pop(_a, None)
for _a in list(keys): keys[_a] = {k for k in keys[_a] if k in EGX}
def align(rt, eg):
    """DP over retail rows rt (addr) and Ego_r procs eg; returns {retail index: ego index}"""
    n, m = len(rt), len(eg); G_E, G_R = -0.2, -3.0; NEG = -1e9
    def sc(i, j):
        k = keys.get(rt[i], set()); x = eg[j]["X"]
        if k: return 10.0 if x in k else NEG
        rs, es = size.get(rt[i], 0), eg[j]["size"]
        return 1.0 if rs and es and 0.67 <= rs / es <= 1.5 else -0.5
    S = [[0.0] * (m + 1) for _ in range(n + 1)]; B = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1): S[i][0] = S[i - 1][0] + G_R; B[i][0] = 1
    for j in range(1, m + 1): S[0][j] = S[0][j - 1] + G_E; B[0][j] = 2
    for i in range(1, n + 1):
        Si, Sp = S[i], S[i - 1]
        for j in range(1, m + 1):
            d = Sp[j - 1] + sc(i - 1, j - 1); u = Sp[j] + G_R; l_ = Si[j - 1] + G_E
            if d >= u and d >= l_: Si[j], B[i][j] = d, 0
            elif u >= l_: Si[j], B[i][j] = u, 1
            else: Si[j], B[i][j] = l_, 2
    i, j, mp = n, m, {}
    while i > 0 and j > 0:
        if B[i][j] == 0: mp[i - 1] = j - 1; i, j = i - 1, j - 1
        elif B[i][j] == 1: i -= 1
        else: j -= 1
    return mp

rows_out = []; stat = collections.Counter()
for kind, (lo, hi) in RUNS.items():
    rt = sorted(a for a in size if lo <= int(a, 16) <= hi)
    eg = sorted((p for p in EG if p["kind"] == kind), key=lambda p: p["va"])
    mp = align(rt, eg)
    km = [i for i in sorted(mp) if keys.get(rt[i]) and eg[mp[i]]["X"] in keys[rt[i]]]
    for i in range(len(rt)):
        a = rt[i]; j = mp.get(i)
        if j is None: rows_out.append((a, kind, "-", "-", "-", "-", "UNALIGNED", ",".join(sorted(keys.get(a, ()))), "")); continue
        p = eg[j]; key = ",".join(sorted(keys.get(a, ())))
        left = [k for k in km if k < i]; right = [k for k in km if k > i]
        basis = ""
        if i in km: verdict = "KEY_MATCH"
        elif not left or not right: verdict = "NO_BRACKET"
        else:
            L_, R_ = left[-1], right[0]
            run = range(L_, R_ + 1)
            gapfree = all(k in mp for k in run) and all(mp[k + 1] == mp[k] + 1 for k in range(L_, R_))
            band = gapfree and all(size.get(rt[k], 0) and eg[mp[k]]["size"] and 0.67 <= size[rt[k]] / eg[mp[k]]["size"] <= 1.5 for k in run)
            verdict = "ANCHORED_EGOR" if gapfree and band else ("GAP_IN_RUN" if not gapfree else "SIZE_BAND")
            basis = f"{rt[L_]}..{rt[R_]}"
        obj = p["obj"]
        if PLANT and a == PLANT:
            nb = eg[j + 1] if j + 1 < len(eg) and eg[j + 1]["obj"] != p["obj"] else eg[j - 1]
            obj = nb["obj"]; verdict = "PLANTED_" + verdict
        base = re.split(r"[\\/]", obj)[-1].lower()
        ordinal = sum(1 for q in eg[:j] if q["obj"] == p["obj"] and q["X"] == p["X"])
        fw = fw_by.get((base, kind, p["X"]), [])
        fwo = fw[ordinal]["obj"] if ordinal < len(fw) else "-"
        if verdict in ("KEY_MATCH", "ANCHORED_EGOR") and fwo != "-": verdict += "+FABLEWIN"
        rows_out.append((a, kind, obj, f"dynamic {'initializer' if kind == 'I' else 'atexit destructor'} for '{p['X']}'", p["X"], fwo, verdict, key, basis))
        stat[(kind, verdict)] += 1
with open(f"{out}/ANCHORS.tsv", "w") as o:
    o.write("target\tkind\tegor_object\tegor_proc\tX\tfablewin_object\tverdict\tkey\tbasis\n" + "".join("\t".join(r) + "\n" for r in rows_out))
print(dict(stat))
# --- final verdict (NF502): ANCHORED = key match or Ego_r bracket, FableWin present, and the name pins the place: X unique in the
# Ego_r run of its kind, or both aligned neighbours are key matches (a gap-free bracket of 1)
uniq = collections.Counter((p["kind"], p["X"]) for p in EG)
order = {k: sorted((r for r in rows_out if r[1] == k and r[2] != "-"), key=lambda r: int(r[0], 16)) for k in RUNS}
fin = []
for k, rs in order.items():
    for n, r in enumerate(rs):
        v = r[6]
        ok = v.endswith("+FABLEWIN") and not v.startswith("PLANTED")
        if ok and v.startswith("KEY_MATCH") and uniq[(k, r[4])] != 1:
            nb = [rs[n - 1] if n else None, rs[n + 1] if n + 1 < len(rs) else None]
            ok = all(x is not None and x[6].startswith("KEY_MATCH") for x in nb)
        fin.append(r + ("ANCHORED" if ok else ("PLANTED" if v.startswith("PLANTED") else "OPEN"),))
with open(f"{out}/ANCHORS.tsv", "w") as o:
    o.write("target\tkind\tegor_object\tegor_proc\tX\tfablewin_object\tverdict\tkey\tbasis\tfinal\n" + "".join("\t".join(r) + "\n" for r in fin))
print("final", dict(collections.Counter((r[1], r[-1]) for r in fin)))
