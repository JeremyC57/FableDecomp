#!/usr/bin/env python3
"""lgen507.py (NF507): lgen505 + the F506-1 caller wave: access507 for selves and callers; the --pairs run takes --virtual --virt-inherit
--multi-scope --qual-virtual (a caller may declare the base member virtual when every call is base-qualified); a caller whose OWN self
flips with it (its member overrides the newly virtual base member, F505-4 0x00852FD0) is a double rename: its Leaf becomes its PDB
spelling and it gets a selfren / renames line of its own (both PDB sets must carry the new spelling).
lgen504.py: the NF504 letters pilot generator (F503-6). gen499's `gen` phase for the access route with the caller edit WIRED (gen499
held every access unit with callers: "caller edit not wired"). No hand edits: the self through access504 --wide --virtual --ret --one-set
--any-binder --only (access499 + --any-binder), each census caller through access504 --pairs (gen499 t1gen's caller edit). Writes a
gen499-form batch (rows, orig, renames, selfren, UNITS.tsv_in, refscan syms, route), so gen504 lock / gates / finish run on it unchanged.
usage: python3 tools/lgen504.py plan <REFS.tsv> <PRESCREEN.tsv> <out.tsv>        units + caller screen (no generation)
       python3 tools/lgen504.py gen <b> <plan.tsv> <targets.txt>                   generate batch <b> from the listed READY targets
Caller screen (a held caller holds its unit): T3_PORT_QUEUE column 2 / unit column, Codex reserved, open claim, lock not ours, research
holds, thin (includes ../src/compiled/), included by another landed source / test. Table witnesses of the old spelling outside the census
hits hold the unit (gen499 rule). Census callers with NO table line on the old spelling are hidden binders: lgen writes an `add` line for
each (the new spelling at the target, witness the caller) into HIDDEN_ADDS.tsv; finish merges them into TABLE_CHANGES."""
import os, re, sys, csv, json, shutil, subprocess, collections
A = sys.argv; S = os.environ["S"]; R = "/home/user/FableDecomp"
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); T = W + "/tools"
CLEAN = f"{R}/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py"
def tsv(p): return list(csv.DictReader(open(p), delimiter="\t")) if os.path.exists(p) else []
def cat():
    ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
        if a and kv.get("Source"): ent[a] = kv
    return ent
def table():
    rb = collections.defaultdict(list)
    for l in open(f"{R}/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
        f = l.split("\t")
        if len(f) > 2: rb[f[0]].append((f[1].lower(), f[2].lower()))
    return rb
def screen(ent):
    t3 = [l.rstrip("\n").split("\t") for l in open(f"{R}/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv", encoding="utf-8", errors="replace")]
    hdr = t3[0]
    resv = open(f"{R}/rebuild/candidates/manual/pending/2026-11-22_codex_pass28/RESERVED.tsv", encoding="utf-8", errors="replace").read().lower()
    claims = [l for l in open(f"{R}/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv", encoding="utf-8", errors="replace")] \
        if os.path.exists(f"{R}/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv") else []
    holds = open(f"{R}/rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv", encoding="utf-8", errors="replace").read().lower()
    inc = collections.defaultdict(set)
    for a, kv in ent.items():
        for k, d in (("Source", "src/compiled"), ("TestSource", "tests")):
            p = f"{R}/rebuild/{d}/{kv.get(k, '')}"
            if kv.get(k) and os.path.exists(p):
                for m in re.finditer(r'#\s*include\s*"(?:\.\./)+src/compiled/([^"]+)"', open(p, encoding="utf-8", errors="replace").read()): inc[m.group(1)].add(a)
    def why(a):
        w = []
        for f in t3[1:]:
            cols = " ".join(f[1:2] + [x for i, x in enumerate(f) if i < len(hdr) and hdr[i] in ("unit", "addresses")]).lower()
            if re.search(r"(0x)?" + a + r"\b", cols): w.append("T3:" + f[0]); break
        if a in resv: w.append("RESERVED")
        if any(a in c.lower() and "\tdone" not in c.lower() for c in claims): w.append("CLAIM")
        p = f"{S}/w22/nflocks/{a}/owner"; o = open(p).read().strip() if os.path.exists(p) else "released"
        if o not in ("released", "NF518"): w.append("LOCK:" + o)
        if a in holds and a not in os.environ.get("RESEARCH_WAIVE", "").split(","): w.append("RESEARCH_HOLD")   # NF507: a hold whose route IS this unit (named per run)
        src = ent.get(a, {}).get("Source", "")
        if not src: w.append("NOT_LANDED"); return w
        if re.search(r'#\s*include\s*"(?:\.\./)+src/compiled/', open(f"{R}/rebuild/src/compiled/{src}", encoding="utf-8", errors="replace").read()): w.append("THIN")
        if inc.get(src): w.append("INCLUDED_BY:" + ",".join(sorted(inc[src])))
        return w
    return why

if A[1] == "plan":
    refs = {r["symbol"]: r for r in tsv(A[2])}; pre = tsv(A[3]); ent = cat(); rb = table(); why = screen(ent)
    out = []
    for r in pre:
        t, old, new = r["target"], r["old"], r["new"]
        if r["verdict"] != "READY": out.append((t, "HOLD", "prescreen", r["reason"], "", "", old, new)); continue
        x = refs.get(old)
        if not x: out.append((t, "HOLD", "census", "no census line", "", "", old, new)); continue
        if x["status"] != "REFS" or x.get("locked_not_compiled"): out.append((t, "HOLD", "census", f"census {x['status']} {x.get('locked_not_compiled','')}"[:120], "", "", old, new)); continue
        cs = sorted({c for c in x["addresses"].split(",") if c and c != t})
        wit = sorted({w for tg, w in rb.get(old, []) if w != t})
        if set(wit) - set(cs): out.append((t, "HOLD", "census", "table witness outside the census hits: " + ",".join(sorted(set(wit) - set(cs))), ",".join(cs), "", old, new)); continue
        held = [(c, why(c)) for c in cs]; held = [(c, w) for c, w in held if w]
        if held: out.append((t, "HOLD", "caller_screen", "; ".join(f"{c} {' '.join(w)}" for c, w in held)[:200], ",".join(cs), "", old, new)); continue
        hidden = [c for c in cs if c not in wit]
        out.append((t, "READY", "plan", "", ",".join(cs), ",".join(hidden), old, new))
    with open(A[4], "w") as o:
        o.write("target\tverdict\tstage\treason\tcallers\thidden\told\tnew\n" + "".join("\t".join(x) + "\n" for x in out))
    c = collections.Counter((x[1], x[2]) for x in out); print(c)
    print("READY rows (self + callers):", sum(1 + len(x[4].split(",")) if x[4] else 1 for x in out if x[1] == "READY"))

elif A[1] == "gen":
    b = A[2]; plan = {r["target"]: r for r in tsv(A[3])}; want = open(A[4]).read().split()
    G = f"{W}/work/g_{b}"; B = f"{W}/batches/{b}"; os.makedirs(G, exist_ok=True); ent = cat()
    env = dict(os.environ, FABLE_ROOT=f"{W}/work/rsroot")
    led = {t: [t, "access", "plan", plan[t]["verdict"], plan[t]["reason"], plan[t]["old"], plan[t]["new"]] for t in want}
    def hold(t, st, w): led[t][2], led[t][3], led[t][4] = st, "HOLD", w
    ready = [t for t in want if plan[t]["verdict"] == "READY"]
    # selves (one access504 run, every READY self)
    if os.path.exists(f"{G}/acc"): subprocess.run(["python3", CLEAN, W, f"{G}/acc"], capture_output=True)
    if os.path.exists(f"{G}/accp"): subprocess.run(["python3", CLEAN, W, f"{G}/accp"], capture_output=True)
    with open(f"{G}/access.log", "w") as lf:
        subprocess.run(["python3", "-u", f"{T}/access507.py", f"{G}/acc", "--wide", "--virtual", "--slot-own", "--virt-inherit", "--multi-scope", "--ret", "--one-set", "--any-binder", "--only", ",".join(ready),
                        "--max", "500", "--gen-only"], cwd=f"{W}/work/rsroot", env=env, stdout=lf, stderr=subprocess.STDOUT)
    ar = {r["address"]: r for r in tsv(f"{G}/acc/RESULTS.tsv")}
    gen = {}
    for t in ready:
        r = ar.get(t)
        if not r or r["verdict"] != "GEN": hold(t, "gen", "access504 self: " + ((r or {}).get("reason") or "not a --wide candidate")[:160]); continue
        if r["new"] != plan[t]["new"]: hold(t, "gen", "access504 generated another spelling " + r["new"][:80]); continue
        gen[t] = (t, "self", r["old"], r["new"], f"{G}/acc/rows/{t}.cpp")
    # callers (one access504 --pairs run; a caller of two targets in one run waits for a later wave, unit_fix rule)
    pairs, used = [], {}
    for t in ready:
        if led[t][3] != "READY": continue
        for c in [x for x in plan[t]["callers"].split(",") if x]:
            if c in used and used[c] != t: hold(t, "unit", f"caller {c} is also {used[c]}'s caller (next wave)"); break
            used.setdefault(c, t); pairs.append((c, plan[t]["new"], plan[t]["old"], t))
    pairs = [p for p in pairs if led[p[3]][3] == "READY"]
    SPLIT = re.compile(r'^(\?[^@?]+@((?:[^@]+@)*?)@)([A-Z])(.*)$'); FLIP = {"Q": "U", "I": "M", "A": "E"}; DOUBLE = {}
    SELF = {}
    for l in open(f"{R}/rebuild/oracles/self_symbols.tsv").read().splitlines()[1:]:
        f_ = l.split("\t")
        if len(f_) > 1: SELF[f_[0]] = f_[1]
    PDB2 = [{l.rstrip("\r\n").split("\t")[1] for l in open(f"{R}/ghidra_out/{n}", encoding="utf-8", errors="replace") if "\t" in l} for n in ("egor_pdb_names.tsv", "fablewin_pdb_names.tsv")]
    for c_ in list(SELF):   # the row's own full Leaf (a landed respell since the measurement) wins over self_symbols.tsv
        pass
    def own_self(c_):
        src_ = ent.get(c_, {}).get("Source", "")
        m_ = re.search(r'^//\s*Leaf:\s*(\S+)', open(f"{R}/rebuild/src/compiled/{src_}", encoding="utf-8", errors="replace").read(), re.M) if src_ else None
        return m_.group(1) if m_ and re.match(r'^\?[^@?]+@(?:[^@]+@)*@[A-Z]', m_.group(1)) else SELF.get(c_, "")
    open(f"{G}/pairs.tsv", "w").write("caller\tP\tW\tT\n" + "".join("\t".join(p) + "\n" for p in pairs))
    if pairs:
        with open(f"{G}/access_pairs.log", "w") as lf:
            subprocess.run(["python3", "-u", f"{T}/access507.py", f"{G}/accp", "--pairs", f"{G}/pairs.tsv", "--virtual", "--virt-inherit", "--multi-scope", "--qual-virtual", "--max", "500", "--gen-only"],
                           cwd=f"{W}/work/rsroot", env=env, stdout=lf, stderr=subprocess.STDOUT)
    pr = {r["address"]: r for r in tsv(f"{G}/accp/RESULTS.tsv")}
    for c, P, Wd, t in pairs:
        r = pr.get(c)
        if not r or r["verdict"] != "GEN": hold(t, "gen", f"access504 --pairs caller {c}: " + ((r or {}).get("reason") or "not generated")[:140]); continue
        gen[c] = (t, "caller", Wd, P, f"{G}/accp/rows/{c}.cpp")
        # NF507: a caller whose own self is the same member of a derived class, non-virtual at HEAD: the base edit makes it an override
        sc = own_self(c); ms_, mp_ = SPLIT.match(sc), SPLIT.match(P)
        if ms_ and mp_ and sc.split("@")[0] == P.split("@")[0] and ms_.group(3) in FLIP:
            ns_ = ms_.group(1) + FLIP[ms_.group(3)] + ms_.group(4)
            if ns_ in PDB2[0] and ns_ in PDB2[1]:
                txt = open(f"{G}/accp/rows/{c}.cpp").read()
                txt = re.sub(r'^//\s*Leaf:.*$', "// Leaf: " + ns_, txt, count=1, flags=re.M) if re.search(r'^//\s*Leaf:', txt, re.M) else "// Leaf: " + ns_ + "\n" + txt
                open(f"{G}/accp/rows/{c}.cpp", "w").write(txt); DOUBLE[c] = (sc, ns_)
            else: hold(t, "gen", f"caller {c}: its own self {sc} flips with the base edit and {ns_} is not in both PDB sets")
    # clang precheck of the generated rows (a FAIL holds the unit)
    pl = f"{G}/pre_gen.log"
    if os.path.exists(pl): os.replace(pl, pl + ".old")
    files = [v[4] for v in gen.values() if os.path.exists(v[4])]
    if files: subprocess.run(["bash", f"{T}/pre481.sh", pl] + files, env=dict(os.environ))
    pst = {}
    for l in (open(pl) if os.path.exists(pl) else []):
        q = l.rstrip("\n").split(" ", 2)
        if len(q) > 1: pst[q[1]] = (q[0], q[2] if len(q) > 2 else "")
    for a, v in gen.items():
        s_ = pst.get(v[4], ("MISSING", ""))
        if s_[0] not in ("PASS", "TOOLCHAIN_ONLY"): hold(v[0], "gen", f"clang precheck of the generated {v[1]} {a}: {s_[1][:140]}")
    # batch
    if os.path.exists(B): subprocess.run(["python3", CLEAN, W, B], capture_output=True)
    for d in ("rows", "orig/rows", "orig/tests", "tests", "evidence", "head"): os.makedirs(f"{B}/{d}", exist_ok=True)
    rows, ren, sren, un, adds = [], [], [], [], []
    for a, (u, role, old, new, f) in sorted(gen.items()):
        if led[u][3] != "READY": continue
        shutil.copy(f, f"{B}/rows/{a}.cpp"); shutil.copy(f"{R}/rebuild/src/compiled/{ent[a]['Source']}", f"{B}/orig/rows/{a}.cpp")
        if ent[a].get("TestSource") and os.path.exists(f"{R}/rebuild/tests/{ent[a]['TestSource']}"):
            shutil.copy(f"{R}/rebuild/tests/{ent[a]['TestSource']}", f"{B}/orig/tests/{a}_test.cpp")
        rows.append(a); ren.append((a, old, new, u)); un.append((a, u))
        if role == "self": sren.append((a, old, new))
        if role == "caller" and a in DOUBLE: ren.append((a, DOUBLE[a][0], DOUBLE[a][1], u)); sren.append((a, DOUBLE[a][0], DOUBLE[a][1]))
        if role == "caller" and a in plan[u]["hidden"].split(","):
            adds.append(f"add\t{new}\t{u}\t{a}\tNF505 {b}: hidden binder {a} (compiled census; no table line on the old spelling) now binds the PDB spelling of {u}")
        led[u][2] = "batch"
    # a unit whose caller has no generated row is incomplete: drop it from the batch entirely
    for t in ready:
        if led[t][3] == "READY" and t not in [x[0] for x in sren]: hold(t, "gen", "self not generated")
    keep = {u for u in led if led[u][3] == "READY"}
    rows = [a for a in rows if dict(un)[a] in keep]
    open(f"{B}/rows.txt", "w").write("".join(a + "\n" for a in rows))
    open(f"{B}/renames.tsv", "w").write("".join("\t".join(x) + "\n" for x in ren if x[3] in keep))
    open(f"{B}/selfren.tsv", "w").write("".join("\t".join(x) + "\n" for x in sren if dict(un).get(x[0], x[0]) in keep))
    open(f"{B}/UNITS.tsv_in", "w").write("".join("\t".join(x) + "\n" for x in un if x[1] in keep))
    open(f"{B}/HIDDEN_ADDS.tsv", "w").write("".join(l + "\n" for l in adds if l.split("\t")[2] in keep))
    with open(f"{W}/work/refscan_{b}_syms.txt", "w") as o:
        for a, old, new in sren:
            if dict(un).get(a, a) in keep: o.write(old + "\t" + ",".join(x for x, uu in un if uu == dict(un).get(a, a)) + "\n" + new + "\n")
    open(f"{B}/route.txt", "w").write("NF507 Q -> U caller wave (F506-1): the self and each base-qualified caller (access507 --qual-virtual) as one unit; NF506 virtual letters (R504-1, R484-1): gen499's access route, the self in its own local model (access505 --wide --any-binder --slot-own --virt-inherit --multi-scope) and every "
                                      "compiled-census caller's local-model declaration (access505 --pairs, gen499 t1gen's edit) as one unit; no hand edits")
    with open(f"{G}/LEDGER.tsv", "w") as o:
        o.write("target\troute\tstage\tverdict\treason\told\tnew\n" + "".join("\t".join(led[t]) + "\n" for t in sorted(led)))
    print("gen", b, "rows", len(rows), "units", len(keep), collections.Counter(v[2] + ":" + v[3] for v in led.values()))
