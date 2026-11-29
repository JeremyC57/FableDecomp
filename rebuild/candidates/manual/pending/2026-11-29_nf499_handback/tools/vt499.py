#!/usr/bin/env python3
"""vt499.py: the NF499 VTABLE_UNIT experiment (evidence for one ruling; nothing lands). For each class (ctor row, deleting-destructor row):
  prep     (after lock.sh NF499 on both rows) write work/vt/<cls>/: HEAD payload {ctor, ddtor} and NEW payload {ctor', ddtor'} where
           ctor' = the landed constructor row with `virtual ~X();` declared in its class model (when the model lacks it; nothing defined),
           ddtor' = the same TU text as ctor' with `// Leaf: <the PDB ??_G / ??_E symbol>` (the experiment inlines the owner text instead of
           `#include "../src/compiled/<owner>"`, because the owner change is not landed; an Option S thin row would include it);
           and clang-precheck every file into work/vt/pre.log
  grade    (background, a later call) vland --recheck-landed HEAD then NEW (LANDVERIFY_STRICT_LEAF=1) under one work path per class
  analyze  symbol tables (??_7 / ??_G / ??_E / ??1 / ??_R4 present?), grades, objsec of the ctor HEAD v NEW, the ??_7 section's
           relocations v the retail vftable (slot count, slot targets by address, the COL's TypeDescriptor name), /FORCE link of the
           ctor HEAD + ddtor HEAD objects v the ONE new object (duplicates), and a planted control (ctor' + ddtor' objects of one TU linked
           together must report LNK2005). Writes work/vt/ANALYSIS.tsv + per-class text; no bytes are written anywhere.
usage: python3 tools/vt499.py prep|grade|analyze"""
import os, re, sys, json, struct, subprocess, shutil, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import nf
R = "/home/user/FableDecomp"; W = str(nf.A); V = f"{W}/work/vt"; LT = f"{R}/tools/decomp_pipeline/linux_lane/lane_tools"
CLEAN = f"{LT}/naming_batch/clean.py"
CLS = [("CXMVPlayerBuffers", "0042db40", "0042db60", "??_GCXMVPlayerBuffers@@UAEPAXI@Z", "01230c34"),
       ("CPhysicsMeshObject", "006a6b80", "006a6ba0", "??_ECPhysicsMeshObject@@UAEPAXI@Z", None),
       ("CManagedTexture", "00a00600", "00a00620", "??_GCManagedTexture@@UAEPAXI@Z", None)]
import csv
VT = {}
for r in csv.DictReader(open(f"{R}/rebuild/manifest/rtti-vtables-full.tsv"), delimiter="\t"):
    if r["col_offset"] == "0": VT.setdefault(r["class"], []).append(r)
ph = sys.argv[1]
def entry(a, src, leaf):
    e = nf.blk(a); kv = dict(re.findall(r"(\w+) = '([^']*)'", e))
    tst = open(f"{R}/rebuild/tests/{kv['TestSource']}", encoding="utf-8").read() if kv.get("TestSource") else ""
    d = dict(address=a, module=kv.get("Module", ""), name=a, source_cpp=src, test_cpp=tst, leaf=leaf, pass_pattern=kv.get("PassPattern", f"{a}_TEST PASS"))
    ex = [f for f in kv.get("CompilerFlags", "").split() if f not in ("/O2", "/Oy", "/W3")]
    if ex: d["flags"] = ex
    return d
if ph == "prep":
    os.makedirs(V, exist_ok=True); open(f"{V}/pre.log", "w").close()
    cat = {l.split("\t")[0]: l for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv").read().splitlines()[1:]}
    for c, ct, g, sym, _ in CLS:
        D = f"{V}/{c}"; os.makedirs(D, exist_ok=True)
        cs = open(str(nf.src_of(ct)), encoding="utf-8").read(); gs = open(str(nf.src_of(g)), encoding="utf-8").read()
        lc = re.search(r"^//\s*Leaf:\s*(\S+)", cs, re.M).group(1)
        ncs = cs
        if not re.search(r"virtual\s+~" + c + r"\s*\(", cs):
            m = list(re.finditer(r"^(\s*)" + c + r"\(\);", cs, re.M))
            assert len(m) == 1, c
            ncs = cs[:m[0].end()] + f"\n{m[0].group(1)}virtual ~{c}();                  // NF499 VTABLE_UNIT: the user-declared virtual destructor (defined elsewhere, ??1 at its own row)" + cs[m[0].end():]
        ngs = re.sub(r"^//\s*Leaf:.*$", "// Leaf: " + sym, ncs, count=1, flags=re.M)
        ngs = "// NF499 VTABLE_UNIT experiment: the deleting destructor graded from the constructor's TU (retail places it right after the\n//   constructor); an Option S thin row would `#include` the owner instead of repeating its text.\n" + ngs
        for nm, t in (("ctor_head.cpp", cs), ("ctor_new.cpp", ncs), ("g_head.cpp", gs), ("g_new.cpp", ngs)): open(f"{D}/{nm}", "w").write(t)
        lg = re.search(r"^//\s*Leaf:\s*(\S+)", gs, re.M); lg = lg.group(1) if lg else "?ScalarDeletingDestructor@" + c + "@@QAEPAXI@Z"
        for k, pl in (("h", [entry(ct, cs, lc), entry(g, gs, lg)]), ("n", [entry(ct, ncs, lc), entry(g, ngs, sym)])):
            os.makedirs(f"{D}/p{k}", exist_ok=True)
            json.dump({"result": {"authored": pl}}, open(f"{D}/p{k}/payload.json", "w"))
            open(f"{D}/p{k}/oracle.tsv", "w").write("address\tname\tlength\tbytes\n" + "".join("\t".join(cat[x["address"]].split("\t")[:4]) + "\n" for x in pl))
        tests = [str(nf.test_of(a)) for a in (ct, g) if nf.test_of(a)]
        subprocess.run(["bash", f"{W}/tools/pre481.sh", f"{V}/pre.log", f"{D}/ctor_head.cpp", f"{D}/ctor_new.cpp", f"{D}/g_head.cpp", f"{D}/g_new.cpp"] + tests)
    print(open(f"{V}/pre.log").read())
elif ph == "grade":
    e = dict(os.environ)
    for c, ct, g, sym, _ in CLS:
        D = f"{V}/{c}"
        for k in ("h", "n"):
            subprocess.run(["python3", CLEAN, W, f"{D}/wd"], capture_output=True)
            ee = dict(e, LANDVERIFY_WORK=f"{D}/wd")
            if k == "n": ee["LANDVERIFY_STRICT_LEAF"] = "1"
            with open(f"{D}/vland_{k}.log", "w") as lf:
                subprocess.run(["timeout", "900", "python3", "-u", f"{LT}/vland.py", f"{D}/p{k}/payload.json", f"{D}/p{k}/oracle.tsv", "--recheck-landed"],
                               cwd=f"{W}/work/rsroot", stdout=lf, stderr=subprocess.STDOUT, env=dict(ee, FABLE_ROOT=f"{W}/work/rsroot"))
            subprocess.run(["python3", CLEAN, W, f"{D}/wd_{k}"], capture_output=True); os.rename(f"{D}/wd", f"{D}/wd_{k}")
    open(f"{V}/grade.done", "w").write("done\n")
elif ph == "analyze":
    secs_x = nf.exe()
    def rd(va, n):
        for nm, base, data, ch in secs_x:
            if base <= va < base + len(data): return data[va - base: va - base + n]
        return b""
    def u32(va): b = rd(va, 4); return struct.unpack("<I", b)[0] if len(b) == 4 else None
    def cstr(va):
        b = rd(va, 128); return b[:b.index(b"\0")].decode("latin1") if b"\0" in b else ""
    out = []; txt = []
    for c, ct, g, sym, _ in CLS:
        D = f"{V}/{c}"
        def obj(k, a): return f"{D}/wd_{k}/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
        def grade(k):
            gr = {}
            for l in open(f"{D}/vland_{k}.log", errors="replace"):
                m = re.match(r"^([0-9a-f]{8})\s+(\S+)\s+(\S+)\s+(.*)$", l)
                if m and m.group(2) != "WARN": gr.setdefault(m.group(1), (m.group(2), m.group(3), m.group(4).strip()))
            return gr
        gh, gn = grade("h"), grade("n")
        txt.append(f"## {c} (ctor 0x{ct}, deleting destructor 0x{g} = {sym})")
        txt.append(f"grades HEAD: ctor {gh.get(ct)} ddtor {gh.get(g)} | NEW: ctor {gn.get(ct)} ddtor {gn.get(g)}")
        info = {}
        for k in ("h", "n"):
            for a in (ct, g):
                p = obj(k, a)
                if not os.path.exists(p): txt.append(f"  {k} {a}: no object"); continue
                ss = sorted(s for s in nf.ext_syms(p) if re.search(r" \?\?(_7|_G|_E|1|_R4|_R0|0)", s))
                info[(k, a)] = ss
                txt.append(f"  {k} {a} special symbols: " + "; ".join(ss))
        # the ??_7 section of the NEW ctor object v retail
        vr = VT.get(c, []); va = int(vr[0]["vtable_va"], 16) if vr else None
        verdict = []
        p = obj("n", ct)
        if os.path.exists(p) and va:
            secs, sl = nf.coff(p)
            v7 = [s for s in sl if s[1].startswith("??_7" + c + "@@")]
            if v7:
                i, n, val, sec, typ, scl = v7[0]; S_ = secs[sec - 1]
                rel = sorted(S_["rel"]); slots = [(o - val) // 4 for o, s, t in rel if o >= val]
                col = [s for o, s, t in rel if o == val - 4]
                rslots = sorted(vr, key=lambda r: int(r["slot"]))
                ok_n = len([o for o, s, t in rel if o >= val]) == len(rslots)
                tgt = [s for o, s, t in rel if o >= val]
                # retail slot targets by address -> the PDB spelling the tracker gives each slot address (SCREEN_BE / self_symbols)
                want = [sym if r["func_va"] == g else r["func_va"] for r in rslots]
                ok_t = tgt == want
                colva = u32(va - 4); td = u32(colva + 12) if colva else None; tdn = cstr(td + 8) if td else ""
                ok_c = bool(col) and col[0] == f"??_R4{c}@@6B@" and tdn == f".?AV{c}@@"
                data_eq = all(b == 0 for b in S_["data"]) if S_["data"] else True
                verdict = [("slots", len(tgt), len(rslots), ok_n), ("targets", tgt, want, ok_t), ("COL", col, tdn, ok_c), ("data_all_reloc", data_eq)]
                txt.append(f"  NEW ??_7 section: {len(tgt)} slot(s) -> {tgt}; retail {len(rslots)} slot(s) at 0x{va:08x} -> {want}; COL reloc {col}, retail COL TypeDescriptor {tdn}")
            else: txt.append("  NEW ctor object has no ??_7 symbol")
        # link: HEAD objects {ctor, ddtor} v the one NEW object of the TU; control: both NEW objects of one TU
        L = {}
        for tag, objs in (("head", [obj("h", ct), obj("h", g)]), ("new", [obj("n", ct)]), ("control", [obj("n", ct), obj("n", g)])):
            objs = [o for o in objs if os.path.exists(o)]
            import verify_and_land as VL
            e = VL.env(); e.pop("LINK", None)
            dll = f"{D}/lk_{tag}"
            r = VL.run_tool(VL.VC / "bin" / "link.exe", ["/nologo", "/DLL", "/NOENTRY", "/FORCE", "/NODEFAULTLIB", f"/out:{dll}.dll"] + objs, e)
            t = (r.stdout or "") + (r.stderr or "")
            d = [re.sub(r"^.*?: ", "", l).strip()[:160] for l in t.splitlines() if "LNK2005" in l or "LNK4006" in l]
            L[tag] = d
            subprocess.run(["python3", CLEAN, W] + [dll + x for x in (".dll", ".lib", ".exp")], capture_output=True)
            txt.append(f"  link {tag} ({len(objs)} objects): duplicates {len(d)}" + ("".join("\n     " + x for x in d[:4])))
        o = subprocess.run(["python3", f"{LT}/naming_batch/agent_tools/nf314/objsec.py", obj("h", ct), obj("n", ct)], capture_output=True, text=True).stdout
        txt.append("  objsec ctor HEAD v NEW: " + " / ".join(o.strip().splitlines()[-4:]))
        out.append((c, ct, g, sym, str(gh.get(g)), str(gn.get(g)), str(gn.get(ct)), str(verdict), str({k: len(v) for k, v in L.items()})))
    open(f"{V}/ANALYSIS.txt", "w").write("\n".join(txt) + "\n")
    open(f"{V}/ANALYSIS.tsv", "w").write("class\tctor\tddtor\tsymbol\tddtor_head\tddtor_new\tctor_new\tvftable\tlink_dups\n" + "".join("\t".join(x) + "\n" for x in out))
    print("\n".join(txt))
