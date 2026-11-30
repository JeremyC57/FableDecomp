#!/usr/bin/env python3
"""thunk504.py (NF504: thunk503.py with the R503-6 row_sha1 hashes, tools/hash504.py): thunk503.py: R502-7 (b) atexit-thunk units (NF503). A stand-in atexit thunk t (its initializer i only registers it) becomes an
Option S THIN row of i: i's source DEFINES the real datum (PDB spelling at the datum address the retail thunk names, from the tracker)
and VC7.1 emits the pair `_$E1` (i, the dynamic initializer) / `_$E2` (t, the atexit destructor) from that one definition, so the datum
is defined once (the landed pairs 0x0121A2DC / 0x01228AF1 and 0x0121E030 / 0x01229280 define it in both rows: LNK2005 debt).

usage (agent folder; `export S; source $S/wine/env.sh`):
  python3 tools/thunk503.py prep <b> <spec.tsv>   spec: owner thin datum [symbol]; the code is generated from the symbol (gen()); writes
                                                  batches/<b>/ and work/th_<b>/ (payloads, sandbox root). No compile.
  nohup python3 tools/thunk503.py grade <b> &     vland --recheck-landed, one at a time, timeout 900 each
  python3 tools/thunk503.py analyze <b>           object gates (see analyze) -> batches/<b>/evidence/thunk_gates.{tsv,txt}
Shapes gen() writes (else the pair is HELD with the reason):
  cls  ?M@C@@<0|1|2>V?$CCountedPointer@V<T>@@@@A, engine/C.h declares `static CCountedPointer<T> M;`: include it, define C::M
  ns   ?M@N@@3V?$CCountedPointer@V<T>@N@@@@A (a namespace global): forward-declare T in N, define N::M
  tpl  ?PClass@?$<Tpl>@V<X>@@@@0V?$CCountedPointer@V<X>@@@@A, Tpl in {CTBaseSingleton, CTBaseSingletonNoDefaultAlloc}: the landed
       0x01229400 form (template definition + explicit instantiation)"""
import os, re, sys, csv, json, struct, shutil, subprocess, collections, hashlib
S = os.environ["S"]; R = "/home/user/FableDecomp"
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); T = W + "/tools"
LT = f"{R}/tools/decomp_pipeline/linux_lane/lane_tools"; CLEAN = f"{LT}/naming_batch/clean.py"
ph, b = sys.argv[1], sys.argv[2]; B = f"{W}/batches/{b}"; V = f"{W}/work/th_{b}"
sys.path.insert(0, T)
from vthelp503 import catalog, rd, leaf, payload, entry, sandbox, exe   # noqa: E402

def sha1f(p): return hashlib.sha1(open(p, "rb").read()).hexdigest()
def pdbsets(sym):
    got = []
    for k, fn, col in (("Ego_r", "egor_pdb_names.tsv", 1), ("FableWin", "fablewin_pdb_names.tsv", 1), ("Ego_d carved", "egod_carved_names.tsv", 0)):
        for l in open(f"{R}/ghidra_out/{fn}", encoding="utf-8", errors="replace"):
            f = l.rstrip("\n").split("\t")
            if len(f) > col and f[col] == sym: got.append(k); break
    return got
CP = re.compile(r"V\?\$CCountedPointer@V(\w+)@((?:\w+@)*)@@A$")
def gen(sym):
    """(shape, code, scope_label, member) or (None, reason)"""
    m = re.match(r"\?(\w+)@\?\$(CTBaseSingleton|CTBaseSingletonNoDefaultAlloc)@V(\w+)@@@@0V\?\$CCountedPointer@V(\w+)@@@@A$", sym)
    if m:
        M, tp, X, X2 = m.groups()
        if M != "PClass" or X != X2: return None, "TPL_FORM"
        if not os.path.exists(f"{R}/rebuild/include/engine/{tp}.h"): return None, "TPL_NO_HEADER"
        if os.environ.get("TH503_TPL") != "1": return None, "TPL_DRECTVE_INCLUDE (pilot 0x0122A740: the explicit instantiation adds a /include: directive to .drectve; held for ruling R503-2)"
        code = (f'#include "engine/{tp}.h"\nclass {X};\n\ntemplate<class T> CCountedPointer<T> {tp}<T>::PClass;\n'
                f'template CCountedPointer<{X}> {tp}<{X}>::PClass;')
        return ("tpl", code, f"{tp}<{X}>", "PClass")
    m = re.match(r"\?(\w+)@(\w+)@@([012])V\?\$CCountedPointer@V(\w+)@@@@A$", sym)
    if m:
        M, C, acc, Ty = m.groups()
        h = f"{R}/rebuild/include/engine/{C}.h"
        if not os.path.exists(h): return None, "CLS_NO_HEADER"
        ht = rd(h)
        if not re.search(r"static\s+CCountedPointer\s*<\s*" + Ty + r"\s*>\s+" + M + r"\s*;", ht): return None, "CLS_MEMBER_NOT_IN_HEADER"
        if re.search(r"#\s*if[^\n]*\n(?:(?!#\s*endif)[^\n]*\n)*?[^\n]*static\s+CCountedPointer\s*<\s*" + Ty + r"\s*>\s+" + M + r"\s*;", ht):
            pass   # declared inside a conditional block: the generator does not pick macros (the compile decides: DEF symbol gate)
        # the declaration's enclosing preprocessor blocks: each `#ifdef FABLE_RETAIL_*` is an existing opt-in of that header, defined
        # before the include (R490-1 form); `#ifndef` (include guard) is skipped; any other conditional holds the row
        lines = ht.splitlines(); dl = [i for i, l in enumerate(lines) if re.search(r"static\s+CCountedPointer\s*<\s*" + Ty + r"\s*>\s+" + M + r"\s*;", l)][0]
        st_ = []
        for l in lines[:dl]:
            l2 = l.strip()
            if re.match(r"#\s*if", l2): st_.append(l2)
            elif re.match(r"#\s*else", l2) and st_: st_[-1] = "ELSE " + st_[-1]
            elif re.match(r"#\s*endif", l2) and st_: st_.pop()
        defs = []
        for c in st_:
            m2 = re.match(r"#\s*ifdef\s+(FABLE_RETAIL_\w+)$", c)
            if m2: defs.append(m2.group(1)); continue
            if re.match(r"#\s*ifndef\s+FABLE_ENGINE_\w+_H$", c): continue
            return None, "CLS_MEMBER_UNDER_CONDITIONAL " + c
        code = "".join(f"#define {d}\n" for d in defs) + f'#include "engine/CCountedPointer.h"\n#include "engine/{C}.h"\n\nCCountedPointer<{Ty}> {C}::{M};'
        return ("cls", code, C, M)
    m = re.match(r"\?(\w+)@(\w+)@@3V\?\$CCountedPointer@V(\w+)@(\w+)@@@@A$", sym)
    if m:
        M, N, Ty, N2 = m.groups()
        if N != N2: return None, "NS_TYPE_OTHER_NAMESPACE"
        code = f'#include "engine/CCountedPointer.h"\n\nnamespace {N} {{\nclass {Ty};\nCCountedPointer<{Ty}> {M};\n}}'
        return ("ns", code, N, M)
    return None, "SHAPE_UNKNOWN"

def egor_obj(scope, member):
    want = {f"`dynamic atexit destructor for '{scope}::{member}''", f"{scope}::`dynamic atexit destructor for '{member}''"}
    for l in open(f"{R}/ghidra_out/egor_obj_functions.tsv", encoding="utf-8", errors="replace"):
        f = l.rstrip("\n").split("\t")
        if len(f) > 5 and f[5] in want: return f[0].split("\\")[-1]
    return ""

if ph == "prep":
    ent = catalog(); rec = json.load(open(os.environ.get("TRK_REC", f"{W}/work/trk_base1/rec.json")))
    cat = {}
    for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8", errors="replace"):
        f = l.split("\t", 4)
        if len(f) > 3: cat[f[0].lower()] = (f[1], int(f[2]) if f[2].isdigit() else 0)
    tab = [l.rstrip("\n").split("\t") for l in open(f"{R}/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8")][1:]
    for d in ("rows", "orig/rows", "orig/tests", "head", "evidence"): os.makedirs(f"{B}/{d}", exist_ok=True)
    os.makedirs(V, exist_ok=True)
    spec = [l.split("\t") for l in open(sys.argv[3]).read().splitlines() if l.strip() and not l.startswith("#")]
    screen, res, units, selfs, rows, cat_ch, heads, newsrc, tchg, side, chain = [], [], [], [], [], [], [], {}, [], [], []
    PH, PN, PS = [], [], []
    for x in spec:
        own, th, dat = x[0], x[1], x[2]
        r = rec.get(dat, {}); sym = x[3] if len(x) > 3 and x[3] else r.get("pdb_spelling", "")
        if not sym: screen.append((own, th, dat, "HOLD", "DATUM_NO_PDB_SPELLING " + r.get("status", "-"))); continue
        g = gen(sym)
        if g[0] is None: screen.append((own, th, dat, "HOLD", g[1] + " " + sym)); continue
        shape, code, scope, member = g
        so, st = ent[own]["Source"], ent[th]["Source"]
        ot, tt = rd(f"{R}/rebuild/src/compiled/{so}"), rd(f"{R}/rebuild/src/compiled/{st}")
        if "#include \"../src/compiled/" in ot or "#include \"../src/compiled/" in tt: screen.append((own, th, dat, "HOLD", "ALREADY_THIN")); continue
        sets = pdbsets(sym); obj = egor_obj(scope, member)
        olf, tlf = rec[own]["self_leaf"], rec[th]["self_leaf"]
        tn = cat[th][1]; on = cat[own][1]
        nm_t = f"{scope}::`dynamic atexit destructor for '{member}''"; nm_i = f"{scope}::`dynamic initializer for '{member}''"
        stand = re.findall(r"^(?:struct|class)\s+(\w+)\s*\{", ot, re.M); gst = re.findall(r"^\w+\s+(g_\w+)\s*;", ot, re.M)
        nt = (f"// {nm_i} -- the static's dynamic initializer: the inline default constructor's zero stores fold away (the static is\n"
              f"//   zero-initialised), so it only registers the atexit destructor 0x{th.upper()} with _atexit\n"
              f"// Leaf: _$E1\n"
              f"// Retail: Fable.exe (TLC, VC7.1) @ 0x{own.upper()}, {on} bytes (push of the atexit destructor, call _atexit 0x004012BC, pop, ret).\n"
              f"// Option S owner (NF504, R502-7 (b)): VC7.1 emits a static's dynamic initializer (_$E1) and its atexit destructor (_$E2) only in\n"
              f"//   the TU that defines it, so this one definition produces both: 0x{th.upper()} ({nm_t}) is graded as the thin row\n"
              f"//   {st} (it includes this file), and the datum is defined once.\n"
              f"// Identity: the retail atexit destructor names the static at 0x{dat.upper()}; its spelling there is {sym} (tracker PDB spelling at\n"
              f"//   that address; name sets: {', '.join(sets) or 'none'}). Ego_r.pdb: `dynamic initializer for` / `dynamic atexit destructor for`\n"
              f"//   '{scope}::{member}' in {obj or '(no Ego_r object found)'}.\n"
              f"//   Was the stand-in {' / '.join(stand + gst) or '(none)'} (a descriptive static whose destructor was left undefined).\n"
              f"{code}   // 0x{dat.upper()}\n")
        thin = (f"// {nm_t} -- the inline ~CCountedPointer on the static {scope}::{member} at exit: release the counted object through its\n"
                f"//   info block (delete function, then operator delete of the block) on the last reference, then null both words\n"
                f"// Leaf: _$E2\n"
                f"// Retail: Fable.exe (TLC, VC7.1) @ 0x{th.upper()}, {tn} bytes; registered with atexit by the dynamic initializer 0x{own.upper()}.\n"
                f"// Identity (NF504, R502-7 (b)): the static at 0x{dat.upper()} is {sym} (tracker PDB spelling at that address; name sets:\n"
                f"//   {', '.join(sets) or 'none'}); Ego_r.pdb `dynamic atexit destructor for '{scope}::{member}'' in {obj or '(none found)'}.\n"
                f"//   Was the stand-in {tlf} on a descriptive static.\n"
                f"// TU (Option S, owner 0x{own.upper()}): the compiler emits this function as _$E2 from the static's definition in its initializer's\n"
                f"//   translation unit, included below with no code of its own.\n"
                f"#include \"../src/compiled/{so}\"\n")
        newsrc[so] = nt
        shutil.copy(f"{R}/rebuild/src/compiled/{so}", f"{B}/orig/rows/{own}.cpp"); shutil.copy(f"{R}/rebuild/src/compiled/{st}", f"{B}/orig/rows/{th}.cpp")
        for a in (own, th):
            tp = ent[a].get("TestSource")
            if tp and os.path.exists(f"{R}/rebuild/tests/{tp}"): shutil.copy(f"{R}/rebuild/tests/{tp}", f"{B}/orig/tests/{a}_test.cpp")
        open(f"{B}/rows/{own}.cpp", "w", encoding="utf-8").write(nt); open(f"{B}/rows/{th}.cpp", "w", encoding="utf-8").write(thin)
        rows += [own, th]
        res.append((own, "ACCEPT", olf, "_$E1", f"{b}: NF504 R502-7 (b) Option S owner: defines {sym} (shape {shape}) in place of the stand-in static; leaf _$E1 unchanged"))
        res.append((th, "ACCEPT", tlf, "_$E2", f"{b}: NF504 R502-7 (b) Option S thin member of {own}: the compiler's atexit destructor _$E2 of {sym}"))
        units += [(own, own, "S"), (th, own, "S")]
        selfs += [(own, "_$E1", "RELOCATION_MATCH", "_$E1"), (th, "_$E2", "RELOCATION_MATCH", "_$E2")]
        cat_ch += [(own, rec[own]["catalog"], nm_i, "RHP6-7 relabel to the PDB proc name"), (th, rec[th]["catalog"], nm_t, "RHP6-7 relabel to the PDB proc name")]
        for f in tab:
            if f[2] in (own, th) and f[0] != sym:
                tchg.append(("delete", f[0], f[1], f[2], f"NF504 {b}: the row no longer binds this stand-in (R502-7 (b) unit {own} / {th})"))
        side.append((th, dat, sym, "@THIN_SHA1@", f"NF504 {b}: the thin row's compiled _$E2 binds this datum (reloc_identity); R501-1"))
        chain.append((own, th, "@OWNER_SHA1@", f"NF504 {b}: _$E1 only registers _$E2 (R501-2 / R502-5)"))
        heads += [entry(ent, own, ot, olf), entry(ent, th, tt, tlf)]
        PH += [entry(ent, own, ot, olf), entry(ent, th, tt, tlf)]
        PN.append(entry(ent, own, nt, "_$E1")); PS.append(entry(ent, th, thin, "_$E2"))
    # hashes of the NEW files as they will land
    # NF504 (R503-6, coordinator 2026-11-29): the hashes are the tree's naming_status.row_sha1 (thin row: thin file + every included owner),
    # computed by tools/hash504.py over an overlay holding the NEW owner and thin files at their Source paths
    hov = f"{V}/hashovl"
    if os.path.exists(hov): subprocess.run(["python3", CLEAN, W, hov], capture_output=True)
    for a in rows:
        d_ = f"{hov}/rebuild/src/compiled/{ent[a]['Source']}"; os.makedirs(os.path.dirname(d_), exist_ok=True); shutil.copy(f"{B}/rows/{a}.cpp", d_)
    hs = dict(l.split("\t") for l in subprocess.run(["python3", f"{T}/hash504.py", "--overlay", hov] + [ent[a]["Source"] for a in rows],
                                                     capture_output=True, text=True).stdout.splitlines())
    H = {a: hs[ent[a]["Source"]] for a in rows}
    assert all(H.values()), H
    side = [(a, d, s, H[a], n) for a, d, s, _, n in side]
    chain = [(a, t, H[a], n) for a, t, _, n in chain]
    json.dump({"result": {"authored": heads}}, open(f"{B}/head/payload.json", "w"))
    open(f"{B}/rows.txt", "w").write("".join(a + "\n" for a in rows))
    open(f"{B}/RESULTS.tsv", "w").write("address\tverdict\told\tnew\treason\n" + "".join("\t".join(x) + "\n" for x in res))
    open(f"{B}/UNITS.tsv", "w").write("address\tunit\tkind\n" + "".join("\t".join(x) + "\n" for x in units))
    ss = {l.split("\t")[0]: l.rstrip("\n") for l in open(f"{R}/rebuild/oracles/self_symbols.tsv", encoding="utf-8")}
    open(f"{B}/SELF_SYMBOLS.tsv", "w").write("address\tsymbol\tstatus\tleaf_given\tcurrent_line\n" + "".join("\t".join(x) + "\t" + ss.get(x[0], "(none)").replace("\t", " | ") + "\n" for x in selfs))
    open(f"{B}/TABLE_CHANGES.tsv", "w").write("action\tsymbol\ttarget\twitness\tnote\n" + "".join("\t".join(x) + "\n" for x in tchg))
    open(f"{B}/DATUM_WITNESSES.tsv", "w").write("row\tdatum_target\tsymbol\trow_sha1\tnote\n" + "".join("\t".join(x) + "\n" for x in side))
    open(f"{B}/EINIT_THUNKS.tsv", "w").write("row\tthunk\trow_sha1\tnote\n" + "".join("\t".join(x) + "\n" for x in chain))
    open(f"{B}/CATALOG.tsv", "w").write("address\tcatalog_now\tcatalog_new\tnote\n" + "".join("\t".join(x) + "\n" for x in cat_ch))
    open(f"{B}/SCREEN.tsv", "w").write("owner\tthin\tdatum\tverdict\treason\n" + "".join("\t".join(x) + "\n" for x in screen))
    open(f"{B}/route.txt", "w").write("NF504 R502-7 (b): the atexit thunk as an Option S thin row (_$E2) of its initializer, which defines the PDB-named datum once\n")
    payload(f"{V}/ph/payload.json", PH); payload(f"{V}/pn/payload.json", PN); payload(f"{V}/ps/payload.json", PS)
    payload(f"{V}/sh/payload.json", PH); payload(f"{V}/sn/payload.json", PN + PS); payload(f"{V}/po/payload.json", PN)
    sandbox(f"{V}/root", newsrc)
    json.dump({"rows": rows, "pairs": [(x[0], x[1], x[2]) for x in spec if x[0] in rows], "newsrc": list(newsrc)}, open(f"{V}/prep.json", "w"))
    print("prep", b, "rows", len(rows), "held", len(screen)); [print("  HOLD", *x) for x in screen]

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
    import nf
    sys.path.insert(0, f"{R}/tools/decomp_pipeline")
    import verify_and_land as VL
    prep = json.load(open(f"{V}/prep.json")); rec = json.load(open(os.environ.get("TRK_REC", f"{W}/work/trk_base1/rec.json")))
    read = exe(); out, rows = [], ["owner\taddress\tgate\tverdict\tdetail"]
    cat = {}
    for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8", errors="replace"):
        f = l.split("\t", 4)
        if len(f) > 3: cat[f[0].lower()] = int(f[2]) if f[2].isdigit() else 0
    def obj(k, a): return f"{V}/{k}/wd/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
    def grades(k):
        g = {}
        for l in open(f"{V}/{k}/vland.log", errors="replace"):
            m = re.match(r"^([0-9a-f]{8})\s+(\S+)\s+(\S+)\s+(\S+)", l)
            if m and m.group(2) != "WARN": g.setdefault(m.group(1), (m.group(2), m.group(3)))
        return g
    def warns(k, a):
        return sorted({l.split()[2] for l in open(f"{V}/{k}/vland.log", errors="replace") if l.startswith(a) and len(l.split()) > 2 and l.split()[1] == "WARN"})
    G = {k: (grades(k) if os.path.exists(f"{V}/{k}/vland.log") else {}) for k in ("ph", "pn", "ps", "sh", "sn", "po")}
    sides = {l.split("\t")[0]: l.split("\t") for l in open(f"{B}/DATUM_WITNESSES.tsv").read().splitlines()[1:]}
    for own, th, dat in prep["pairs"]:
        def put(a, gate, ok_, det): rows.append(f"{own}\t{a}\t{gate}\t{'PASS' if ok_ else 'FAIL'}\t{det}"); out.append(f"  {a} {gate}: {'PASS' if ok_ else 'FAIL'} {det}")
        out.append(f"## owner {own} thin {th} datum {dat}")
        sym = sides[th][2]
        h, nn = G["ph"].get(own), G["pn"].get(own)
        put(own, "vland", bool(nn) and nn[0] in ("MATCH", "RELOCATION_MATCH") and nn[1] == "PASS" and h is not None and h[0] == nn[0], f"HEAD {h} NEW {nn}")
        po = G["po"].get(own)
        put(own, "vland_strict_leaf", bool(po) and po[0] in ("MATCH", "RELOCATION_MATCH") and po[1] == "PASS", f"NEW owner LANDVERIFY_STRICT_LEAF=1: {po}")
        h, nn = G["ph"].get(th), G["ps"].get(th)
        put(th, "vland_strict_leaf", bool(h) and bool(nn) and h[0] == nn[0] and nn[0] in ("MATCH", "RELOCATION_MATCH") and nn[1] == "PASS", f"HEAD {h} NEW (strict leaf, Leaf _$E2) {nn}; NEW warnings {warns('ps', th)}")
        for a in (own, th):
            sh_, sn_ = G["sh"].get(a, ("-",))[0], G["sn"].get(a, ("-",))[0]
            put(a, "strict_r449d", not (sh_ != "HEADER_POLICY" and sn_ == "HEADER_POLICY") and sn_ != "-", f"HEAD {sh_} NEW {sn_}")
        # owner object: one _$E1 / _$E2 pair; _$E1 section equal HEAD v NEW; _$E1's dir32 names _$E2; DEF datum = the spelling
        sh_, slh = nf.coff(obj("ph", own)); sn_, sln = nf.coff(obj("pn", own))
        def esec(secs, sl, nm):
            for i, n_, v, sec, typ, scl in sl:
                if n_ == nm and sec > 0: return secs[sec - 1], v
            return None, None
        es = sorted({n_ for i, n_, v, sec, typ, scl in sln if re.fullmatch(r"_\$E\d+", n_) and sec > 0})
        a1, _ = esec(sh_, slh, "_$E1"); b1, _ = esec(sn_, sln, "_$E1")
        put(own, "one_pair", es == ["_$E1", "_$E2"], f"NEW object _$E symbols {es}")
        eq1 = a1 is not None and b1 is not None and a1["data"] == b1["data"] and [(o, t) for o, s_, t in a1["rel"]] == [(o, t) for o, s_, t in b1["rel"]]
        put(own, "objgate_E1", eq1 and b1 is not None and [s_ for o, s_, t in b1["rel"]] == ["_$E2", "_atexit"] or (eq1 and b1 is not None and "_$E2" in [s_ for o, s_, t in b1["rel"]]),
            f"_$E1 bytes + relocation offsets/types equal HEAD v NEW: {eq1}; NEW _$E1 relocations {[s_ for o, s_, t in b1['rel']] if b1 else None}; HEAD {[s_ for o, s_, t in a1['rel']] if a1 else None}")
        dr = [(s1["data"] == s2["data"]) for s1 in sh_ for s2 in sn_ if s1["name"] == ".drectve" and s2["name"] == ".drectve"]
        put(own, "drectve", dr == [True] or (not dr and not [s for s in sn_ if s["name"] == ".drectve"]), f".drectve equal {dr}")
        dh = {x[4:] for x in nf.ext_syms(obj("ph", own)) if x.startswith("DEF ")}; dn = {x[4:] for x in nf.ext_syms(obj("pn", own)) if x.startswith("DEF ")}
        uh = {x[4:] for x in nf.ext_syms(obj("ph", own)) if x.startswith("UND ")}; un = {x[4:] for x in nf.ext_syms(obj("pn", own)) if x.startswith("UND ")}
        put(own, "def_datum", sym in dn, f"DEF gained {sorted(dn - dh)} lost {sorted(dh - dn)}; UND gained {sorted(un - uh)} lost {sorted(uh - un)}")
        gained = sorted((dn - dh) | (un - uh))
        npdb = [s for s in gained if not pdbsets(s) and s not in ("??3@YAXPAX@Z", "_atexit")]
        put(own, "name_gate_like_for_like", not npdb, f"symbols gained not in a PDB set: {npdb or 'none'}")
        # absolute callee / datum check on _$E2 v the retail thunk
        st, stl = nf.coff(obj("ps", th)); sec, val = esec(st, stl, "_$E2")
        retail = read(int(th, 16), cat[th]); xr = []
        for off, s_, typ in (sec["rel"] if sec else []):
            o = off - val; x = struct.unpack_from("<I", retail, o)[0]
            tgt = (int(th, 16) + o + 4 + x) & 0xffffffff if typ == 0x14 else x
            ta = "%08x" % tgt; r_ = rec.get(ta, {})
            xr.append((s_, ta, r_.get("status", "-"), r_.get("self_leaf") or r_.get("pdb_spelling", "")))
        dv = int(dat, 16)
        okd = all((s_ == sym and int(ta, 16) in (dv, dv + 4)) or (s_ == "??3@YAXPAX@Z" and sf == "??3@YAXPAX@Z") for s_, ta, stt, sf in xr) and bool(xr)
        put(th, "reloc_identity_abs", okd, "; ".join(f"{s_} -> 0x{ta} ({stt}, self {sf[:40] or '-'})" for s_, ta, stt, sf in xr))
        # links: HEAD {owner, thin}; NEW one object per TU {owner}; planted control {owner NEW, thin NEW} = one TU twice (must flag)
        L = {}
        for tag, objs in (("head", [obj("ph", own), obj("ph", th)]), ("new", [obj("pn", own)]), ("control", [obj("pn", own), obj("ps", th)])):
            e = VL.env(); e.pop("LINK", None); dll = f"{V}/lk_{own}_{tag}"
            r = VL.run_tool(VL.VC / "bin" / "link.exe", ["/nologo", "/DLL", "/NOENTRY", "/FORCE", "/NODEFAULTLIB", f"/out:{dll}.dll"] + objs, e)
            t = (r.stdout or "") + (r.stderr or "")
            L[tag] = [l for l in t.splitlines() if "LNK2005" in l or "LNK4006" in l]
            L[tag + "_u"] = sorted(set(re.findall(r"unresolved external symbol (?:\"[^\"]*\" \()?(\S+?)\)?$", t, re.M)))
            subprocess.run(["python3", CLEAN, W] + [dll + x for x in (".dll", ".lib", ".exp")], capture_output=True)
        put(own, "link", not L["head"] and not L["new"] and len(L["control"]) > 0,
            f"duplicates HEAD {len(L['head'])} NEW {len(L['new'])}; control (one TU twice) {len(L['control'])} (> 0); unresolved HEAD {L['head_u']} NEW {L['new_u']}")
    open(f"{B}/evidence/thunk_gates.tsv", "w").write("\n".join(rows) + "\n"); open(f"{B}/evidence/thunk_gates.txt", "w").write("\n".join(out) + "\n")
    print("\n".join(out))
