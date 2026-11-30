#!/usr/bin/env python3
"""gen502.py (NF502): gen499 + route scope / alloc_ns (tools/scope502.py, R499-5); PRE502 = work/pre_scope/PRESCREEN.tsv.
gen499.py: the NF499 split_fixable generator. One stream-E `member_rename` target list in, one land_scripted run directory out
(batches/<b>/), no hand step. It EXTENDS unit_fix.py (the unit rule: the self and every landed caller of its old spelling move together or
not at all; RESULTS / UNITS / TABLE_CHANGES for land_scripted) from one route (access_fix) to three, and replaces its text-plus-HEAD-compile
caller scan with the compiled census (ref_scan491, with the old spelling's table witnesses compiled too). retype_landed.py was not
extended: it ports local structs onto engine headers (a different edit) and writes rebuild/backlog/retype_log.tsv in the repo.

usage (from the agent folder, `export S; source $S/wine/env.sh` first; every phase is one call, a heavy phase is launched with nohup and
checked with kill -0 in a later call):
  python3 tools/gen499.py prep   <b> <targets.txt>   pre-screen slice -> work/g_<b>/ (LEDGER.tsv, census symbol list, route inputs)
  nohup python3 tools/gen499.py census <b> &         compiled census of every old spelling + its table witnesses (no locks; timeout 900 each)
  python3 tools/gen499.py gen    <b>                 units from the census; sr491 / flatten499 / access499 generate (no compile); clang
                                                     precheck of the generated rows; batches/<b>/ in mkb491 form (rows, orig, tests, renames)
  python3 tools/gen499.py lock   <b>                 lock.sh NF500 each batch row FIRST, then precheck HEAD + new + tests (lockpre491)
  nohup python3 tools/gen499.py gates <b> &          chain491: vland HEAD / new, r449d strict, objgate, post census + name_gate + pk / link /
                                                     xrcheck, new-name census (one heavy job at a time; timeout 900 on every vland)
  python3 tools/gen499.py finish <b>                 GATES.tsv (per row, per gate), finalize491 (ACCEPT / HOLD, RESULTS, SELF_SYMBOLS, UNITS,
                                                     head/payload.json), TABLE_CHANGES (replace / rewitness / delete from the live table),
                                                     LEDGER verdicts, run-dir lint
  nohup python3 tools/gen499.py track <b...> &       tracker dry run (trackdry489 with ns499.py, git-free): 0 new splits per address
Routes: access (access499 --gen-only: access / const / virtual / simple return in the row's local model), sr491 (ptr2ref / ptr2cref / cv /
integer positions; tests through the locator as role `test`), flatten (flatten499 gen --id-basis pdb2). Pre-screen holds stay in LEDGER.tsv
with their reason (prescreen499.py). Never writes in the repo; HEAD sources come from the working tree when each phase runs."""
import os, re, sys, csv, json, glob, shutil, subprocess, collections
A = sys.argv; S = os.environ["S"]; R = "/home/user/FableDecomp"
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); T = W + "/tools"
phase, b = A[1], A[2]; G = f"{W}/work/g_{b}"; B = f"{W}/batches/{b}"; LT = "tools/decomp_pipeline/linux_lane/lane_tools"
CLEAN = f"{R}/{LT}/naming_batch/clean.py"
PRE = os.environ.get("PRE502", f"{W}/work/pre_scope/PRESCREEN.tsv")
def tsv(p): return list(csv.DictReader(open(p), delimiter="\t")) if os.path.exists(p) else []
def sh(cmd, log, cwd=W, env=None):
    with open(log, "a") as lf:
        return subprocess.run(cmd, cwd=cwd, stdout=lf, stderr=subprocess.STDOUT, env=env or dict(os.environ)).returncode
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
def ledger_write(L):
    open(f"{G}/LEDGER.tsv", "w").write("target\troute\tstage\tverdict\treason\told\tnew\n" +
                                       "".join("\t".join(L[t]) + "\n" for t in sorted(L)))
def ledger():
    return {r["target"]: [r["target"], r["route"], r["stage"], r["verdict"], r["reason"], r["old"], r["new"]] for r in tsv(f"{G}/LEDGER.tsv")}

if phase == "prep":
    os.makedirs(G, exist_ok=True)
    want = set(open(A[3]).read().split())
    pre = {r["target"]: r for r in tsv(PRE)}
    L = {}
    for t in sorted(want):
        r = pre[t]
        L[t] = [t, r["route"] or "-", "prescreen", "READY" if r["verdict"] == "READY" else "HOLD", (r["verdict"] + ": " + r["reason"]) if r["verdict"] != "READY" else "",
                r["old"], r["new"]]
    ledger_write(L)
    ready = [pre[t] for t in sorted(want) if pre[t]["verdict"] == "READY"]
    rb = table(); also = set()
    with open(f"{W}/work/refscan_{b}pre_syms.txt", "w") as o:
        for r in ready:
            o.write(r["old"] + "\n")
            also |= {w for tg, w in rb.get(r["old"], [])}
    open(f"{G}/also.txt", "w").write(",".join(sorted(also)))
    # route inputs
    rk = [r for r in tsv(os.environ.get("RANK499", f"{W}/work/pre_E/rank/rows.tsv")) if r["address"] in {x["target"] for x in ready if x["route"] == "sr491"}]
    if rk:
        with open(f"{G}/rank_rows.tsv", "w") as o:
            w = csv.DictWriter(o, fieldnames=list(rk[0].keys()), delimiter="\t"); w.writeheader(); [w.writerow(x) for x in rk]
        # R491-1: does a shared header declare the OLD self spelling? (hdrdecl491s: headers parsed through a stub TU, opt-in headers through
        # their landed includers); HEADER / UNKNOWN_* rows are held by pick491 -> mkspec (a header edit is HP4's lane)
        os.makedirs(f"{G}/hdr", exist_ok=True)
        subprocess.run(["timeout", "900", "python3", f"{T}/hdrdecl491s.py", f"{G}/rank_rows.tsv", f"{G}/hdr/hdr.tsv"], capture_output=True, text=True, cwd=W)
        subprocess.run(["python3", f"{T}/pick491.py", f"{G}/rank_rows.tsv", f"{G}/hdr/hdr.tsv", f"{G}/cand_sr.tsv", ".*"], capture_output=True, text=True)
    open(f"{G}/ENTRIES_flat.tsv", "w").write("target\tself_leaf\trtti_pdb_spelling\n" + "".join(f"{r['target']}\t{r['old']}\t{r['new']}\n" for r in ready if r["route"] == "flatten"))
    open(f"{G}/access.txt", "w").write(",".join(r["target"] for r in ready if r["route"] == "access"))
    print("prep", b, "targets", len(want), "ready", len(ready), collections.Counter(r["route"] for r in ready), "also", len(also))

elif phase == "census":
    also = open(f"{G}/also.txt").read().strip()
    env = dict(os.environ)
    args = ["bash", f"{T}/census489.sh", b + "pre", "300"] + (["--also", also] if also else [])
    sh(args, f"{G}/census.log", env=env)
    open(f"{G}/census.done", "w").write("done\n")

elif phase == "gen":
    ent = cat(); rb = table(); L = ledger()
    pre = {r["target"]: r for r in tsv(PRE)}
    for t in L:                                   # a rerun starts again from the pre-screen verdicts
        if L[t][2] != "prescreen": L[t][1], L[t][2], L[t][3], L[t][4] = pre[t]["route"] or "-", "prescreen", "READY", ""
    REFS = f"{W}/work/rs_{b}pre/REFS.tsv"
    if "--no-census" in A:      # projection: every old spelling referenced by its self only (the census is measured in real batches)
        REFS = f"{G}/REFS_proj.tsv"
        open(REFS, "w").write("symbol\tstatus\taddresses\tlocked_not_compiled\n" + "".join(f"{L[t][5]}\tREFS\t{t}\t\n" for t in L if L[t][3] == "READY"))
    refs = {r["symbol"]: r for r in tsv(REFS)}
    def hold(t, stage, why): L[t][2], L[t][3], L[t][4] = stage, "HOLD", why
    gen_rows = {}   # address -> (unit, role, old, new, source text, route)
    units = {}
    # --- census-driven unit check common to every route (unit_fix step 2, compiled): the callers of the old spelling
    ready = [t for t in L if L[t][3] == "READY"]
    callers = {}
    for t in ready:
        old = L[t][5]; r = refs.get(old)
        if "--no-census" in A: callers[t] = []; continue     # projection only (no batch is written): census not measured
        if not r: hold(t, "census", "no census line for the old spelling"); continue
        if r["status"] not in ("REFS", "NONE"): hold(t, "census", f"census {r['status']}"); continue
        if r.get("locked_not_compiled"): hold(t, "census", "census row locked, not compiled: " + r["locked_not_compiled"]); continue
        cs = [x for x in (r["addresses"].split(",") if r["addresses"] else []) if x and x != t]
        wit = [w for tg, w in rb.get(old, []) if w != t and w not in cs]
        if wit: hold(t, "census", "table witness of the old spelling not among the census hits: " + ",".join(wit[:3])); continue
        callers[t] = cs
    # --- NF502 route scope / alloc_ns (R499-5: the namespace or outer class from the PDB spelling, tools/scope502.py); every landed
    # caller of the old spelling (compiled census) gets the same wrap of its own local model (role caller)
    scp = [t for t in callers if L[t][1] in ("scope", "alloc_ns") and L[t][3] == "READY"]
    if scp:
        open(f"{G}/ENTRIES_scope.tsv", "w").write("target\told\tnew\troute\n" + "".join(f"{t}\t{L[t][5]}\t{L[t][6]}\t{'alloc' if L[t][1] == 'alloc_ns' else 'scope'}\n" for t in scp))
        open(f"{G}/CALLERS_scope.tsv", "w").write("caller\told\tnew\tunit\n" + "".join(f"{c}\t{L[t][5]}\t{L[t][6]}\t{t}\n" for t in scp for c in callers[t]))
        if os.path.exists(f"{G}/scope"): subprocess.run(["python3", CLEAN, W, f"{G}/scope"], capture_output=True)
        p = subprocess.run(["python3", f"{T}/scope505.py", f"{G}/scope", f"{G}/ENTRIES_scope.tsv", "--callers", f"{G}/CALLERS_scope.tsv"], capture_output=True, text=True)
        open(f"{G}/scope.log", "w").write(p.stdout + p.stderr)
        gl = list(tsv(f"{G}/scope/GEN.tsv"))
        for g in gl:
            if g["verdict"] != "GEN": hold(g["unit"], "gen", f"scope502 {g['role']} {g['address']}: {g['reason']}"[:200])
        for g in gl:
            if g["verdict"] == "GEN" and L[g["unit"]][3] == "READY":
                u = g["unit"]
                gen_rows[g["address"]] = (u, g["role"], L[u][5], L[u][6], f"{G}/scope/rows/{g['address']}.cpp", L[u][1])
    # --- route sr491 (mkspec491 in mixed mode: per position ptr2ref / ptr2cref / cv / int)
    sr = [t for t in callers if L[t][1] == "sr491"]
    if sr:
        cand = [c for c in tsv(f"{G}/cand_sr.tsv") if c["address"] in sr]
        miss = set(sr) - {c["address"] for c in cand}
        for t in miss: hold(t, "gen", "sr491: pick491 dropped the row (self_symbols moved / not TYPES_ONLY)")
        with open(f"{G}/cand_sr2.tsv", "w") as o:
            o.write("address\tn_diff\tpositions\tdiffs\told\tnew\told_table_lines\tid_sources\tflags\tsource\n")
            for c in cand: o.write("\t".join(c[k] for k in ("address", "n_diff", "positions", "diffs", "old", "new", "old_table_lines", "id_sources", "flags", "source")) + "\n")
        p = subprocess.run(["python3", f"{T}/mkspec499.py", f"{G}/cand_sr2.tsv", REFS, "mixed", f"{G}/spec.tsv", f"{G}/units_sr.tsv"],
                           capture_output=True, text=True); open(f"{G}/mkspec.log", "w").write(p.stdout + p.stderr)
        for u in tsv(f"{G}/units_sr.tsv"):
            if u["verdict"] != "TAKE": hold(u["unit"], "unit", "sr491 unit: " + u["reason"])
        # tests of every unit row through the locator as role `test` (NF491 lesson: tests are not always standalone)
        spec = [l.split("\t") for l in open(f"{G}/spec.tsv").read().splitlines() if l]
        extra = []
        for s_ in spec:
            if s_[2] in ("self", "caller") and ent.get(s_[1], {}).get("TestSource"):
                tp = f"{R}/rebuild/tests/{ent[s_[1]]['TestSource']}"
                if os.path.exists(tp) and re.search(r"\b" + re.escape(re.match(r"^\?\??([^@]+)@", s_[3]).group(1)) + r"\b", open(tp, encoding="utf-8", errors="replace").read()):
                    extra.append(s_[:2] + ["test"] + s_[3:8] + [tp])
        # sr491 writes rows/<addr>.cpp for every role, so the tests run in their own pass (G/srt) or they overwrite the rows
        open(f"{G}/spec_all.tsv", "w").write("".join("\t".join(x) + "\n" for x in spec))
        open(f"{G}/spec_test.tsv", "w").write("".join("\t".join(x) + "\n" for x in extra))
        if spec:
            p = subprocess.run(["python3", f"{T}/sr491.py", f"{G}/sr", f"{G}/spec_all.tsv"], capture_output=True, text=True)
            open(f"{G}/sr491.log", "w").write(p.stdout + p.stderr)
        if extra:
            p = subprocess.run(["python3", f"{T}/sr491.py", f"{G}/srt", f"{G}/spec_test.tsv"], capture_output=True, text=True)
            open(f"{G}/sr491_test.log", "w").write(p.stdout + p.stderr)
        res = {}
        for r in tsv(f"{G}/sr/RESIDUE.tsv"): res.setdefault(r.get("unit") or r.get("address"), []).append(r.get("reason", "") or str(r))
        for s_ in spec:
            u, a, role = s_[0], s_[1], s_[2]
            if L[u][3] != "READY": continue
            f = f"{G}/sr/rows/{a}.cpp"
            if not os.path.exists(f): hold(u, "gen", f"sr491 declined {role} {a}: " + "; ".join(res.get(u, ["no row generated"]))[:200]); continue
            gen_rows[a] = (u, role, s_[3], s_[4], f, "sr491")
        for x in extra:
            f = f"{G}/srt/rows/{x[1]}.cpp"
            if os.path.exists(f): gen_rows[x[1] + "_test"] = (x[0], "test", x[3], x[4], f, "sr491")
            elif L[x[0]][3] == "READY": hold(x[0], "gen", f"sr491 could not retype the landed test of {x[1]} that names the member")
    # --- route flatten (flatten499 gen: its own census of Class_Method text callers; a unit with callers is a SKIP)
    fl = [t for t in callers if L[t][1] == "flatten" and L[t][3] == "READY"]
    for t in fl:
        if callers[t]: hold(t, "unit", "flatten: landed callers of the old spelling " + ",".join(callers[t][:3]) + " (flatten499 has no caller edit)")
    fl = [t for t in fl if L[t][3] == "READY"]
    # sub-route alloc (the generated factory family X_Alloc -> static X::Alloc(CThing&) returning CTCBase*): alloc499
    al = [t for t in fl if L[t][6].startswith("?Alloc@") and re.match(r"^\?\w+_Alloc@@YI", L[t][5])]
    fl = [t for t in fl if t not in al]
    if al:
        open(f"{G}/ENTRIES_alloc.tsv", "w").write("target\tself_leaf\trtti_pdb_spelling\n" + "".join(f"{t}\t{L[t][5]}\t{L[t][6]}\n" for t in al))
        p = subprocess.run(["python3", f"{T}/" + os.environ.get("ALLOC_TOOL", "alloc499.py"), f"{G}/alloc", f"{G}/ENTRIES_alloc.tsv"], capture_output=True, text=True)
        open(f"{G}/alloc.log", "w").write(p.stdout + p.stderr)
        gl = {r["address"]: r for r in tsv(f"{G}/alloc/GEN.tsv")}
        for t in al:
            g = gl.get(t); L[t][1] = "alloc"
            if not g or g["verdict"] != "GEN": hold(t, "gen", ((g or {}).get("reason", "alloc499: not generated"))[:200]); continue
            gen_rows[t] = (t, "self", L[t][5], L[t][6], f"{G}/alloc/rows/{t}.cpp", "alloc")
    if fl:
        env = dict(os.environ, FABLE_ROOT=f"{W}/work/rsroot", A=W)
        sh(["python3", "-u", f"{T}/flatten499.py", "gen", f"{G}/flat", "--entries", f"{G}/ENTRIES_flat.tsv", "--only", ",".join(fl),
            "--agent", "NF512", "--id-basis", "pdb2", "--jobs", "2"], f"{G}/flatten.log", cwd=f"{W}/work/rsroot", env=env)
        gl = {r["address"]: r for r in tsv(f"{G}/flat/GEN.tsv")}
        for t in fl:
            g = gl.get(t)
            if not g or g["verdict"] != "GEN": hold(t, "gen", "flatten499: " + ((g or {}).get("reason", "not generated"))[:200]); continue
            gen_rows[t] = (t, "self", L[t][5], g.get("new") or L[t][6], f"{G}/flat/gen/{t}.cpp", "flatten")
    # --- route access (access499 --gen-only; units with callers need access_fix --pairs: generator gap, held)
    ac = [t for t in callers if L[t][1] == "access" and L[t][3] == "READY"]
    for t in ac:
        if callers[t]: hold(t, "unit", "access: landed callers of the old spelling " + ",".join(callers[t][:3]) + " (caller edit not wired)")
    ac = [t for t in ac if L[t][3] == "READY"]
    if ac:
        env = dict(os.environ, FABLE_ROOT=f"{W}/work/rsroot")
        sh(["python3", "-u", f"{T}/access499.py", f"{G}/acc", "--wide", "--virtual", "--ret", "--one-set", "--only", ",".join(ac), "--max", "500", "--gen-only"],
           f"{G}/access.log", cwd=f"{W}/work/rsroot", env=env)
        ar = {r["address"]: r for r in tsv(f"{G}/acc/RESULTS.tsv")}
        for t in ac:
            r = ar.get(t)
            if not r or r["verdict"] != "GEN": hold(t, "gen", "access499: " + ((r or {}).get("reason") or "not a --wide candidate (no single near PDB symbol / identity)")[:200]); continue
            if r["new"] != L[t][6]: hold(t, "gen", f"access499 generated another spelling {r['new'][:80]}"); continue
            gen_rows[t] = (t, "self", r["old"], r["new"], f"{G}/acc/rows/{t}.cpp", "access")
    # --- clang precheck of every generated row (a FAIL holds its unit)
    pl = f"{G}/pre_gen.log"
    if os.path.exists(pl): os.replace(pl, pl + ".old")
    files = [v[4] for v in gen_rows.values()]
    if files: subprocess.run(["bash", f"{T}/pre481.sh", pl] + files, env=dict(os.environ))
    pst = {}
    if os.path.exists(pl):
        for l in open(pl):
            q = l.rstrip("\n").split(" ", 2)
            if len(q) > 1: pst[q[1]] = (q[0], q[2].strip() if len(q) > 2 else "")
    for a, v in list(gen_rows.items()):
        s_ = pst.get(v[4], ("MISSING", ""))
        if s_[0] not in ("PASS", "TOOLCHAIN_ONLY"): hold(v[0], "gen", f"clang precheck of the generated {v[1]} {a[:8]}: {s_[1][:160]}")
    if "--no-census" in A:
        ledger_write(L); print("projection", b, collections.Counter(v[3] + ":" + v[2] + ":" + v[1] for v in L.values())); sys.exit(0)
    # --- batch dir (mkb491 form) from the units still READY
    if os.path.exists(B): subprocess.run(["python3", CLEAN, W, B], capture_output=True)
    for d in ("rows", "orig/rows", "orig/tests", "tests", "evidence", "head"): os.makedirs(f"{B}/{d}", exist_ok=True)
    rows, ren, sren, un, route = [], [], [], [], collections.Counter()
    for a, (u, role, old, new, f, rt) in sorted(gen_rows.items()):
        if L[u][3] != "READY": continue
        if role == "test":
            shutil.copy(f, f"{B}/tests/{a[:8]}_test.cpp"); continue
        shutil.copy(f, f"{B}/rows/{a}.cpp"); shutil.copy(f"{R}/rebuild/src/compiled/{ent[a]['Source']}", f"{B}/orig/rows/{a}.cpp")
        if ent[a].get("TestSource") and os.path.exists(f"{R}/rebuild/tests/{ent[a]['TestSource']}"):
            shutil.copy(f"{R}/rebuild/tests/{ent[a]['TestSource']}", f"{B}/orig/tests/{a}_test.cpp")
        if a not in rows: rows.append(a)
        ren.append((a, old, new, u)); un.append((a, u)); route[rt] += 1
        if role == "self": sren.append((a, old, new))
        L[u][2], L[u][3] = "batch", "READY"
    open(f"{B}/rows.txt", "w").write("".join(a + "\n" for a in rows))
    # the post census (gchain489): every old spelling with its unit's rows left out (must be NONE), every new spelling in full
    with open(f"{W}/work/refscan_{b}_syms.txt", "w") as o:
        for a, old, new, u in dict.fromkeys(ren):
            if a == u: o.write(old + "\t" + ",".join(sorted({x for x, uu in un if uu == u})) + "\n" + new + "\n")
    open(f"{B}/renames.tsv", "w").write("".join("\t".join(x) + "\n" for x in dict.fromkeys(ren)))
    open(f"{B}/selfren.tsv", "w").write("".join("\t".join(x) + "\n" for x in dict.fromkeys(sren)))
    open(f"{B}/UNITS.tsv_in", "w").write("".join("\t".join(x) + "\n" for x in dict.fromkeys(un)))
    open(f"{B}/route.txt", "w").write("NF502 scope route (R499-5, gen502 = gen499 + tools/scope502.py): the self's local model moves into the namespace / outer class "
                                      "its PDB spelling names (and takes the PDB access letter); every landed caller of the old spelling (compiled census) moves with it (unit rule)")
    ledger_write(L)
    print("gen", b, "rows", len(rows), "units", len({u for _, u in un}), dict(route), "tests", len(os.listdir(f"{B}/tests")),
          collections.Counter(v[3] + ":" + v[2] for v in L.values()))

elif phase == "t1gen":
    # T1 wave, access binders only (the shape this generator has a route for): each wrong caller's local-model declaration is edited so its
    # reference becomes the PDB spelling (access499 --pairs --gen-only = access_fix --pairs without the compile); the target's own row
    # already defines the PDB spelling. A unit = the target (not a batch row) + its wrong callers (binders: UNITS unit = the target).
    os.makedirs(G, exist_ok=True); ent = cat(); rec = json.load(open(f"{W}/work/st1/rec.json"))
    want = [l.split("\t") for l in open(A[3]).read().splitlines()[1:] if l]
    L = {}; pairs = []
    for r in want:
        t, fix, v, why, wc = r[1], r[3], r[4], r[5], r[6]
        rc = rec.get(t, {}); P = rc.get("pdb_spelling", "")
        sp = {}
        for part in rc.get("spellings", "").split(" || "):
            m = re.match(r"^(\S+) \(([^)]*)\)$", part.strip())
            if m: sp[m.group(1)] = m.group(2).split(",")
        if v != "ready": L[t] = [t, "t1_" + fix, "prescreen", "HOLD", why, "", P]; continue
        if fix != "access": L[t] = [t, "t1_" + fix, "prescreen", "HOLD", f"route: T1 {fix} is a caller retype / stand-in alias (gen481 / sr491 caller role), not wired here", "", P]; continue
        ws = [(s, a) for s, xs in sp.items() if s != P for a in xs if a != "self"]
        L[t] = [t, "t1_access", "prescreen", "READY", "", ",".join(sorted({s for s, a in ws})), P]
        for s, a in ws: pairs.append((a, P, s, t))
    # waves (unit_fix rule): one source changes once per run; a target whose caller is already another target's caller waits
    used = {}
    for a, P, s, t in pairs:
        if a in used and used[a] != t: L[t][2], L[t][3], L[t][4] = "unit", "HOLD", f"deferred to the next wave: caller {a} is also {used[a]}'s caller"
        else: used.setdefault(a, t)
    pairs = [x for x in pairs if L[x[3]][3] == "READY"]
    open(f"{G}/pairs.tsv", "w").write("caller\tP\tW\tT\n" + "".join("\t".join(x) + "\n" for x in pairs))
    env = dict(os.environ, FABLE_ROOT=f"{W}/work/rsroot")
    if pairs:
        sh(["python3", "-u", f"{T}/access499.py", f"{G}/acc", "--pairs", f"{G}/pairs.tsv", "--max", "500", "--gen-only"], f"{G}/access.log", cwd=f"{W}/work/rsroot", env=env)
    ar = {r["address"]: r for r in tsv(f"{G}/acc/RESULTS.tsv")}
    gen_ok = {}
    for a, P, s, t in pairs:
        r = ar.get(a)
        if not r or r["verdict"] != "GEN": L[t][3], L[t][2], L[t][4] = "HOLD", "gen", f"access499 --pairs {a}: " + ((r or {}).get("reason") or "not generated")[:160]
        else: gen_ok[a] = (t, s, P)
    if os.path.exists(B): subprocess.run(["python3", CLEAN, W, B], capture_output=True)
    for d in ("rows", "orig/rows", "orig/tests", "tests", "evidence", "head"): os.makedirs(f"{B}/{d}", exist_ok=True)
    rows, ren, un = [], [], []
    for a, (t, s, P) in sorted(gen_ok.items()):
        if L[t][3] != "READY": continue
        shutil.copy(f"{G}/acc/rows/{a}.cpp", f"{B}/rows/{a}.cpp"); shutil.copy(f"{R}/rebuild/src/compiled/{ent[a]['Source']}", f"{B}/orig/rows/{a}.cpp")
        if ent[a].get("TestSource") and os.path.exists(f"{R}/rebuild/tests/{ent[a]['TestSource']}"): shutil.copy(f"{R}/rebuild/tests/{ent[a]['TestSource']}", f"{B}/orig/tests/{a}_test.cpp")
        rows.append(a); ren.append((a, s, P, t)); un.append((a, t)); L[t][2] = "batch"
    open(f"{B}/rows.txt", "w").write("".join(a + "\n" for a in rows))
    open(f"{B}/renames.tsv", "w").write("".join("\t".join(x) + "\n" for x in ren))
    open(f"{B}/selfren.tsv", "w").write("")
    open(f"{B}/UNITS.tsv_in", "w").write("".join("\t".join(x) + "\n" for x in un))
    open(f"{B}/route.txt", "w").write("NF499 gen499 t1gen (T1 access binders): the caller's local-model declaration takes the PDB access / const so its reference is the target row's own PDB spelling (access_fix --pairs edit, gen only); proof by the gate chain")
    with open(f"{W}/work/refscan_{b}_syms.txt", "w") as o:
        for a, s, P, t in ren: o.write(s + "\t" + ",".join(x for x, ss, PP, tt in ren if ss == s) + "\n" + P + "\n")
    ledger_write(L); print("t1gen", b, "rows", len(rows), collections.Counter(v[3] + ":" + v[1] for v in L.values()))

elif phase == "lock":
    p = subprocess.run(["bash", f"{T}/lockpre491.sh", b], capture_output=True, text=True, cwd=W)
    # tests changed by the generator get their own precheck
    tl = glob.glob(f"{B}/tests/*_test.cpp") + glob.glob(f"{B}/orig/tests/*_test.cpp")   # landed tests compile in every grade too
    if tl: subprocess.run(["bash", f"{T}/pre481.sh", f"{W}/work/pre_{b}.log"] + tl)
    print(p.stdout, open(f"{W}/work/pre_{b}.log").read().count("FAIL"), "FAIL lines")

elif phase == "gates":
    sh(["bash", f"{T}/chain491.sh", b, "300"], f"{G}/gates.log")
    open(f"{G}/gates.done", "w").write("done\n")

elif phase == "finish":
    L = ledger(); rb = table()
    rows = open(f"{B}/rows_all.txt" if os.path.exists(f"{B}/rows_all.txt") else f"{B}/rows.txt").read().split()
    units = dict(l.split("\t") for l in open(f"{B}/UNITS.tsv_in").read().splitlines() if l)
    def grades(f):
        g = {}
        if os.path.exists(f):
            for l in open(f, errors="replace"):
                m = re.match(r"^([0-9a-f]{8})\s+(\S+)\s+(\S+)", l)
                if m and m.group(2) != "WARN": g.setdefault(m.group(1), (m.group(2), m.group(3)))
        return g
    vh, vn = grades(f"{W}/work/vland_{b}h.log"), grades(f"{W}/work/vland_{b}n.log")
    stg_h, stg_n = grades(f"{W}/work/strict_{b}h.log"), grades(f"{W}/work/strict_{b}n.log")
    og = {r[0]: r for r in (l.split("\t") for l in open(f"{B}/evidence/objgate_summary.tsv").read().splitlines()) if r} if os.path.exists(f"{B}/evidence/objgate_summary.tsv") else {}
    ng = {r[0]: r for r in (l.split("\t") for l in open(f"{B}/evidence/namegate_summary.tsv").read().splitlines()) if r} if os.path.exists(f"{B}/evidence/namegate_summary.tsv") else {}
    gate = {}
    for a in rows:
        h, n = vh.get(a, ("NOT_GRADED", "-")), vn.get(a, ("NOT_GRADED", "-"))
        g_v = "PASS" if h == n and n[0] in ("MATCH", "RELOCATION_MATCH") and n[1] == "PASS" else f"FAIL {h[0]}/{h[1]} -> {n[0]}/{n[1]}"
        sh_, sn_ = stg_h.get(a, ("-",))[0], stg_n.get(a, ("-",))[0]
        g_s = "PASS" if not (sh_ != "HEADER_POLICY" and sn_ == "HEADER_POLICY") and sn_ != "-" else f"FAIL {sh_} -> {sn_}"
        g_o = "PASS" if any("ALL_EQ" in x for x in og.get(a, [])) else "FAIL " + " ".join(og.get(a, ["", "missing"])[1:3])[:80]
        g_n = "PASS" if any("NO_WORSE" in x for x in ng.get(a, [])) else "FAIL " + " ".join(ng.get(a, ["", "missing"])[1:3])[:80]
        gate[a] = dict(vland=g_v, strict=g_s, objgate=g_o, namegate=g_n)
    # census verdicts (old spellings NONE outside the unit; new-name census clean)
    subprocess.run(["python3", f"{T}/" + os.environ.get("CENSUSV", "censusv491.py"), b], capture_output=True, text=True, cwd=W)
    cv = open(f"{B}/evidence/census_verdict.txt").read() if os.path.exists(f"{B}/evidence/census_verdict.txt") else ""
    nn = open(f"{B}/evidence/newname_census.txt").read() if os.path.exists(f"{B}/evidence/newname_census.txt") else ""
    for a in rows:
        rn = [x for x in (l.split("\t") for l in open(f"{B}/renames.tsv").read().splitlines() if l) if x[0] == a]
        olds, news = {x[1] for x in rn}, {x[2] for x in rn}
        bad = [l for l in cv.splitlines() if l.startswith("BAD") and ((l.split("\t")[1] in olds and "new spelling line" not in l) or
                                                                       (l.split("\t")[1] in news and "new spelling line" in l))]
        gate[a]["census"] = "PASS" if cv and not bad else ("FAIL " + (bad[0][:80] if bad else "no verdict"))
        badn = [l for l in nn.splitlines() if (l.startswith(a + "\t") and ("CONFLICT" in l or "UNREAD" in l)) or (l.startswith("INCLUDER") and l.split()[3] == a)]
        gate[a]["newname"] = "PASS" if nn and not badn else ("FAIL " + (badn[0][:80] if badn else "no new-name census"))
    with open(f"{B}/evidence/GATES.tsv", "w") as o:
        ks = ["vland", "strict", "objgate", "namegate", "census", "newname"]
        o.write("address\tunit\t" + "\t".join(ks) + "\n")
        for a in rows: o.write(a + "\t" + units.get(a, a) + "\t" + "\t".join(gate[a][k] for k in ks) + "\n")
    # the batch /FORCE link is one verdict for every row: when it fails, the rows that fail a per-row gate are taken out, the link is
    # rerun on the rest (relink491.sh, a later background call), and finish runs again
    lv = open(f"{B}/evidence/linkverdict.txt").read().split("\n")[0] if os.path.exists(f"{B}/evidence/linkverdict.txt") else ""
    okrows = [a for a in rows if all(v == "PASS" for v in gate[a].values())]
    if not lv.rstrip().endswith("PASS") and not os.path.exists(f"{B}/rows_all.txt"):
        shutil.copy(f"{B}/rows.txt", f"{B}/rows_all.txt"); open(f"{B}/rows.txt", "w").write("".join(a + "\n" for a in okrows))
        with open(f"{B}/evidence/GATES.tsv", "w") as o:
            ks = ["vland", "strict", "objgate", "namegate", "census", "newname"]
            o.write("address\tunit\t" + "\t".join(ks) + "\n")
            for a in rows: o.write(a + "\t" + units.get(a, a) + "\t" + "\t".join(gate[a][k] for k in ks) + "\n")
        print(f"link {lv[:120]}: rows.txt trimmed to {len(okrows)} of {len(rows)}; run `nohup bash tools/relink491.sh {b} &`, then finish again"); sys.exit(0)
    # holds that finalize491 does not read (census / new-name) go in through HOLDS.tsv
    with open(f"{B}/HOLDS.tsv", "w") as o:
        for a in rows:
            f_ = [k for k in ("census", "newname") if gate[a][k] != "PASS"]
            if f_: o.write(f"{a}\tNF499 {'; '.join(k + ' ' + gate[a][k] for k in f_)[:200]}\n")
    p = subprocess.run(["python3", f"{T}/finalize491.py", b], capture_output=True, text=True, cwd=W); open(f"{G}/finalize.log", "w").write(p.stdout + p.stderr)
    # TABLE_CHANGES from the live table: every line binding a landed self's OLD spelling at its target is replaced (old -> new) when its
    # witness is in the unit; a line binding the NEW spelling already at the target with the same witness makes the replace a duplicate,
    # so that old line is deleted instead (apply_table voids the whole step on one miss, GOTCHAS 2026-11-29). A line whose witness is a
    # unit row but that binds a spelling the unit's census proved gone is rewitnessed by the unit's self.
    acc = open(f"{B}/rows.txt").read().split()
    sren = [l.split("\t") for l in open(f"{B}/selfren.tsv").read().splitlines() if l]
    tc, htc = [], []
    for a, old, new in sren:
        if a not in acc: continue
        unit = {x for x, u in units.items() if u == a}
        newlines = {(tg, w) for tg, w in rb.get(new, [])}
        for tg, w in rb.get(old, []):
            if w in unit or w == a:
                if (tg, w) in newlines: tc.append(f"delete\t{old}\t{tg}\t{w}\tNF499 {b}: unit {a}; the table already binds the PDB spelling for this witness")
                else: tc.append(f"replace\t{old} -> {new}\t{tg}\t{w}\tNF499 {b}: self respell unit {a} (witness in the unit)")
            else:
                htc.append(f"replace\t{old} -> {new}\t{tg}\t{w}\tNF499 {b}: witness OUTSIDE the unit (should not happen: the census holds it)")
    for a, old, new, u in (l.split("\t") for l in open(f"{B}/renames.tsv").read().splitlines() if l):
        if a not in acc or a == u or a in {x[0] for x in sren}: continue
        for tg, w in rb.get(old, []):
            if w != a: continue
            if (tg, w) in {(x, y) for x, y in rb.get(new, [])}: tc.append(f"delete\t{old}\t{tg}\t{w}\tNF499 {b}: binder {a}; the table already binds the PDB spelling for this witness")
            else: tc.append(f"replace\t{old} -> {new}\t{tg}\t{w}\tNF499 {b}: binder {a} now references the PDB spelling of {u}")
    open(f"{B}/TABLE_CHANGES.tsv", "w").write("action\tsymbol\ttarget\twitness\tnote\n" + "".join(l + "\n" for l in tc))
    open(f"{B}/HAND_TABLE_CHANGES.tsv", "w").write("action\tsymbol\ttarget\twitness\tnote\n" + "".join(l + "\n" for l in htc))
    # ledger verdicts
    held = {}
    hp = f"{W}/batches/{b}_hold/RESULTS.tsv"
    for r in tsv(hp): held[r["address"]] = r.get("reason", "")
    for r in tsv(f"{B}/RESULTS.tsv"):
        u = units.get(r["address"], r["address"])
        if u in L and r["verdict"] == "ACCEPT" and L[u][3] == "READY": L[u][2], L[u][3], L[u][4] = "gates", "ACCEPT", ""
    for a, why in held.items():
        u = units.get(a, a)
        if u in L and L[u][3] != "ACCEPT": L[u][2], L[u][3], L[u][4] = "gates", "HOLD", ("gates: " + "; ".join(f"{k} {v}" for k, v in gate.get(a, {}).items() if v != "PASS") or why)[:240]
    for t in L:
        if L[t][2] == "batch" and L[t][3] == "READY": L[t][2], L[t][3], L[t][4] = "gates", "HOLD", "gates: " + "; ".join(f"{k} {v}" for k, v in gate.get(t, {}).items() if v != "PASS")[:240]
    ledger_write(L)
    shutil.copy(f"{G}/LEDGER.tsv", f"{B}/evidence/LEDGER.tsv")
    p = subprocess.run(["python3", f"{T}/lint499.py", B], capture_output=True, text=True); print(p.stdout.strip()[-600:])
    print("finish", b, collections.Counter(v[3] for v in L.values()), "table", len(tc), "hand", len(htc))

elif phase == "track":
    sh(["bash", f"{T}/trackdry489.sh"] + A[2:], f"{W}/work/track_{'_'.join(A[2:])}.log")
    open(f"{W}/work/track_{'_'.join(A[2:])}.done", "w").write("done\n")
