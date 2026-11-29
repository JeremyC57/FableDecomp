#!/usr/bin/env python3
"""census500.py <b> compile|analyze: the compiled census of a vtunit batch (no locks: census compiles take none, coordinator 2026-11-28).
compile (background): every landed row whose text names a unit class X as a whole word (the unit rows left out; their HEAD / NEW objects
  come from vtunit500 grade), plus every includer of a unit owner, compiled by vland --recheck-landed with its catalog flags from the
  sandbox root (work/vt_<b>/root: the repo with the NEW owners), objects kept in work/vt_<b>/census/wd; a per-object symbol digest is
  cached in work/symcache500/<sha1(Source, flags, text)>.json (the same object is never compiled twice).
analyze: per class X
  (1) the set of TUs whose object DEFINES ??_7X@@6B@, HEAD v NEW, an Option S thin object counted as its owner's TU; planted control:
      the same with the thin object counted as a TU of its own (must differ = the check sees an extra definer);
  (2) the old spellings (?ScalarDeletingDestructor@X@@QAEPAXI@Z, ?Dtor@X@@QAEXXZ, the HEAD ddtor's own Leaf) referenced or defined by any
      census object or NEW unit object: NONE required; planted control: the HEAD ddtor object must show its own old spelling;
  (3) every other object's ??_GX@@UAEPAXI@Z COMDAT: bytes and relocation symbols v the NEW owner's copy (EQ / NEQ, which ??1 it calls);
  (4) new-name census: any object DEFINING ??_GX outside a COMDAT (a strong copy) or any source spelling `X::~X()` with a body other than
      the class's own destructor row.
Writes batches/<b>/evidence/census500.txt and census500.tsv."""
import os, re, sys, json, hashlib, subprocess, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
S = os.environ["S"]; R = "/home/user/FableDecomp"; W = str(nf.A)
LT = f"{R}/tools/decomp_pipeline/linux_lane/lane_tools"; CLEAN = f"{LT}/naming_batch/clean.py"
b, ph = sys.argv[1], sys.argv[2]; B = f"{W}/batches/{b}"; V = f"{W}/work/vt_{b}"; C = f"{V}/census"; CACHE = f"{W}/work/symcache500"
os.makedirs(C, exist_ok=True); os.makedirs(CACHE, exist_ok=True)
sys.path.insert(0, f"{R}/tools/decomp_pipeline")
def catalog():
    ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower().replace("0x", "")
        if a and kv.get("Source"): ent[a] = kv
    return ent
ent = catalog(); prep = json.load(open(f"{V}/prep.json")); ok = prep["ok"]
unit = {x for X, own, g, dt, n in ok for x in (own, g)}
classes = {X: (own, g, dt) for X, own, g, dt, n in ok}
def text(a, root=R):
    try: return open(f"{root}/rebuild/src/compiled/{ent[a]['Source']}", encoding="utf-8", errors="replace").read()
    except OSError: return None
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"\.\./src/compiled/([^"]+)"', re.M)
def ckey(a, t): return hashlib.sha1((ent[a]["Source"] + "\0" + (ent[a].get("CompilerFlags") or "") + "\0" + t).encode("utf-8", "replace")).hexdigest()
def digest(path):
    secs, sl = nf.coff(path); d = {"def": [], "und": [], "comdat": {}}
    for i, n, v, sec, typ, scl in sl:
        if scl in (2, 105):
            (d["def"] if sec > 0 else d["und"]).append(n)
            if sec > 0 and n.startswith("??_G"):
                s = secs[sec - 1]
                d["comdat"][n] = dict(sha=hashlib.sha1(s["data"]).hexdigest(), rel=sorted(set(x[1] for x in s["rel"])), comdat=bool(s["ch"] & 0x1000))
        if scl == 105: d.setdefault("weak", []).append(n)
    return d
cands = {}
for a in ent:
    if a in unit: continue
    t = text(a)
    if t is None: continue
    hits = [X for X in classes if re.search(r"\b" + X + r"\b", t)]
    inc = INC.findall(re.sub(r"//[^\n]*", "", t))
    if hits or any(ent[o]["Source"] in inc for X, (o, g, dt) in classes.items()): cands[a] = (t, hits)
if ph == "compile":
    todo = [a for a, (t, h) in cands.items() if not os.path.exists(f"{CACHE}/{ckey(a, text(a, V + '/root'))}.json")]
    print("candidates", len(cands), "to compile", len(todo), flush=True)
    if todo:
        rs = [dict(address=a, module=ent[a].get("Module", ""), name=a, source_cpp=text(a, V + "/root"), test_cpp="", leaf=nf.leaf_of(text(a), a) if False else (re.search(r"^//\s*Leaf:\s*(\S+)", text(a), re.M) or [None, ""])[1] if re.search(r"^//\s*Leaf:\s*(\S+)", text(a), re.M) else "",
                   pass_pattern=ent[a].get("PassPattern", f"{a}_TEST PASS"), **({"flags": [f for f in ent[a].get("CompilerFlags", "").split() if f not in ("/O2", "/Oy", "/W3")]} if ent[a].get("CompilerFlags") else {})) for a in todo]
        json.dump({"result": {"authored": rs}}, open(f"{C}/payload.json", "w"))
        cat = {}
        for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8", errors="replace"):
            k = l.split("\t", 1)[0].lower()
            if k in set(todo): cat[k] = "\t".join(l.rstrip("\n").split("\t")[:4])
        open(f"{C}/oracle.tsv", "w").write("address\tname\tlength\tbytes\n" + "".join(cat[a] + "\n" for a in todo if a in cat))
        if os.path.exists(f"{C}/wd"): subprocess.run(["python3", CLEAN, W, f"{C}/wd"], capture_output=True)
        with open(f"{C}/vland.log", "w") as lf:
            subprocess.run(["timeout", "900", "python3", "-u", f"{LT}/vland.py", f"{C}/payload.json", f"{C}/oracle.tsv", "--recheck-landed"],
                           cwd=f"{V}/root", stdout=lf, stderr=subprocess.STDOUT, env=dict(os.environ, FABLE_ROOT=f"{V}/root", LANDVERIFY_WORK=f"{C}/wd"))
        for a in todo:
            p = f"{C}/wd/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
            if os.path.exists(p): json.dump(digest(p), open(f"{CACHE}/{ckey(a, text(a, V + '/root'))}.json", "w"))
    open(f"{C}/compile.done", "w").write("done\n")
elif ph == "analyze":
    def unitobj(k, a): return f"{V}/{k}/wd/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
    D = {}
    miss = []
    for a in cands:
        f = f"{CACHE}/{ckey(a, text(a, V + '/root'))}.json"
        if os.path.exists(f): D[a] = json.load(open(f))
        else: miss.append(a)
    out, tsvl = [], ["class\tcheck\tverdict\tdetail"]
    out.append(f"census objects: {len(D)} of {len(cands)} candidates compiled; not compiled: {','.join(miss) or 'none'}")
    for X, (own, g, dt) in classes.items():
        hd = {a: digest(unitobj("ph", a)) for a in (own, g) if os.path.exists(unitobj("ph", a))}
        nw = {own: digest(unitobj("pn", own))} if os.path.exists(unitobj("pn", own)) else {}
        th = digest(unitobj("ps", g)) if os.path.exists(unitobj("ps", g)) else None
        v7 = f"??_7{X}@@6B@"
        others = {a for a, d in D.items() if v7 in d["def"]}
        H = others | {a for a, d in hd.items() if v7 in d["def"]}
        N = others | {a for a, d in nw.items() if v7 in d["def"]} | ({own} if th and v7 in th["def"] else set())   # thin object = owner TU
        Nc = N | ({g} if th and v7 in th["def"] else set())                                                        # control: thin = own TU
        r1 = "PASS" if H == N and (len(hd) == 2 and nw and th) and not miss else "FAIL"
        c1 = "FLAGS" if Nc != H else "SILENT"
        tsvl.append(f"{X}\tvftable_definers\t{r1}\tHEAD {sorted(H)} NEW {sorted(N)}; planted control (thin object as its own TU) {c1}")
        out.append(f"## {X}: ??_7 definers HEAD {sorted(H)} NEW {sorted(N)} -> {r1}; control {c1}")
        olds = {f"?ScalarDeletingDestructor@{X}@@QAEPAXI@Z", f"?Dtor@{X}@@QAEXXZ"}
        gl = re.search(r"^//\s*Leaf:\s*(\S+)", text(g), re.M)
        if gl: olds.add(gl.group(1))
        refs = sorted({(a, s) for a, d in D.items() for s in olds if s in d["def"] or s in d["und"]})
        nrefs = sorted({(k, s) for k, d in list(nw.items()) + [("thin", th or {"def": [], "und": []})] for s in olds if s in d["def"] or s in d["und"]})
        ctl = sorted(s for s in olds if g in hd and (s in hd[g]["def"] or s in hd[g]["und"]))
        r2 = "PASS" if not refs and not nrefs and ctl else "FAIL"
        tsvl.append(f"{X}\told_spellings\t{r2}\tcensus refs {refs or 'NONE'}; NEW unit objects {nrefs or 'NONE'}; planted control (HEAD ddtor object) sees {ctl}")
        out.append(f"   old spellings {sorted(olds)}: census refs {refs or 'NONE'}; NEW unit {nrefs or 'NONE'}; control {ctl} -> {r2}")
        gs = f"??_G{X}@@UAEPAXI@Z"; ref = (nw.get(own) or {}).get("comdat", {}).get(gs)
        cp = []
        for a, d in sorted(D.items()):
            c = d["comdat"].get(gs)
            if c: cp.append((a, "EQ" if ref and c["sha"] == ref["sha"] and c["rel"] == ref["rel"] else ("BYTES_EQ_RELOC_DIFF" if ref and c["sha"] == ref["sha"] else "NEQ"), [x for x in c["rel"] if x.startswith("??1")], c["comdat"]))
        strong = [x for x in cp if not x[3]]
        # the set of TUs defining ??_GX, HEAD v NEW (the thin object = its owner's TU): the unit must add no definer
        gH = {a for a, d in D.items() if gs in d["def"]} | {a for a, d in hd.items() if gs in d["def"]}
        gN = {a for a, d in D.items() if gs in d["def"]} | {a for a, d in nw.items() if gs in d["def"]}
        neq = [x for x in cp if x[1] == "NEQ"]
        # verdicts (advisor 2026-11-29; no exemption without a ruling):
        #   PASS     every other copy is byte- and relocation-equal to the NEW owner's;
        #   R500-1   the only NEQ copies are in X's own destructor row and are measured as ~X inlined there: that object DEFINES ??1X and
        #            the copy's relocation symbols are a subset of the ??1X section's plus ??3@YAXPAX@Z (pre-existing at HEAD, the unit does
        #            not change them): rests on ruling R500-1;
        #   R500-2   a byte-equal copy whose relocation names another destructor (another constructor's model without the declaration):
        #            rests on ruling R500-2;
        #   FAIL     any other NEQ copy (R491-6: a different function) or a strong copy.
        def inlined(a):
            p = f"{C}/wd/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
            if not os.path.exists(p): return False
            secs, sl = nf.coff(p); ds = f"??1{X}@@UAE@XZ"
            dsec = [secs[s_ - 1] for i, nm, v, s_, typ, scl in sl if nm == ds and scl == 2 and s_ > 0]
            gsec = [secs[s_ - 1] for i, nm, v, s_, typ, scl in sl if nm == gs and scl == 2 and s_ > 0]
            if not dsec or not gsec: return False
            return {x[1] for x in gsec[0]["rel"]} <= {x[1] for x in dsec[0]["rel"]} | {"??3@YAXPAX@Z"}
        neq = [x for x in cp if x[1] == "NEQ"]; rdiff = [x for x in cp if x[1] == "BYTES_EQ_RELOC_DIFF"]
        inl = {x[0]: inlined(x[0]) for x in neq}
        if strong or gH != gN or any(not (x[0] == dt and inl[x[0]]) for x in neq): r3 = "FAIL"
        elif neq: r3 = "R500-1" + ("+R500-2" if rdiff else "")
        elif rdiff: r3 = "R500-2"
        else: r3 = "PASS"
        if miss: r3 = "FAIL"
        out.append(f"   ??_G definer TUs HEAD {sorted(gH)} NEW {sorted(gN)} (unchanged: {gH == gN}); NEQ copies {[(x[0], 'own destructor row' if x[0] == dt else 'other row', 'inlined ~X measured' if inl[x[0]] else 'NOT the inlined ~X') for x in neq]}; reloc-diff copies {[x[0] for x in rdiff]}")
        tsvl.append(f"{X}\tggcopies\t{r3}\tNEW owner ??_G calls {[x for x in (ref or {}).get('rel', []) if x.startswith('??1')]}; other copies {cp or 'none'}")
        out.append(f"   ??_G copies: NEW owner calls {[x for x in (ref or {}).get('rel', []) if x.startswith('??1')]}; others {cp or 'none'} -> {r3}")
        def outofline(t):   # an out-of-line `X::~X() {` that is not `inline` (an inline one is a pick-any COMDAT copy)
            return [m for m in re.finditer(r"^([^\n]*?)\b" + X + r"\s*::\s*~\s*" + X + r"\s*\([^)]*\)\s*(?:const\s*)?\{", re.sub(r"//[^\n]*", "", t), re.M) if "inline" not in m.group(1)]
        bodies = [a for a, (t, h) in cands.items() if outofline(t) and a != dt]
        inl = [a for a, (t, h) in cands.items() if re.search(r"\binline\s+" + X + r"\s*::\s*~\s*" + X + r"\s*\(", t)]
        sdef = sorted(a for a, d in D.items() if f"??1{X}@@UAE@XZ" in d["def"] and a != dt)
        r4 = "PASS" if not bodies and not strong else "FAIL"
        out.append(f"   pre-existing inline ~{X} copies (pick-any, unchanged by the unit): {inl or 'none'}; objects defining ??1{X} besides its row: {sdef or 'none'}")
        tsvl.append(f"{X}\tnewname\t{r4}\tother ~{X} bodies {bodies or 'none'}; strong ??_G copies {[x[0] for x in strong] or 'none'}")
        out.append(f"   new name: other ~{X} bodies {bodies or 'none'}; strong ??_G {[x[0] for x in strong] or 'none'} -> {r4}")
    open(f"{B}/evidence/census500.txt", "w").write("\n".join(out) + "\n"); open(f"{B}/evidence/census500.tsv", "w").write("\n".join(tsvl) + "\n")
    print("\n".join(out))
