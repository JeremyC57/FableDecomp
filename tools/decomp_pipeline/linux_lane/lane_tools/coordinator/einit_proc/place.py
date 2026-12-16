#!/usr/bin/env python3
"""place.py WT POOL OUT: pool (3) identity table, no build (anchor502 method, object-local walk). P4B_TOOLS_PROC: agent B's PLAN4
round-3 p3_identity.py, unchanged except this docstring; lines.py drives it (WITHHOLD=1, EXTRA_ANCH passes, DPANCH=dp_anchors.tsv).
POOL = p3_pool.tsv (the 197 pool (3) rows of the EP0 / round-2 screen, class P3_*); dp_anchors.tsv = anchor502's DP over the
initializer run with every pool (3) key removed (round 3, out_excl/ANCHORS.tsv).

For each P3 row of REPOOL (thunk, initializer, datum), place the retail initializer on an Ego_r `dynamic initializer for 'X'` proc by
order and size, independently of the datum's current spelling:
  anchors  = retail initializer-run rows (not P3) whose table / witness datum key names exactly one Ego_r initializer proc;
  walk     = from the nearest anchor on each side, step one retail row = one Ego_r proc, every pair inside the 0.67x-1.5x size band
             (at most 16 steps); LEFT / RIGHT / BOTH (both walks land on the same proc) / CONFLICT;
  FableWin = the same object basename holds `dynamic initializer for 'X'` at the same ordinal among that object's procs for X;
  thunk    = the Ego_r object also holds `dynamic atexit destructor for 'X'` (the row's `_$E2`), and so does FableWin's object.
Then the datum spelling: every PDB name-set data symbol whose source name is X (?A0x hash ignored), against the current spelling.
"""
import sys, os, re, csv, collections
W, REPOOL, OUT = sys.argv[1:4]
RUN = (0x01219E90, 0x012288AF)
G = lambda f: os.path.join(W, f)

def procs(fn):
    o = []
    for l in open(G("ghidra_out/" + fn), encoding="utf-8", errors="replace"):
        if l.startswith("#"): continue
        f = l.rstrip("\n").split("\t")
        if len(f) < 6: continue
        m = re.search(r"`dynamic (initializer|atexit destructor) for '(.*)''$", f[5])
        if not m: continue
        pre = f[5][:m.start()]
        o.append(dict(obj=f[0], base=re.split(r"[\\/]", f[0])[-1].lower(), idx=int(f[1]), va=int(f[2], 16),
                      size=int(f[3]) if f[3].isdigit() else 0, kind="I" if m.group(1) == "initializer" else "D", X=m.group(2), pre=pre))
    return o
EGall, FWall = procs("egor_obj_functions.tsv"), procs("fablewin_obj_functions.tsv")
ns_ok = lambda p: (not p["pre"]) or p["pre"].startswith("`anonymous namespace'::") or re.match(r"^[A-Za-z_]\w*(::[A-Za-z_]\w*)*::$", p["pre"])
EG = sorted((p for p in EGall if p["kind"] == "I" and ns_ok(p)), key=lambda p: p["va"])
fwI = collections.defaultdict(list); fwD = collections.defaultdict(set); egD = collections.defaultdict(set)
for p in sorted(FWall, key=lambda p: (p["base"], p["idx"])):
    if p["kind"] == "I": fwI[(p["base"], p["pre"] + p["X"])].append(p)
    else: fwD[p["base"]].add(p["pre"] + p["X"])
for p in EGall:
    if p["kind"] == "D": egD[p["obj"]].add(p["pre"] + p["X"])
full = lambda p: (p["pre"] + p["X"]).replace("`anonymous namespace'::", "")

def key_of(sym):
    if re.match(r"^_[A-Za-z]\w*$", sym) and not sym.startswith("_$"): return sym[1:]
    m = re.match(r"^\?([^@?]+)@((?:[^@]+@)*)@[0-4]", sym)
    if not m: return ""
    scopes = [s for s in m.group(2).split("@") if s and not s.startswith("?A0x")]
    return "::".join(list(reversed(scopes)) + [m.group(1)])

cand = [l.split("\t") for l in open(G("rebuild/oracles/auto-re-candidates.tsv"), encoding="utf-8").read().splitlines()[1:] if l.strip()]
size = {f[0].lower().zfill(8): int(f[2]) for f in cand if len(f) > 2 and f[2].isdigit()}
rp = [r for r in csv.DictReader(open(REPOOL), delimiter="\t") if r["class"].startswith("P3")]
P3I = {r["init"] for r in rp}; P3T = {r["thunk"] for r in rp}
keys = collections.defaultdict(set)
for l in open(G("rebuild/oracles/reloc_bindings.tsv"), encoding="utf-8", errors="replace").read().splitlines()[1:]:
    f = l.split("\t")
    if len(f) > 2 and f[1].lower() not in size and key_of(f[0]): keys[f[2]].add(key_of(f[0]))
for r in csv.DictReader(open(G("rebuild/oracles/datum_witnesses.tsv")), delimiter="\t"):
    keys[r["row"]].add(key_of(r["symbol"]))
EGX = collections.Counter(full(p) for p in EG)
egpos = collections.defaultdict(list)
for j, p in enumerate(EG): egpos[full(p)].append(j)
rt = sorted(a for a in size if RUN[0] <= int(a, 16) <= RUN[1])
anch = {}
_extra = {}
if os.environ.get("EXTRA_ANCH"):
    for _l in open(os.environ["EXTRA_ANCH"]):
        _a, _o, _x = _l.rstrip("\n").split("\t"); _extra[_a] = (_o, _x)
for i, a in enumerate(rt):
    if a in _extra:
        _js = [j for j, p in enumerate(EG) if p["obj"] == _extra[a][0] and full(p) == _extra[a][1]]
        if len(_js) == 1: anch[i] = _js[0]; continue
    if a in P3I: continue
    ks = {k for k in keys.get(a, ()) if EGX.get(k) == 1}
    if len(ks) == 1: anch[i] = egpos[ks.pop()][0]
import csv as _csv
_dp = os.environ.get("DPANCH")
if _dp:
    for _r in _csv.DictReader(open(_dp), delimiter="\t"):
        if _r["verdict"].startswith("KEY_MATCH") and _r["target"] in set(rt) and _r["target"] not in P3I:
            _i = rt.index(_r["target"]); _js = [j for j, p in enumerate(EG) if p["obj"] == _r["egor_object"] and full(p) == _r["X"]]
            if len(_js) == 1 and _i not in anch: anch[_i] = _js[0]
band = lambda i, j: size.get(rt[i], 0) and EG[j]["size"] and 0.67 <= size[rt[i]] / EG[j]["size"] <= 1.5

def bracket(i):
    L = [k for k in anch if k < i]; R = [k for k in anch if k > i]
    if not L or not R: return None
    iL, iR = max(L), min(R); return iL, anch[iL], iR, anch[iR]

def walk(i, side):
    al = sorted(k for k in anch if (k < i if side < 0 else k > i))
    if not al: return None, ""
    k = al[-1] if side < 0 else al[0]
    d = i - k
    if abs(d) > 16: return None, f"far{abs(d)}"
    j0 = anch[k]
    for t in range(0, d + 1) if d > 0 else range(0, d - 1, -1):
        jj = j0 + t
        if not (0 <= jj < len(EG)) or not band(k + t, jj): return None, f"band@{rt[k + t]}"
        if t != 0 and (k + t) in anch and anch[k + t] != jj: return None, f"anchor_clash@{rt[k + t]}"
    return j0 + d, rt[k]

pdbsets = collections.defaultdict(set)
for fn, tag in (("egor_pdb_names.tsv", "egor"), ("fablewin_pdb_names.tsv", "fablewin")):
    for l in open(G("ghidra_out/" + fn), encoding="utf-8", errors="replace"):
        f = l.rstrip("\n").split("\t")
        if len(f) > 1 and re.match(r"^\?[^@?]+@(?:[^@]+@)*@[0-4]", f[1]): pdbsets[f[1]].add(tag)
for l in open(G("ghidra_out/egod_carved_names.tsv"), encoding="utf-8", errors="replace"):
    f = l.rstrip("\n").split("\t")
    if len(f) > 2 and f[2] == "1" and re.match(r"^\?[^@?]+@(?:[^@]+@)*@[0-4]", f[0]) and "@std@@" not in f[0] and "@stdext@@" not in f[0]:
        pdbsets[f[0]].add("egod")
bykey = collections.defaultdict(list)
for s, t in pdbsets.items(): bykey[key_of(s)].append((s, ",".join(sorted(t))))
ANON = re.compile(r"\?A0x[0-9a-f]{8}@")
norm = lambda s: ANON.sub("?A0x@", s)
ridx = {a: i for i, a in enumerate(rt)}
ckey = {r["init"]: key_of(r["datum_symbol"]) for r in rp}
os.makedirs(OUT, exist_ok=True)
cols = ["thunk", "init", "datum", "cur_symbol", "cur_class", "cur_key", "walk", "egor_object", "X", "egor_size", "retail_size",
        "fablewin_object", "egor_dtor", "fablewin_dtor", "identity", "basis", "x_vs_cur", "scope", "pdb_datum", "pdb_sets", "outcome", "note"]
out = [cols]; stat = collections.Counter()
for r in rp:
    a = r["init"]; ck = key_of(r["datum_symbol"]); row = dict(thunk=r["thunk"], init=a, datum=r["datum"], cur_symbol=r["datum_symbol"],
                                                              cur_class=r["sym_class"], cur_key=ck, retail_size=str(size.get(a, "")))
    note = []
    if a not in ridx:
        row.update(walk="-", identity="NOT_IN_RUN"); note.append("initializer is not a catalog row of the .CRT$XCU initializer run (function-local static or merged body)")
    else:
        i = ridx[a]
        br_ = bracket(i); j = None; wv = "NONE"; bl = br = ""
        if br_:
            iL, jL, iR, jR = br_; bl, br = rt[iL], rt[iR]
            if jR - jL == iR - iL and all(band(iL + t, jL + t) for t in range(iR - iL + 1)):
                j, wv = jL + (i - iL), "BRACKET"
            else:
                lo_, hi_ = min(jL, jR), max(jL, jR)
                kc = [jj for jj in egpos.get(ck, []) if lo_ < jj < hi_ and band(i, jj)]
                same = [ii for ii in range(iL + 1, iR) if rt[ii] in P3I and ckey.get(rt[ii]) == ck]
                kc_ord = sorted(kc)
                if os.environ.get("WITHHOLD"): wv = f"GAP({jR - jL}v{iR - iL})"
                elif ck and jL > jR: wv = "REVERSED_BRACKET"
                elif ck and len(kc) == 1 and len(same) == 1: j, wv = kc[0], "KEYED_IN_BRACKET"
                elif ck and len(kc) > 1 and len(kc) == len(same) and jL < jR: j, wv = kc_ord[same.index(i)], "KEYED_ORDER_IN_BRACKET"
                elif ck and kc: wv = f"KEYED_AMBIG({len(kc)}v{len(same)})"
                else: wv = f"GAP({jR - jL}v{iR - iL})"
        if j is None:
            for sd in (-1, 1):
                jj, b = walk(i, sd)
                if jj is not None and abs(i - [k for k in anch if (k < i if sd < 0 else k > i)][-1 if sd < 0 else 0]) <= 2:
                    k0 = max(k for k in anch if k < i) if sd < 0 else min(k for k in anch if k > i)
                    if EG[jj]["obj"] == EG[anch[k0]]["obj"] and size.get(a) == EG[jj]["size"]:
                        j, wv = jj, ("NEAR_L" if sd < 0 else "NEAR_R"); break
        row["walk"] = f"{wv}({bl}|{br})"
        if j is None: row["identity"] = "UNPLACED"
        else:
            p = EG[j]; X = full(p)
            ordn = sum(1 for q in EG[:j] if q["obj"] == p["obj"] and full(q) == X)
            fw = fwI.get((p["base"], p["pre"] + p["X"]), [])
            fwo = fw[ordn]["obj"] if ordn < len(fw) else "-"
            ed = "y" if (p["pre"] + p["X"]) in egD[p["obj"]] else "n"
            fd = "y" if fwo != "-" and (p["pre"] + p["X"]) in fwD[p["base"]] else "n"
            row.update(egor_object=p["obj"], X=X, egor_size=str(p["size"]), fablewin_object=fwo, egor_dtor=ed, fablewin_dtor=fd,
                       scope="anonymous" if p["pre"].startswith("`anonymous") else ("namespace:" + p["pre"][:-2] if p["pre"] else ("class_static" if "::" in p["X"] else "global")))
            uniqX = EGX.get(X) == 1 and len([q for q in FWall if q["kind"] == "I" and full(q) == X]) == 1
            basis = "order_only" if wv in ("BRACKET", "NEAR_L", "NEAR_R") else "key_assisted"
            pinned = wv == "BRACKET" or uniqX or wv == "KEYED_ORDER_IN_BRACKET"
            row["basis"] = basis + ("+unique" if uniqX else "")
            row["identity"] = ("PROVEN" if fwo != "-" and pinned else ("PLACED_UNPINNED" if fwo != "-" else "EGOR_ONLY"))
            row["x_vs_cur"] = "same" if X == ck else "differs"
            cands = bykey.get(X, [])
            row["pdb_datum"] = " | ".join(s for s, t in cands); row["pdb_sets"] = " | ".join(t for s, t in cands)
            if row["identity"] != "PROVEN": oc = "open_identity"
            elif not cands: oc = "named_no_pdb_symbol"
            elif any(s == r["datum_symbol"] for s, t in cands): oc = "already_pdb_spelling"
            elif any(norm(s) == norm(r["datum_symbol"]) for s, t in cands): oc = "pdb_symbol_other_anon_hash"
            else: oc = "respell_to_pdb_symbol"
            row["outcome"] = oc
    row["note"] = "; ".join(note)
    stat[(row.get("identity", ""), row.get("basis", "").split("+")[0], row.get("x_vs_cur", ""), row.get("outcome", ""))] += 1
    out.append([row.get(c, "") for c in cols])
with open(os.path.join(OUT, "P3_IDENTITY.tsv"), "w") as f:
    f.write("".join("\t".join(x) + "\n" for x in out))
for k, v in sorted(stat.items(), key=lambda x: -x[1]): print(v, k)
print("anchors", len(anch), "run rows", len(rt), "egor I procs", len(EG))
