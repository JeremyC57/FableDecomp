#!/usr/bin/env python3
"""vtunit500.py: the R499-6 deleting-destructor unit generator (gen499 route `vtunit`). One spec in, one land_scripted run dir out.

A deleting destructor g of class X (RTTI slot, tracker rtti_identified) becomes an Option S THIN member of its retail owner TU (the row
right before it in retail: X's constructor): rows/<g>.cpp = comments + `// Leaf: ??_GX@@UAEPAXI@Z` + `#include "../src/compiled/<owner>"`.
The owner gains a declaration-only `virtual ~X();` when its class model lacks one (so the ??_G COMDAT calls ??1X, not the base's
destructor), and a full `// Leaf:` when its Leaf is a prefix (comment only, GOTCHAS nf424 r2). Nothing else in the owner changes.

usage (agent folder; `export S; source $S/wine/env.sh`):
  python3 tools/vtunit500.py prep <b> <spec.tsv>    spec: class, owner, ddtor (bare lower-case addresses); writes batches/<b>/ and the
                                                    grading payloads + sandbox root work/vt_<b>/ (no compile). Screen verdicts in
                                                    work/vt_<b>/SCREEN.tsv; only READY classes go into the batch.
  nohup python3 tools/vtunit500.py grade <b> &      vland --recheck-landed (timeout 900 each, one at a time): HEAD {owner, ddtor}, NEW
                                                    owner, NEW thin (LANDVERIFY_STRICT_LEAF=1), strict headers HEAD and NEW
  python3 tools/vtunit500.py analyze <b>            symbols, objsec owner HEAD v NEW, thin-object callee check v retail call targets and the
                                                    callee's tracker self, /FORCE links (one object per TU; planted control)
Screen (prep): owner landed + tracker agree_pdb + a full self; g tracker rtti_identified with RTTI ??_G / ??_E of X; retail g calls a
landed address whose tracker self is ??1X@@UAE@XZ (agree_pdb); X has ONE col-0 vftable whose slots are all ... (pilot: 1 slot = g);
the owner text stores X's vptr (a constructor) and its class model has one insertion point for the declaration; no live lock, no T3 line,
no HP5 stay-off row; g's catalog Source is not already a thin row."""
import os, re, sys, csv, json, struct, shutil, subprocess, collections
S = os.environ["S"]; R = "/home/user/FableDecomp"
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); T = W + "/tools"
LT = f"{R}/tools/decomp_pipeline/linux_lane/lane_tools"; CLEAN = f"{LT}/naming_batch/clean.py"
ph, b = sys.argv[1], sys.argv[2]; B = f"{W}/batches/{b}"; V = f"{W}/work/vt_{b}"
STAYOFF = set("009fccf0 009fcd10 00a673e0 00a67420 00a67460 00a674b0 00a67730 00a67770 00a67da0 009f40a0 009f3b00 009f33e0 00a02140 "
              "00a62e40 00a02170 00a028b0 009d52d0 "
              # coordinator note 2026-11-29 (HP5 landing; HP6 takes these): 
              "009f36e0 009d5440 009f2f60 004aaaf0 004aab10 004aab30 004aabb0 004aabd0 004aabf0".split())
def tsv(p): return list(csv.DictReader(open(p), delimiter="\t")) if os.path.exists(p) else []
def catalog():
    ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower().replace("0x", "")
        if a and kv.get("Source"): ent[a] = kv
    return ent
def rd(p): return open(p, encoding="utf-8", errors="replace").read()
def leaf(t):
    m = re.search(r"^//\s*Leaf:\s*(\S+)", t, re.M); return m.group(1) if m else ""
def exe():
    d = open(os.environ["FABLE_EXE"], "rb").read(); pe = struct.unpack_from("<I", d, 0x3c)[0]
    n, so = struct.unpack_from("<H", d, pe + 6)[0], struct.unpack_from("<H", d, pe + 20)[0]; secs = []
    for i in range(n):
        o = pe + 24 + so + 40 * i; vs, va, rs, rp = struct.unpack_from("<IIII", d, o + 8); secs.append((0x400000 + va, max(vs, rs), rp, d))
    def read(a, k):
        for va, vs, rp, dd in secs:
            if va <= a < va + vs: return dd[rp + a - va: rp + a - va + k]
        return b""
    return read
def calls(read, a, n):
    """retail rel32 call / jmp targets inside [a, a+n) (no bytes are written anywhere)"""
    bb = read(a, n); out = []
    for i in range(len(bb) - 4):
        if bb[i] in (0xE8, 0xE9): out.append((i, (a + i + 5 + struct.unpack_from("<i", bb, i + 1)[0]) & 0xffffffff))
    return out
def payload(path, rows):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    json.dump({"result": {"authored": rows}}, open(path, "w"))
    cat = {}
    for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8", errors="replace"):
        a = l.split("\t", 1)[0].lower()
        if a in {r["address"] for r in rows}: cat[a] = "\t".join(l.rstrip("\n").split("\t")[:4])
    open(os.path.join(os.path.dirname(path), "oracle.tsv"), "w").write("address\tname\tlength\tbytes\n" + "".join(cat[r["address"]] + "\n" for r in rows))
def entry(ent, a, src, lf):
    kv = ent[a]; tp = f"{R}/rebuild/tests/{kv['TestSource']}" if kv.get("TestSource") else ""
    d = dict(address=a, module=kv.get("Module", ""), name=a, source_cpp=src, test_cpp=rd(tp) if tp and os.path.exists(tp) else "", leaf=lf,
             pass_pattern=kv.get("PassPattern", f"{a}_TEST PASS"))
    ex = [f for f in kv.get("CompilerFlags", "").split() if f not in ("/O2", "/Oy", "/W3")]
    if ex: d["flags"] = ex
    return d
def sandbox(root, files):
    """root: a FABLE_ROOT whose rebuild/src/compiled holds `files` ({Source: text}) and the repo everywhere else (symlinks)."""
    if os.path.exists(root): subprocess.run(["python3", CLEAN, W, root], capture_output=True)
    os.makedirs(f"{root}/rebuild/src/compiled", exist_ok=True)
    for x in ("docs", "ghidra_out", "refs", "tools"): os.symlink(f"{R}/{x}", f"{root}/{x}")
    for x in os.listdir(f"{R}/rebuild"):     # include is a real dir (its children linked) so `include/../src/compiled` stays in the sandbox
        if x not in ("src", "include"): os.symlink(f"{R}/rebuild/{x}", f"{root}/rebuild/{x}")
    os.makedirs(f"{root}/rebuild/include")
    for x in os.listdir(f"{R}/rebuild/include"): os.symlink(f"{R}/rebuild/include/{x}", f"{root}/rebuild/include/{x}")
    for x in os.listdir(f"{R}/rebuild/src"):
        if x != "compiled": os.symlink(f"{R}/rebuild/src/{x}", f"{root}/rebuild/src/{x}")
    need = collections.defaultdict(set)
    for s in files: need[s.split("/")[0]].add(s.split("/")[1])
    for d1 in os.listdir(f"{R}/rebuild/src/compiled"):
        p1 = f"{R}/rebuild/src/compiled/{d1}"
        if d1 not in need or not os.path.isdir(p1): os.symlink(p1, f"{root}/rebuild/src/compiled/{d1}"); continue
        os.makedirs(f"{root}/rebuild/src/compiled/{d1}")
        for d2 in os.listdir(p1):
            if d2 not in need[d1]: os.symlink(f"{p1}/{d2}", f"{root}/rebuild/src/compiled/{d1}/{d2}"); continue
            os.makedirs(f"{root}/rebuild/src/compiled/{d1}/{d2}")
            for f in os.listdir(f"{p1}/{d2}"):
                if f"{d1}/{d2}/{f}" not in files: os.symlink(f"{p1}/{d2}/{f}", f"{root}/rebuild/src/compiled/{d1}/{d2}/{f}")
    for s, t in files.items(): open(f"{root}/rebuild/src/compiled/{s}", "w", encoding="utf-8").write(t)

if ph == "prep":
    ent = catalog(); rec = json.load(open(os.environ.get("TRK_REC", f"{W}/work/trk_base/rec.json")))
    read = exe()
    vt = collections.defaultdict(list)
    for r in tsv(f"{R}/rebuild/manifest/rtti-vtables-full.tsv"): vt[r["class"]].append(r)
    t3 = open(f"{R}/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv", encoding="utf-8", errors="replace").read().lower()
    cat = {}
    for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8", errors="replace"):
        f = l.split("\t", 3)
        if len(f) > 2: cat[f[0].lower()] = (f[1], f[2])
    os.makedirs(V, exist_ok=True)
    spec = [l.split("\t")[:3] for l in open(sys.argv[3]).read().splitlines() if l.strip() and not l.startswith("#")]
    screen, ok = [], []
    for X, own, g in spec:
        why = []
        def lockd(a):
            p = f"{S}/w22/nflocks/{a}/owner"; return os.path.exists(p) and open(p).read().strip() not in ("released", "NF515")
        for a in (own, g):
            if a not in ent: why.append(f"{a} not landed")
            elif lockd(a): why.append(f"{a} locked by {open(f'{S}/w22/nflocks/{a}/owner').read().strip()}")
            if a in STAYOFF: why.append(f"{a} HP5 stay-off")
            if re.search(r"(0x)?" + a + r"\b", t3): why.append(f"{a} named in T3_PORT_QUEUE")
        ro, rg = rec.get(own, {}), rec.get(g, {})
        if ro.get("status") != "agree_pdb": why.append(f"owner tracker {ro.get('status')}")
        sym = "??_G" + X + "@@UAEPAXI@Z"
        if rg.get("status") != "rtti_identified" or rg.get("rtti", "")[4:] != sym[4:]: why.append(f"ddtor tracker {rg.get('status')} rtti {rg.get('rtti', '')[:60]}")
        rows0 = sorted(vt.get(X, []), key=lambda r: (int(r["col_offset"]), int(r["slot"])))
        tabs = sorted({r["vtable_va"] for r in rows0 if r["col_offset"] == "0"})
        if len(tabs) != 1: why.append(f"{len(tabs)} col-0 vftables")
        slots = [r for r in rows0 if r["col_offset"] == "0"]
        if not any(r["func_va"].lower().replace("0x", "").zfill(8) == g for r in slots): why.append("ddtor not in the vftable")
        if len(slots) != 1: why.append(f"{len(slots)} slots (pilot: 1)")
        if any(r["col_offset"] != "0" for r in rows0): why.append("secondary vftables")
        n = int(cat.get(g, ("", "0"))[1] or 0)
        cs = calls(read, int(g, 16), n)
        dt = "%08x" % cs[0][1] if cs else ""
        rd_ = rec.get(dt, {}); dsym = "??1" + X + "@@UAE@XZ"
        if not dt or rd_.get("status") != "agree_pdb" or rd_.get("self_leaf") != dsym or rd_.get("landed") != "y":
            why.append(f"retail callee {dt} tracker {rd_.get('status')} self {rd_.get('self_leaf', '')[:50]} landed {rd_.get('landed')} (want {dsym})")
        if own in ent and g in ent:
            ot, gt = rd(f"{R}/rebuild/src/compiled/{ent[own]['Source']}"), rd(f"{R}/rebuild/src/compiled/{ent[g]['Source']}")
            if "#include \"../src/compiled/" in re.sub(r"//[^\n]*", "", gt): why.append("ddtor row is already an includer")
            if "#include \"../src/compiled/" in re.sub(r"//[^\n]*", "", ot): why.append("owner includes another row")
            if not ro.get("self_leaf", "").startswith("??0" + X + "@@"): why.append(f"owner self {ro.get('self_leaf', '')[:50]} is not X's constructor")
            if not re.search(r"\bclass\s+" + X + r"\b[^;{]*\{", ot) and not re.search(r"\bstruct\s+" + X + r"\b[^;{]*\{", ot): why.append("owner has no local model of X (header class: a header edit)")
            if not re.search(r"virtual\s+~" + X + r"\s*\(", ot) and len(re.findall(r"^\s*" + X + r"\s*\([^;{)]*\)\s*;", ot, re.M)) != 1: why.append("no single constructor declaration to anchor `virtual ~X();`")
        screen.append((X, own, g, dt, "READY" if not why else "HOLD", "; ".join(why)))
        if not why: ok.append((X, own, g, dt, n))
    open(f"{V}/SCREEN.tsv", "w").write("class\towner\tddtor\tdtor\tverdict\treason\n" + "".join("\t".join(x) + "\n" for x in screen))
    print(collections.Counter(x[4] for x in screen))
    for x in screen:
        if x[4] != "READY": print("  HOLD", x[0], x[5][:200])
    # --- batch dir
    if os.path.exists(B): subprocess.run(["python3", CLEAN, W, B], capture_output=True)
    for d in ("rows", "orig/rows", "orig/tests", "tests", "evidence", "head"): os.makedirs(f"{B}/{d}", exist_ok=True)
    res, units, selfs, rows, cat_ch, heads, newsrc = [], [], [], [], [], [], {}
    PH, PN, PS = [], [], []
    for X, own, g, dt, n in ok:
        so, sg = ent[own]["Source"], ent[g]["Source"]
        ot, gt = rd(f"{R}/rebuild/src/compiled/{so}"), rd(f"{R}/rebuild/src/compiled/{sg}")
        lo = leaf(ot); full = rec[own]["self_leaf"]
        nt = ot
        notes = []
        if lo != full:
            assert full.startswith(lo), (own, lo, full)
            nt = re.sub(r"^(//\s*Leaf:\s*)\S+", lambda m: m.group(1) + full, nt, count=1, flags=re.M); notes.append(f"Leaf completed {lo} -> {full} (comment only)")
        if not re.search(r"virtual\s+~" + X + r"\s*\(", nt):
            m = list(re.finditer(r"^(\s*)" + X + r"\s*\([^;{)]*\)\s*;[^\n]*", nt, re.M))
            nt = nt[:m[0].end()] + f"\n{m[0].group(1)}virtual ~{X}();                // NF500 vtunit (R499-6): declared only; ??1{X}@@UAE@XZ is its own row (0x{dt.upper()})" + nt[m[0].end():]
            notes.append(f"declared `virtual ~{X}();` (its ??_G COMDAT now calls ??1{X}@@UAE@XZ at 0x{dt.upper()}, the class's own destructor row, as retail's body does)")
        # the owner names its Option S member (comment after the Leaf block; s_unit_check reads the thin row's text)
        nt = re.sub(r"^(//\s*Leaf:[^\n]*\n)", lambda m: m.group(1) + f"// Option S owner (NF500 vtunit, R499-6): 0x{g.upper()} {X}::`scalar deleting destructor' (??_G{X}@@UAEPAXI@Z) is the pick-any COMDAT\n//   this TU emits beside the vftable; it is graded as the thin row {sg}.\n", nt, count=1, flags=re.M)
        vtva = [r for r in tsv(f"{R}/rebuild/manifest/rtti-vtables-full.tsv") if r["class"] == X and r["col_offset"] == "0"][0]["vtable_va"]
        pnames = []
        for k, fn in (("Ego_r", "egor_pdb_names.tsv"), ("FableWin", "fablewin_pdb_names.tsv"), ("Ego_d carved", "egod_carved_names.tsv")):
            col = 0 if "carved" in fn else 1
            got = sorted({f[col][:4] for f in (l.rstrip("\n").split("\t") for l in open(f"{R}/ghidra_out/{fn}", encoding="utf-8", errors="replace")) if len(f) > col and f[col] in (f"??_G{X}@@UAEPAXI@Z", f"??_E{X}@@UAEPAXI@Z")})
            pnames.append(f"{k} {'/'.join(got) or 'none'}")
        thin = (f"// {X}::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~{X}, then operator delete\n"
                f"//   when bit 0 of flags is set; returns this\n"
                f"// Leaf: ??_G{X}@@UAEPAXI@Z\n"
                f"// Retail: Fable.exe (TLC, VC7.1) @ 0x{g.upper()}, {n} bytes, thiscall, `ret 4`; vftable 0x{vtva.upper().replace('0X', '')} slot 0 (its only slot).\n"
                f"// Identity (NF500 vtunit, R499-6): retail RTTI .?AV{X}@@ names the vftable (rebuild/manifest/rtti-vtables-full.tsv), the body is\n"
                f"//   the scalar form; PDB name sets: {', '.join(pnames)} (VC7.1 writes the slot as a weak ??_E defaulting to the ??_G body).\n"
                f"//   Was ?ScalarDeletingDestructor@{X}@@QAEPAXI@Z (a hand-written stand-in of the compiler's body).\n"
                f"// TU (Option S, owner 0x{own.upper()}): VC7.1 emits ??_G{X}@@UAEPAXI@Z as a pick-any COMDAT beside the vftable in a TU whose code\n"
                f"//   stores the vptr; retail places this function right after the constructor 0x{own.upper()}, so it is produced by that translation\n"
                f"//   unit, included below with no code of its own. Callee: ~{X} 0x{dt.upper()} (??1{X}@@UAE@XZ), operator delete.\n"
                f"#include \"../src/compiled/{so}\"\n")
        newsrc[so] = nt
        shutil.copy(f"{R}/rebuild/src/compiled/{so}", f"{B}/orig/rows/{own}.cpp"); shutil.copy(f"{R}/rebuild/src/compiled/{sg}", f"{B}/orig/rows/{g}.cpp")
        for a in (own, g):
            tp = ent[a].get("TestSource")
            if tp and os.path.exists(f"{R}/rebuild/tests/{tp}"): shutil.copy(f"{R}/rebuild/tests/{tp}", f"{B}/orig/tests/{a}_test.cpp")
        open(f"{B}/rows/{own}.cpp", "w", encoding="utf-8").write(nt); open(f"{B}/rows/{g}.cpp", "w", encoding="utf-8").write(thin)
        rows += [own, g]
        res.append((own, "ACCEPT", full, full, f"{b}: NF500 vtunit (R499-6) Option S owner of the deleting-destructor unit {own} / {g}: " + "; ".join(notes) + "; the self is unchanged"))
        res.append((g, "ACCEPT", lg := leaf(gt) or f"?ScalarDeletingDestructor@{X}@@QAEPAXI@Z", f"??_G{X}@@UAEPAXI@Z",
                    f"{b}: NF500 vtunit (R499-6) Option S thin member of the owner TU {own}: the compiler's ??_G{X} COMDAT graded at its retail address "
                    f"(was the hand-written stand-in {lg}); callee ~{X} 0x{dt.upper()} agree_pdb"))
        units += [(own, own, "S"), (g, own, "S")]
        selfs += [(own, full, "RELOCATION_MATCH", full), (g, f"??_G{X}@@UAEPAXI@Z", "RELOCATION_MATCH", f"??_G{X}@@UAEPAXI@Z")]
        cn = cat.get(g, ("", ""))[0]
        if "scalar_deleting_destructor" in cn: cat_ch.append((g, cn, cn.replace("`scalar_deleting_destructor'", "`scalar deleting destructor'"), "GOTCHAS nf424: the underscore label trips STANDIN_LEAF on a real ??_G leaf"))
        heads += [entry(ent, own, ot, lo), entry(ent, g, gt, lg)]
        PH += [entry(ent, own, ot, lo), entry(ent, g, gt, lg)]
        PN.append(entry(ent, own, nt, full)); PS.append(entry(ent, g, thin, f"??_G{X}@@UAEPAXI@Z"))
    json.dump({"result": {"authored": heads}}, open(f"{B}/head/payload.json", "w"))
    open(f"{B}/rows.txt", "w").write("".join(a + "\n" for a in rows))
    open(f"{B}/RESULTS.tsv", "w").write("address\tverdict\told\tnew\treason\n" + "".join("\t".join(x) + "\n" for x in res))
    open(f"{B}/UNITS.tsv", "w").write("address\tunit\tkind\n" + "".join("\t".join(x) + "\n" for x in units))
    ss = {l.split("\t")[0]: l.rstrip("\n") for l in open(f"{R}/rebuild/oracles/self_symbols.tsv", encoding="utf-8")}
    open(f"{B}/SELF_SYMBOLS.tsv", "w").write("address\tsymbol\tstatus\tleaf_given\tcurrent_line\n" + "".join("\t".join(x) + "\t" + ss.get(x[0], "(none)").replace("\t", " | ") + "\n" for x in selfs))
    open(f"{B}/TABLE_CHANGES.tsv", "w").write("action\tsymbol\ttarget\twitness\tnote\n")
    open(f"{B}/HAND_TABLE_CHANGES.tsv", "w").write("action\tsymbol\ttarget\twitness\tnote\n")
    open(f"{B}/CATALOG.tsv", "w").write("address\tcatalog_now\tcatalog_new\tnote\n" + "".join("\t".join(x) + "\n" for x in cat_ch))
    open(f"{B}/route.txt", "w").write("NF500 vtunit (R499-6): the deleting destructor graded as an Option S thin member of its retail owner TU (the constructor's); the owner declares `virtual ~X();` (declaration only) where its model lacked it\n")
    # grading payloads + sandbox root (the thin rows' #include must see the NEW owner text)
    payload(f"{V}/ph/payload.json", PH); payload(f"{V}/pn/payload.json", PN); payload(f"{V}/ps/payload.json", PS)
    payload(f"{V}/sh/payload.json", PH); payload(f"{V}/sn/payload.json", PN + PS)
    payload(f"{V}/po/payload.json", PN)     # the owners as land_scripted grades an S row: LANDVERIFY_STRICT_LEAF=1
    sandbox(f"{V}/root", newsrc)
    json.dump({"ok": ok, "newsrc": list(newsrc)}, open(f"{V}/prep.json", "w"))
    print("prep", b, "rows", len(rows), "classes", len(ok))

elif ph == "grade":
    e0 = dict(os.environ, FABLE_ROOT=f"{V}/root")
    for k, extra in (("ph", {}), ("pn", {}), ("ps", {"LANDVERIFY_STRICT_LEAF": "1"}), ("sh", {"LANDVERIFY_STRICT_HEADERS": "1"}),
                     ("sn", {"LANDVERIFY_STRICT_HEADERS": "1"}), ("po", {"LANDVERIFY_STRICT_LEAF": "1"})):
        if os.path.exists(f"{V}/{k}/vland.done"): continue
        wd = f"{V}/{k}/wd"
        if os.path.exists(wd): subprocess.run(["python3", CLEAN, W, wd], capture_output=True)
        with open(f"{V}/{k}/vland.log", "w") as lf:
            subprocess.run(["timeout", "900", "python3", "-u", f"{LT}/vland.py", f"{V}/{k}/payload.json", f"{V}/{k}/oracle.tsv", "--recheck-landed"],
                           cwd=f"{V}/root", stdout=lf, stderr=subprocess.STDOUT, env=dict(e0, LANDVERIFY_WORK=wd, **extra))
        open(f"{V}/{k}/vland.done", "w").write("done\n")
    open(f"{V}/grade.done", "w").write("done\n")

elif ph == "analyze":
    sys.path.insert(0, T); import nf
    sys.path.insert(0, f"{R}/tools/decomp_pipeline")
    prep = json.load(open(f"{V}/prep.json")); rec = json.load(open(os.environ.get("TRK_REC", f"{W}/work/trk_base/rec.json")))
    read = exe(); out, rows = [], ["class\taddress\tgate\tverdict\tdetail"]
    def obj(k, a): return f"{V}/{k}/wd/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
    def grades(k):
        g = {}
        for l in open(f"{V}/{k}/vland.log", errors="replace"):
            m = re.match(r"^([0-9a-f]{8})\s+(\S+)\s+(\S+)\s+(\S+)", l)
            if m and m.group(2) != "WARN": g.setdefault(m.group(1), (m.group(2), m.group(3)))
        return g
    G = {k: (grades(k) if os.path.exists(f"{V}/{k}/vland.log") else {}) for k in ("ph", "pn", "ps", "sh", "sn", "po")}
    ss = {}
    for l in open(f"{R}/rebuild/oracles/self_symbols.tsv", encoding="utf-8"):
        q = l.rstrip("\n").split("\t")
        if len(q) > 1: ss[q[0]] = q[1]
    import verify_and_land as VL
    for X, own, g, dt, n in prep["ok"]:
        def put(a, gate, ok_, det): rows.append(f"{X}\t{a}\t{gate}\t{'PASS' if ok_ else 'FAIL'}\t{det}"); out.append(f"  {a} {gate}: {'PASS' if ok_ else 'FAIL'} {det}")
        out.append(f"## {X} owner {own} ddtor {g} dtor {dt}")
        h, nn = G["ph"].get(own), G["pn"].get(own)
        put(own, "vland", h == nn and nn and nn[0] in ("MATCH", "RELOCATION_MATCH") and nn[1] == "PASS", f"HEAD {h} NEW {nn}")
        po = G["po"].get(own)
        put(own, "vland_strict_leaf", bool(po) and po[0] in ("MATCH", "RELOCATION_MATCH") and po[1] == "PASS", f"NEW owner under LANDVERIFY_STRICT_LEAF=1 (as land_scripted grades an S row): {po}")
        h, nn = G["ph"].get(g), G["ps"].get(g)
        put(g, "vland_strict_leaf", h and nn and h[0] == nn[0] and nn[0] in ("MATCH", "RELOCATION_MATCH") and nn[1] == "PASS", f"HEAD {h} NEW (LANDVERIFY_STRICT_LEAF=1, Leaf ??_G{X}@@UAEPAXI@Z) {nn}")
        for a in (own, g):
            sh_, sn_ = G["sh"].get(a, ("-",))[0], G["sn"].get(a, ("-",))[0]
            put(a, "strict_r449d", not (sh_ != "HEADER_POLICY" and sn_ == "HEADER_POLICY") and sn_ != "-", f"HEAD {sh_} NEW {sn_}" + (" (the thin row's own text has no class body; the owner's local model is read through the include)" if a == g and sh_ != sn_ else ""))
        # owner objsec HEAD v NEW: the owner leaf section equal; the only relocation change inside the ??_G COMDAT (??1Base -> ??1X)
        sh_, slh = nf.coff(obj("ph", own)); sn_, sln = nf.coff(obj("pn", own))
        def bysym(secs, sl):
            m = {}
            for i, nm, v, sec, typ, scl in sl:
                if scl == 2 and sec > 0 and secs[sec - 1]["name"].startswith(".text"): m[nm] = secs[sec - 1]
            return m
        A, Bn = bysym(sh_, slh), bysym(sn_, sln)
        lf = rec[own]["self_leaf"]
        leq = lf in A and lf in Bn and A[lf]["data"] == Bn[lf]["data"] and A[lf]["rel"] == Bn[lf]["rel"]
        diff = sorted(k for k in set(A) | set(Bn) if k not in A or k not in Bn or A[k]["data"] != Bn[k]["data"] or A[k]["rel"] != Bn[k]["rel"])
        gs = f"??_G{X}@@UAEPAXI@Z"
        rch = []
        if gs in A and gs in Bn: rch = [(x, y) for x, y in zip(A[gs]["rel"], Bn[gs]["rel"]) if x != y]
        other_secs = [(s1["name"], s1["data"] == s2["data"], s1["rel"] == s2["rel"]) for s1, s2 in zip(sh_, sn_) if not s1["name"].startswith(".text") and not s1["name"].startswith(".debug")]
        dr = [x for x in other_secs if x[0] == ".drectve"]
        put(own, "objgate_owner", leq and set(diff) <= {gs} and all(x[1] and x[2] for x in other_secs) and len(sh_) == len(sn_),
            f"leaf {lf} section bytes+relocs equal: {leq}; text sections changed: {diff or 'none'}; ??_G reloc changes {[(x[1], y[1]) for x, y in rch] or 'none'}; .drectve equal {dr}; non-text sections equal {all(x[1] and x[2] for x in other_secs)}; sections {len(sh_)}/{len(sn_)}")
        # the thin object: its ??_G COMDAT's relocations v the retail call targets, each callee spelling = that address's tracker self
        st, stl = nf.coff(obj("ps", g)); sec = [s for i, nm, v, s_, typ, scl in stl if nm == gs and scl == 2 and s_ > 0 for s in [st[s_ - 1]]][0]
        val = [v for i, nm, v, s_, typ, scl in stl if nm == gs and scl == 2 and s_ > 0][0]
        retail = read(int(g, 16), n); xr = []
        for off, sym, typ in sec["rel"]:
            o = off - val
            x = struct.unpack_from("<I", retail, o)[0]; tgt = (int(g, 16) + o + 4 + x) & 0xffffffff if typ == 0x14 else x
            ta = "%08x" % tgt; r_ = rec.get(ta, {}); selfsym = r_.get("self_leaf") or ss.get(ta, "")
            xr.append((sym, ta, r_.get("status"), selfsym))
        ok_xr = all(s == sf or (s == "??3@YAXPAX@Z" and r_st in ("agree_std", "agree_pdb", None)) for s, ta, r_st, sf in xr)
        dsym = f"??1{X}@@UAE@XZ"
        put(g, "xr_callees", ok_xr and any(s == dsym and ta == dt for s, ta, _, _ in xr), "; ".join(f"{s} -> 0x{ta} ({st_}, self {sf or '-'})" for s, ta, st_, sf in xr))
        und = {s[4:] for s in nf.ext_syms(obj("ps", g)) if s.startswith("UND ")}
        put(g, "thin_binds", dsym in und and not any(s.startswith("??1C") and s != dsym and "Base" in s for s in und), f"UND ??1: {sorted(s for s in und if s.startswith('??1'))}")
        # /FORCE links: HEAD {owner, ddtor}; NEW one object per TU {owner}; NEW {thin} alone; planted control {owner NEW, thin} (one TU twice)
        L = {}
        for tag, objs in (("head", [obj("ph", own), obj("ph", g)]), ("new_owner", [obj("pn", own)]), ("new_thin", [obj("ps", g)]), ("control", [obj("pn", own), obj("ps", g)])):
            e = VL.env(); e.pop("LINK", None); dll = f"{V}/lk_{X}_{tag}"
            r = VL.run_tool(VL.VC / "bin" / "link.exe", ["/nologo", "/DLL", "/NOENTRY", "/FORCE", "/NODEFAULTLIB", f"/out:{dll}.dll"] + objs, e)
            t = (r.stdout or "") + (r.stderr or "")
            L[tag] = [l for l in t.splitlines() if "LNK2005" in l or "LNK4006" in l]
            L[tag + "_unres"] = sorted({m for m in re.findall(r"unresolved external symbol [^\n]*?\((\?[^)\s]+)\)", t)})
            subprocess.run(["python3", CLEAN, W] + [dll + x for x in (".dll", ".lib", ".exp")], capture_output=True)
        put(own, "link", not L["head"] and not L["new_owner"] and not L["new_thin"] and len(L["control"]) > 0,
            f"duplicates head {len(L['head'])} new(one object per TU) {len(L['new_owner'])} thin alone {len(L['new_thin'])}; planted control (owner + thin = one TU twice) {len(L['control'])} (must be > 0); unresolved head {L['head_unres']} new {L['new_owner_unres']}")
    open(f"{B}/evidence/vtunit_gates.tsv", "w").write("\n".join(rows) + "\n"); open(f"{B}/evidence/vtunit_gates.txt", "w").write("\n".join(out) + "\n")
    print("\n".join(out))
