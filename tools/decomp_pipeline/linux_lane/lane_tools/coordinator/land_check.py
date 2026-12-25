#!/usr/bin/env python3
"""land_check.py (coordinator, 2026-11-30): the landing checks for one land_scripted run dir, as fixed stages. It stops at the first
failure and never fixes anything. Git, rulings and applying table lines stay with the coordinator.

usage (repo root, lane env sourced, S set; every grade runs under timeout 900, one heavy compile at a time):
  land_check.py pre  <run> --claim TAG --work DIR [--handback DIR]   (--handback: also screen the whole hand-back folder to be committed)
      1 screen   the run dir: oracle.tsv, .obj / .exe / .pdb / .lib / .dll, files over 400 KB, hex byte dumps (spaced or unspaced,
                 either case) in text files
      2 holds    every rows.txt address: T3_PORT_QUEUE columns 2 / 3, a live lock, the newest COORDINATION_CLAIMS line of an open claim
                 that names 0x<addr>; and the claim whose item starts with TAG must be done / released
      3 stale    orig/ against HEAD (rows/ -> rebuild/src/compiled/*_<addr>.cpp, *_test -> rebuild/tests/*_<addr>_test.cpp), and
                 head/payload.json against a fresh recheck.py payload, entry by entry, for the rows.txt addresses
      and grade the HEAD payload (vland) into DIR/headwd with pk_all on every HEAD object (pk_head_<addr>.tsv), for post
  land_check.py land <run> <batch> <tag> --work DIR [land_scripted options...]
      4 lander   land_scripted.py; fails on held > 0, recheck_failed > 0, or more multi-target lines after than before
  land_check.py post <run> <batch> --work DIR --base REC.json --expected EXPECTED_MOVES.tsv [--rewitness-extra a,b,...]
                     [--stages pk,tracker,rename,witness,linkorder] [--table FILE (witness: a reloc_bindings copy, for planted controls)]
                     [--head-work DIR (the pre run's --work: HEAD objects and pk_head_<addr>.tsv; default --work)]
      5 pk       pk_all --leaf=<new self> --tsv on every landed object: the `# leaf` line must name the self; every NEQ is listed and
                 fails the stage (leaf-referenced NEQ = hold, reach-only = debt only if HEAD has it too: the coordinator decides).
                 A gained copy (not in HEAD's object) that is not EQ fails when reachable (R524-1) or when it reads NEQ at a table
                 address (NF532-4: it could become another landed row's definer); a gained NOADDR copy is a note.
      5b rename  (RENAME_MAP.tsv: binder, target, old, new) per line: `old` undefined in the HEAD object and absent from the new one,
                 `new` undefined in the new object, `new` == the target's self_leaf in the fresh rec dump, and the two objects equal
                 (symbol names and every non-debug section's bytes + relocations) once the map is applied to HEAD's
      6 tracker  naming_status --dump-rec into DIR/trk; every status move against --base must be in EXPECTED_MOVES.tsv
                 (`address from to`, written BEFORE the run), and every expected move must happen
      7 witness  witness501s (slot reader) pre / one / derive / control on the landed rows (+ extras), compile-only, then
                 apply_table --dry on each derived add file; missing pairs are listed for the coordinator, not applied
Output: DIR/REPORT_<stage>.md (the README "coordinator's checks" lines) and DIR/UNEXPECTED.txt (what needs a ruling). Exit 0 = pass,
1 = a check failed (stop), 2 = usage."""
import os, re, sys, json, glob, subprocess, collections
from pathlib import Path

R = Path("/home/user/FableDecomp"); LT = "tools/decomp_pipeline/linux_lane/lane_tools"
C = f"{LT}/coordinator"; S = os.environ.get("S", "")
HEX_SPACED = re.compile(r"(?:\b[0-9a-fA-F]{2} ){15}[0-9a-fA-F]{2}\b")
HEX_RUN = re.compile(r"\b[0-9a-fA-F]{64,}\b")
BAD_EXT = {".obj", ".exe", ".pdb", ".lib", ".dll"}

def arg(name, default=None):
    a = sys.argv
    return a[a.index(name) + 1] if name in a else default

def addrs(run):
    return [l.strip().lower().replace("0x", "") for l in open(f"{run}/rows.txt") if l.strip()]

class Fail(Exception): pass

class Report:
    def __init__(self, work, stage):
        self.work = Path(work); self.work.mkdir(parents=True, exist_ok=True); self.stage = stage; self.lines = []; self.unexp = []
    def ok(self, s): self.lines.append("- " + s); print("OK  ", s)
    def bad(self, s, items=()):
        self.lines.append("- FAIL: " + s); print("FAIL", s)
        for i in list(items)[:40]: print("     ", i)
        self.unexp += [f"{self.stage}: {s}"] + [f"  {i}" for i in items]; raise Fail(s)
    def note(self, s): self.unexp.append(f"{self.stage}: {s}"); print("NOTE", s)
    def write(self):
        (self.work / f"REPORT_{self.stage}.md").write_text("\n".join(self.lines) + "\n")
        with open(self.work / "UNEXPECTED.txt", "a") as f:
            for u in self.unexp: f.write(u + "\n")

def sh(cmd, env=None, timeout=None):
    full = (["timeout", str(timeout)] if timeout else []) + cmd
    return subprocess.run(full, capture_output=True, text=True, env=env, cwd=R)

# ---------------------------------------------------------------- pre
def stage_screen(rep, run):
    hits = []
    for p in Path(run).rglob("*"):
        if not p.is_file(): continue
        rel = str(p.relative_to(run))
        if p.name.lower() == "oracle.tsv": hits.append(f"oracle.tsv {rel}")
        if p.suffix.lower() in BAD_EXT: hits.append(f"binary {rel}")
        if p.stat().st_size > 400_000: hits.append(f"size {p.stat().st_size} {rel}")
        if p.suffix.lower() in BAD_EXT: continue
        try: t = p.read_text(errors="strict")
        except (UnicodeDecodeError, OSError): hits.append(f"not text {rel}"); continue
        if HEX_SPACED.search(t): hits.append(f"spaced hex dump {rel}")
        if any(not re.fullmatch(r"[0-9a-f]{40}|[0-9a-f]{64}", m.group(0)) for m in HEX_RUN.finditer(t)): hits.append(f"hex run {rel}")
    if hits: rep.bad(f"screen: {len(hits)} finding(s)", hits)
    rep.ok(f"screen ({run}): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps")

def t3_mentions():
    q = [l.split("\t") for l in open(R / "rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv").read().splitlines()[1:]]
    m = collections.defaultdict(list)
    for r in q:
        if len(r) > 2:
            for x in {r[1].lower().replace("0x", "")} | {x.lower() for x in re.findall(r"0x([0-9a-fA-F]{8})", r[1] + " " + r[2])}:
                m[x].append(r[0])
    return m

def newest_claims():
    newest = {}
    for l in open(R / "rebuild/candidates/manual/COORDINATION_CLAIMS.tsv").read().splitlines():
        f = l.split("\t")
        if len(f) > 4: newest[(f[1], f[2])] = f
    return list(newest.values())

def stage_holds(rep, run, tag):
    A = addrs(run); t3 = t3_mentions(); out = []
    claims = newest_claims()
    mine = [f for f in claims if f[2].startswith(tag + " ")]
    if not mine: rep.bad(f"holds: no claim line starts with {tag!r}")
    openm = [f for f in mine if f[4] not in ("done", "released")]
    if openm: rep.bad(f"holds: claim {tag} is still {openm[0][4]} (set it to done first)")
    for a in A:
        if a in t3: out.append(f"{a} T3 {','.join(t3[a])}")
        o = Path(S) / "w22/nflocks" / a / "owner"
        if o.exists() and o.read_text().strip() != "released": out.append(f"{a} lock {o.read_text().strip()}")
        for f in claims:
            if f[4] not in ("done", "released") and re.search(r"0x" + a, f[2], re.I): out.append(f"{a} open claim {f[2][:60]}")
    if out: rep.bad(f"holds: {len(out)} row(s) would be held", out)
    rep.ok(f"holds: claim {tag} done; no T3 line, live lock or open claim names any of the {len(A)} rows")

_TRACKED = {}
def head_path(bn):
    """The one tracked file of a row (`<addr>`) or its test (`<addr>_test`); None = none or several. One `git ls-files` for all rows."""
    d = "rebuild/tests/" if bn.endswith("_test") else "rebuild/src/compiled/"
    if d not in _TRACKED:
        T = _TRACKED[d] = {}
        for p in sh(["git", "ls-files", f"{d}*.cpp"]).stdout.split("\n"):
            k = re.search(r"_([0-9a-fA-F]{8}(?:_test)?)\.cpp$", p)
            if k: T.setdefault(k[1], []).append(p)
    if re.fullmatch(r"[0-9a-fA-F]{8}(_test)?", bn): r = _TRACKED[d].get(bn, [])
    else: r = sh(["git", "ls-files", f"{d}*_{bn}.cpp"]).stdout.split()
    return r[0] if len(r) == 1 else None

def entries(p):
    d = json.load(open(p)); d = d.get("result", d)
    for v in d.values():
        if isinstance(v, list): return {str(x.get("address", "")).lower().replace("0x", ""): x for x in v if isinstance(x, dict)}
    return {}

def stage_results(rep, run):
    """RESULTS.tsv: one header, one line per rows.txt address, an ACCEPT line's new symbol non-empty (HP28 handed back a file with a
    second, shifted section; land_scripted keeps the last line per address and graded the wrong symbol)"""
    ls = [l.split("\t") for l in open(f"{run}/RESULTS.tsv").read().splitlines() if l.strip()]
    A = addrs(run); bad = []
    hdr = [i for i, x in enumerate(ls) if x[0] == "address"]
    if hdr != [0]: bad.append(f"{len(hdr)} header lines (at {hdr})")
    c = collections.Counter(x[0].lower() for x in ls[1:])
    bad += [f"{a}: {c[a]} lines" for a in A if c[a] != 1]
    bad += [f"{x[0]}: not in rows.txt" for x in ls[1:] if x[0].lower() not in A and x[0] != "address"]
    bad += [f"{x[0]}: ACCEPT with an empty new symbol" for x in ls[1:] if len(x) > 3 and x[1] == "ACCEPT" and not x[3].strip()]
    # an edited test must be in <run>/tests/: land_scripted ignores rows/<addr>_test.cpp and rechecks the HEAD test (NF526: LINK_FAIL)
    bad += [f"{a}: rows/{a}_test.cpp exists but tests/{a}_test.cpp does not (move it: the lander reads only tests/)" for a in A
            if Path(run, "rows", f"{a}_test.cpp").exists() and not Path(run, "tests", f"{a}_test.cpp").exists()]
    if bad: rep.bad(f"results: RESULTS.tsv malformed ({len(bad)} finding(s))", bad)
    rep.ok(f"results: RESULTS.tsv has one header and one line per row ({len(A)})")

def stage_stale(rep, run, work):
    bad = []; n = 0
    have = {f.stem for f in Path(run, "orig").rglob("*.cpp")}
    nocov = [a for a in addrs(run) if a not in have]
    if nocov: rep.bad(f"stale: {len(nocov)} rows.txt address(es) have no orig/<addr>.cpp", nocov)
    for f in sorted(Path(run, "orig").rglob("*.cpp")):
        bn = f.stem; hp = head_path(bn); n += 1
        if not hp: bad.append(f"{bn}: no unique HEAD path"); continue
        h = subprocess.run(["git", "show", f"HEAD:{hp}"], capture_output=True, cwd=R).stdout
        if h != f.read_bytes(): bad.append(f"{bn}: orig differs from HEAD {hp}")
    if bad: rep.bad(f"stale: {len(bad)} of {n} orig files", bad)
    A = addrs(run); hd = Path(work) / "head"; hd.mkdir(parents=True, exist_ok=True)
    r = sh(["python3", f"{LT}/recheck.py", str(hd)] + A, timeout=900)
    if r.returncode: rep.bad("stale: recheck.py failed", r.stderr.splitlines()[-5:])
    fresh, theirs = entries(hd / "payload.json"), entries(Path(run) / "head/payload.json")
    absent = [f"{a} (fresh {a in fresh}, hand-back {a in theirs})" for a in A if a not in fresh or a not in theirs]
    if absent: rep.bad(f"stale: {len(absent)} row(s) missing from a payload", absent)
    diff = [a for a in A if fresh[a] != theirs[a]]
    if diff: rep.bad(f"stale: head/payload.json differs from a fresh payload for {len(diff)} row(s)", diff)
    rep.ok(f"stale: orig/ equals HEAD ({n} files); head/payload.json equals a fresh payload for all {len(A)} rows")
    # HEAD's own objects: post compares every NEQ copy against them (RHP25-2) and the rename-only check reads them
    e = dict(os.environ, LANDVERIFY_WORK=str(Path(work) / "headwd"))
    r = sh(["python3", "-u", f"{LT}/vland.py", str(hd / "payload.json"), str(hd / "oracle.tsv"), "--recheck-landed"], env=e, timeout=900)
    (Path(work) / "head_vland.log").write_text(r.stdout + r.stderr)
    res = results(run) if Path(run, "RESULTS.tsv").exists() else {}; miss = []
    for a in A:
        o = glob.glob(f"{work}/headwd/**/{a}.obj", recursive=True)
        if not o: miss.append(a); continue
        lf = res[a][2] if a in res else ""
        cmd = ["python3", f"{LT}/pk_all/pk_all.py", o[0], a, "--tsv", "--merge-anon", "--fold-eg"] + ([f"--leaf={lf}"] if lf else [])
        (Path(work) / f"pk_head_{a}.tsv").write_text(sh(cmd, timeout=900).stdout)
    if miss: rep.bad(f"stale: no HEAD object for {len(miss)} row(s) (timed out? rerun alone)", miss)
    rep.ok(f"stale: HEAD graded into headwd/ and pk_all run on all {len(A)} HEAD objects (pk_head_<addr>.tsv)")

# ---------------------------------------------------------------- land
def table_lines(f):
    if not Path(f).exists(): return []
    return [l.split("\t") for l in open(f).read().splitlines()[1:] if l.strip()]

def stage_land(rep, run, batch, tag, extra):
    # land_scripted keeps only TABLE_CHANGES lines whose witness (column 4) is a landed row; any other line is dropped silently
    # (GOTCHAS 2026-11-30), so such a line must be in HAND_TABLE_CHANGES.tsv: refuse the run before landing
    rows = set(addrs(run)); tc = table_lines(f"{run}/TABLE_CHANGES.tsv")
    out = [f"{'\t'.join(x[:4])}" for x in tc if len(x) < 4 or x[3].lower().replace("0x", "") not in rows]
    if out: rep.bad(f"lander: {len(out)} TABLE_CHANGES line(s) witnessed outside the run would be dropped (move them to HAND_TABLE_CHANGES.tsv)", out)
    r = sh(["python3", "-u", f"{LT}/naming_batch/agent_tools/nf484/land_scripted.py", run, batch, tag] + extra, timeout=3600)
    (rep.work / f"land_{batch}.log").write_text(r.stdout + r.stderr)
    js = [l for l in r.stdout.splitlines() if l.startswith("{") and '"landed"' in l]
    if not js: rep.bad("lander: no summary line", r.stderr.splitlines()[-8:])
    s = json.loads(js[-1]); m = re.search(r"multi-target before (\d+) after (\d+)", r.stdout)
    if s["held"] or s["recheck_failed"]: rep.bad(f"lander: {s}", [l for l in r.stdout.splitlines() if "held" in l.lower()][:20])
    if m and int(m.group(2)) > int(m.group(1)): rep.bad(f"lander: multi-target lines {m.group(1)} -> {m.group(2)}")
    want = collections.Counter(x[0] for x in tc)      # every line is witnessed in the run (checked above) and no row was held
    tm = re.search(r"table: (\{[^}]*\})", r.stdout); got = collections.Counter(__import__("ast").literal_eval(tm.group(1))) if tm else collections.Counter()
    if want != got: rep.bad(f"lander: table counts {dict(got)} differ from the TABLE_CHANGES lines {dict(want)}")
    rep.ok(f"lander: {s['landed']} landed, 0 held" + (f"; multi-target lines {m.group(1)} -> {m.group(2)}" if m else "; no table step"))

# ---------------------------------------------------------------- post
def results(run):
    rs = [l.split("\t") for l in open(f"{run}/RESULTS.tsv").read().splitlines()[1:] if l.strip()]
    return {r[0].lower(): r for r in rs if len(r) > 3 and r[1] == "ACCEPT"}

def landed_obj(batch, a):
    o = glob.glob(f"{S}/land_{batch}/wd*/**/{a}.obj", recursive=True)
    return o[0] if o else None

def func_dis(o):
    """symbol -> disassembly lines with relocations (llvm-objdump -d -r), section offsets stripped, for RN564-2's identity check"""
    d = {}; cur = None
    for l in sh(["llvm-objdump", "-d", "-r", o]).stdout.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.+)>:$", l.strip())
        if m: cur = m.group(1); d.setdefault(cur, []); continue
        if l.startswith("Disassembly of section"): cur = None; continue
        if cur is not None and l.strip(): d[cur].append(re.sub(r"^\s*[0-9a-f]+:", "", l).strip())
    return d

def ehstatic_ok(run, a, f):
    """R-EHSTATIC (coordinator ruling 2026-12-12): a compiler-generated TU-local EH static (`__ehhandler$...`, `$L<n>`, `__unwindfunclet$...`,
    kind static) that reads NOADDR is exempt from R524-1 when the run's DEBT.tsv has an R-EHSTATIC line for the row naming the symbol and
    the run's evidence/PK_<addr>_ehcheck.tsv (pk_all --addrs with the retail operand addresses) reads the symbol EQ. The copy lands as debt."""
    sym = f[9]
    if f[0] != "NOADDR" or f[4] != "static" or not re.match(r"(__ehhandler\$|__unwindfunclet\$|\$L\d+$)", sym): return False
    dp, ep = Path(run, "DEBT.tsv"), Path(run, "evidence", f"PK_{a}_ehcheck.tsv")
    if not dp.exists() or not ep.exists(): return False
    if not any(l.lower().startswith(a) and "R-EHSTATIC" in l and sym in l for l in dp.read_text().splitlines()): return False
    return any(l.split("\t")[0] == "EQ" and l.split("\t")[-1] == sym for l in ep.read_text().splitlines() if l.count("\t") >= 9)

def pk_debt_ok(run, a, sym, o, hw):
    """A1.3 / A4.0 (advisor 2026-12-15): a gained NEQ copy is booked debt only with PK_DEBT.tsv (row symbol emitter) in the run dir,
    shared_gates.py comdat_cmp IDENTICAL against the emitter's HEAD object (compiled here into <hw>/pkdebt with its catalog flags; the
    emitter must not be a row of this run) and a T3 `pick-any debt (copy)` line booking <row> as an emitter (T3_PORT_QUEUE or the run's
    T3_ADD.tsv). Any other gained NEQ copy stays a stop."""
    pkd = Path(run) / "PK_DEBT.tsv"
    if not pkd.exists(): return False
    em = [l.split("\t")[2] for l in pkd.read_text().splitlines()[1:] if l.count("\t") >= 2 and l.split("\t")[0].lower() == a and l.split("\t")[1] == sym]
    if not em or em[0].lower() in results(run): return False
    d = Path(hw) / "pkdebt"; d.mkdir(parents=True, exist_ok=True); eo = d / f"{em[0]}.obj"
    if not eo.exists():
        ps = open(R / "rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
        m = re.search(r"Address = '%s'(.*?)\n    \}" % em[0].lower(), ps, re.S)
        if not m: return False
        src = re.search(r"Source = '([^']+)'", m.group(1)).group(1); fl = re.search(r"CompilerFlags = '([^']*)'", m.group(1))
        fl = [f for f in (fl.group(1).split() if fl else []) if f not in ("/O2", "/Oy", "/W3")]
        if sh(["python3", "-I", f"{LT}/c32x/fx/cc.py", f"rebuild/src/compiled/{src}", str(eo)] + fl, timeout=900).returncode: return False
    r = sh(["python3", f"{C}/shared_gates.py", "pkdebt", str(pkd), a, sym, o, str(d), "rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv"], timeout=300)
    return r.returncode == 0

def stage_pk(rep, run, batch, hw):
    """a leaf-referenced NEQ copy is a hold (R502-2); a reach-only NEQ is debt when HEAD's own object has it NEQ too, else a hold
    (RHP25-2): HEAD's pk output comes from `pre` (pk_head_<addr>.tsv in --head-work)"""
    res = results(run); bad = []; debt = []
    for a, r in res.items():
        o = landed_obj(batch, a); lf = r[3]
        if not o: bad.append(f"{a}: no landed object"); continue
        t = sh(["python3", f"{LT}/pk_all/pk_all.py", o, a, f"--leaf={lf}", "--tsv", "--merge-anon", "--fold-eg"], timeout=900).stdout
        (rep.work / f"pk_{a}.tsv").write_text(t)
        # --merge-anon (FINDINGS_LOG 2026-12-01 A): the object may carry another ?A0x token than the recorded self
        anon = lambda x: re.sub(r"\?A0x[0-9a-f]{8}@", "?A0x@", x)
        if not any(anon(l).startswith(f"# leaf {anon(lf)}") for l in t.splitlines()): bad.append(f"{a}: `# leaf` line does not name {lf}")
        hp = Path(hw) / f"pk_head_{a}.tsv"
        if not hp.exists(): bad.append(f"{a}: no HEAD pk output ({hp}; run pre with this --work)"); continue
        hneq = {l.split("\t")[2] for l in hp.read_text().splitlines() if l.startswith("NEQ")}
        # R524-1: copies the new object gained over HEAD's (by symbol). A gained copy that is not EQ and reads reach y is a hold;
        # leafref n / reach n gained copies (NOADDR included) may land and are listed as notes
        hsyms = {l.split("\t")[9] for l in hp.read_text().splitlines() if l.count("\t") >= 9 and not l.startswith("#")}
        for l in t.splitlines():
            f = l.split("\t")
            if l.startswith("#") or len(f) < 10 or f[9] in hsyms: continue
            if f[0] != "EQ" and (f[8] == "y" or f[7] == "y"):
                if ehstatic_ok(run, a, f): debt.append(f"{a}: R-EHSTATIC debt (gained EH static, EQ under --addrs in evidence/PK_{a}_ehcheck.tsv): {l}")
                elif pk_debt_ok(run, a, f[9], o, hw): debt.append(f"{a}: PK_DEBT (comdat_cmp IDENTICAL to the landed emitter's copy, T3 booked): {l}")
                else: bad.append(f"{a}: gained copy, not EQ, reachable (R524-1): {l}")
            # NF532-4: a gained copy that reads NEQ at a table address can become another landed row's definer, whatever its reach
            elif f[0] != "EQ" and f[2] not in ("-", ""):
                if pk_debt_ok(run, a, f[9], o, hw): debt.append(f"{a}: PK_DEBT (comdat_cmp IDENTICAL to the landed emitter's copy, T3 booked): {l}")
                else: bad.append(f"{a}: gained copy, not EQ, at a table address (NF532-4): {l}")
            elif f[0] != "EQ": rep.note(f"{a}: gained copy, not EQ, leafref n / reach n (R524-1, may land): {l}")
        # RN564-2: a leaf-referenced NEQ copy is debt, not a hold, when (1) HEAD's object has the same symbol NEQ and
        # leaf-referenced, (2) its disassembly with relocations is identical in HEAD's and the new object, (3) the new object's NEQ
        # symbols are a subset of HEAD's, and (4) the run gives the symbol no self and no table line. Each condition is checked here.
        hneq_leaf = {l.split("\t")[9] for l in hp.read_text().splitlines() if l.startswith("NEQ") and l.count("\t") >= 9
                     and l.split("\t")[7] == "y"}
        neq_new = {l.split("\t")[9] for l in t.splitlines() if l.startswith("NEQ") and l.count("\t") >= 9}
        neq_head = {l.split("\t")[9] for l in hp.read_text().splitlines() if l.startswith("NEQ") and l.count("\t") >= 9}
        run_text = "".join(Path(run, n).read_text() for n in ("TABLE_CHANGES.tsv", "HAND_TABLE_CHANGES.tsv", "SELF_SYMBOLS.tsv")
                           if Path(run, n).exists())
        ho = glob.glob(f"{hw}/headwd/**/{a}.obj", recursive=True)
        hdis = func_dis(ho[0]) if ho else {}; ndis = None
        for l in t.splitlines():
            if not l.startswith("NEQ"): continue
            f = l.split("\t")
            if len(f) > 9 and f[9] not in hsyms: continue      # gained: handled above
            if len(f) > 7 and f[7] == "y":
                if ndis is None: ndis = func_dis(o)
                why = [c for c, ok in (("HEAD has it NEQ leaf-referenced", f[9] in hneq_leaf),
                                       ("identical in HEAD and new", bool(hdis.get(f[9])) and hdis.get(f[9]) == ndis.get(f[9])),
                                       ("new NEQ set within HEAD's", neq_new <= neq_head),
                                       ("no self / table line in the run", f[9] not in run_text)) if not ok]
                if not why: debt.append(f"{a}: leaf-referenced NEQ, identical in HEAD's object (RN564-2 debt): {l}")
                else: bad.append(f"{a}: leaf-referenced NEQ ({'; '.join('not ' + w for w in why)}) {l}")
                continue
            elif f[2] in hneq: debt.append(f"{a}: reach-only NEQ, also NEQ in HEAD (debt): {l}")
            else: bad.append(f"{a}: reach-only NEQ that HEAD's object does not have: {l}")
    for d in debt: rep.note(d)
    if bad: rep.bad(f"pk_all --leaf: {len(bad)} finding(s)", bad)
    rep.ok(f"pk_all --leaf on all {len(res)} landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; "
           f"{len(debt)} NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)")

def obj_syms(o):
    """GNU objdump -t on a COFF object: `[ n](sec k)(fl ..)(ty ..)(scl c) (nx x) 0xvalue name`; section 0 = undefined"""
    d = {}
    for l in sh(["objdump", "-t", o]).stdout.splitlines():
        m = re.match(r"^\[\s*\d+\]\(sec\s+(-?\d+)\).*?\(scl\s+(\d+)\)\s*\(nx\s+\d+\)\s+0x[0-9a-f]+\s+(\S+)$", l)
        if not m or m.group(3).lower().endswith(".cpp"): continue
        d[m.group(3)] = "UND" if m.group(1) == "0" else "DEF"
    return d

def obj_sections(o):
    secs = sorted({l.split()[1] for l in sh(["objdump", "-h", o]).stdout.splitlines() if re.match(r"^\s*\d+ ", l)} - set())
    return "".join(sh(["objdump", "-s", "-r", "-j", s, o]).stdout.split("\n", 3)[-1] for s in secs if "debug" not in s.lower())

def stage_rename(rep, run, batch, hw, rec):
    mp = [l.split("\t") for l in open(f"{run}/RENAME_MAP.tsv").read().splitlines()[1:] if l.strip()]
    by = collections.defaultdict(list)
    for b, t, old, new in (x[:4] for x in mp): by[b.lower()].append((t.lower(), old, new))
    # a row whose own self changes (RESULTS old != new: a full-gate port or self respell) is not rename-only and is skipped here; a landed
    # row with no map line and an unchanged self must be object-equal under the empty map (NF525 / NF526: self respells failed this stage)
    rs = [l.split("\t") for l in open(f"{run}/RESULTS.tsv").read().splitlines()[1:] if l.strip()]
    selfchg = {x[0].lower() for x in rs if len(x) > 3 and x[2].strip() and x[2] != x[3]}
    for a in results(run):
        if a not in selfchg: by.setdefault(a, [])
    for a in selfchg: by.pop(a, None)
    if selfchg: rep.note(f"rename-only: {len(selfchg)} row(s) change their own self (full gates, not rename-only): " + " ".join(sorted(selfchg)))
    bad = []
    for b, ls in by.items():
        ho = glob.glob(f"{hw}/headwd/**/{b}.obj", recursive=True); no = landed_obj(batch, b)
        if not ho or not no: bad.append(f"{b}: object missing (head {bool(ho)}, new {bool(no)})"); continue
        hs, ns_ = obj_syms(ho[0]), obj_syms(no)
        for t, old, new in ls:
            if hs.get(old) != "UND": bad.append(f"{b}: {old} not undefined in HEAD")
            if old in ns_ and old != new: bad.append(f"{b}: {old} still in the new object")
            if ns_.get(new) != "UND": bad.append(f"{b}: {new} not undefined in the new object")
            if (rec.get(t) or {}).get("self_leaf") != new: bad.append(f"{b}: {new} is not target {t}'s self ({(rec.get(t) or {}).get('self_leaf')})")
        m = {old: new for _, old, new in ls}
        if sorted(m.get(k, k) for k in hs) != sorted(ns_): bad.append(f"{b}: symbol names differ under the map")
        # A4.3 (advisor 2026-12-15): equal bytes AND relocations under the map, applied simultaneously to whole symbol names (a swap
        # A<->B is one map; the old sequential substring replace could not express it), by objeq_rename.py
        mp_f = Path(hw) / f"rename_{b}.tsv"; mp_f.write_text("old\tnew\n" + "".join(f"{o_}\t{n_}\n" for o_, n_ in m.items()))
        r_ = sh(["python3", f"{C}/objeq_rename.py", ho[0], no, str(mp_f)], timeout=300)
        if r_.returncode: bad.append(f"{b}: section bytes / relocations differ under the map: " + " | ".join(r_.stdout.strip().splitlines()[:3]))
    if bad: rep.bad(f"rename-only: {len(bad)} finding(s)", bad)
    rep.ok(f"rename-only: {len(mp)} map lines over {len(by)} binders; HEAD and new objects equal under undefined-symbol renames, each new name the target's self")

def stage_linkorder(rep):
    """A1.5 (advisor 2026-12-15): every T3 `pick-any debt (copy)` home row precedes its debt emitters in the link order (the catalog's
    entry order); pairs booked in coordinator/LINKORDER_BASELINE.tsv (found at 2026-12-15 HEAD, queued) do not stop a landing"""
    r = sh(["python3", f"{C}/shared_gates.py", "linkorder", "rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv", "-", "--baseline",
            f"{C}/LINKORDER_BASELINE.tsv"], timeout=300)
    if r.returncode: rep.bad("link order: a pick-any debt emitter now links before its home row", r.stdout.splitlines()[1:])
    rep.ok("link order: " + (r.stdout.splitlines() or [""])[0])

def stage_hand(rep, run):
    """every HAND_TABLE_CHANGES.tsv line must already be applied (the coordinator applies them by hand, before post)"""
    hl = table_lines(f"{run}/HAND_TABLE_CHANGES.tsv")
    if not hl: return
    tab = set(tuple(l.split("\t")[:2]) for l in open(R / "rebuild/oracles/reloc_bindings.tsv").read().splitlines()[1:])
    wit = {tuple(l.split("\t")[:2]): l.split("\t")[2] for l in open(R / "rebuild/oracles/reloc_bindings.tsv").read().splitlines()[1:] if l.count("\t") >= 2}
    bad = []
    for x in hl:
        act, sym, tg = x[0], x[1], x[2].lower().replace("0x", ""); w = x[3].lower().replace("0x", "").split("->")[-1].strip() if len(x) > 3 else ""
        if act == "add" and (sym, tg) not in tab: bad.append(f"add not in the table: {sym} {tg}")
        elif act == "delete" and (sym, tg) in tab: bad.append(f"delete still in the table: {sym} {tg}")
        elif act == "replace":
            old, new = [s.strip() for s in sym.split(" -> ")]
            if old == new:      # a same-symbol replace re-witnesses the line (apply_table writes the new witness)
                if wit.get((new, tg)) != w: bad.append(f"replace (rewitness) not applied: {sym} {tg} -> {w} (table {wit.get((new, tg))})")
            elif (new, tg) not in tab or (old, tg) in tab: bad.append(f"replace not applied: {sym} {tg}")
        elif act == "rewitness" and wit.get((sym, tg)) != w: bad.append(f"rewitness not applied: {sym} {tg} -> {w} (table {wit.get((sym, tg))})")
    if bad: rep.bad(f"hand table lines: {len(bad)} of {len(hl)} not applied (apply HAND_TABLE_CHANGES.tsv before post)", bad)
    rep.ok(f"hand table lines: all {len(hl)} HAND_TABLE_CHANGES lines are in the table")

def stage_tracker(rep, work, base, expected):
    td = Path(work) / "trk"; td.mkdir(parents=True, exist_ok=True)
    r = sh(["python3", "tools/decomp_pipeline/naming_status.py", "--out", str(td / "out"), "--dump-rec", str(td / "after.json")], timeout=900)
    if r.returncode: rep.bad("tracker: naming_status failed", r.stderr.splitlines()[-5:])
    a, b = json.load(open(base)), json.load(open(td / "after.json"))
    st = lambda x: x.get("status") if isinstance(x, dict) else x
    moves = {k: (st(a.get(k)), st(b.get(k))) for k in set(a) | set(b) if st(a.get(k)) != st(b.get(k))}
    exp = {}
    for l in open(expected).read().splitlines():
        f = l.split()
        # a header line (address from to) is skipped; `None` / `-` as the from-status means an address absent from the base dump
        if len(f) >= 3 and not l.startswith("#") and f[0].lower() != "address":
            exp[f[0].lower()] = (None if f[1] in ("None", "-") else f[1], f[2])
    un = [f"{k} {v[0]} -> {v[1]} (not expected)" for k, v in sorted(moves.items()) if exp.get(k) != v]
    miss = [f"{k} {v[0]} -> {v[1]} (expected, not observed)" for k, v in sorted(exp.items()) if moves.get(k) != v]
    if un or miss: rep.bad(f"tracker: {len(moves)} moves, {len(un)} unexpected, {len(miss)} missing", un + miss)
    c = collections.Counter(st(x) for x in b.values())
    rep.ok(f"tracker against {Path(base).name}: exactly the {len(moves)} expected moves; agree_pdb {c['agree_pdb']}, agree_std {c['agree_std']}")
    return b

def stage_witness(rep, run, work, rec_path, extra, table=None):
    A = sorted(set(results(run)) | set(extra)); tag = "lc_" + re.sub(r"\W", "_", Path(run).name).lower()
    lst = Path(work) / "rw.txt"; lst.write_text("\n".join(A) + "\n")
    e = dict(os.environ, RV_A=str(Path(work) / "rv"), W501_COMPILE_ONLY="1", W501_OWNER="COORD")
    W = f"{C}/witness501s.py"; log = open(Path(work) / "rw.log", "w")
    log.write(sh(["python3", "-I", "-B", W, "pre", tag, str(lst)], env=e, timeout=900).stdout)
    for a in A: log.write(sh(["python3", "-I", "-B", W, "one", tag, a], env=e, timeout=900).stdout)
    dd = Path(work) / "derive"
    tb = ["--table", table] if table else []
    d = sh(["python3", "-I", "-B", W, "derive", tag, rec_path, "--out", str(dd)] + tb, env=e, timeout=900)
    c = sh(["python3", "-I", "-B", W, "control", tag, rec_path] + tb, env=e, timeout=900)
    (Path(work) / "rw_control.log").write_text(c.stdout + c.stderr); log.write(d.stdout + d.stderr)
    summ = (dd / "summary.txt").read_text() if (dd / "summary.txt").exists() else ""
    m = re.search(r"rows with >= 1 missing pair: (\d+) of (\d+)", summ)
    if not m or int(m.group(2)) != len(A):
        rep.bad(f"re-witness: derive read {m.group(2) if m else 'no'} rows of {len(A)} listed (a failed `one` call?)", summ.splitlines()[:5])
    # control prints NOT_REPRODUCED / REPRODUCED_SLOT lines, then one summary dict {'reproduced', 'reproduced_leaf', 'reproduced_slot',
    # 'not_reproduced', 'table_lines'}; a crash or an empty run must not pass
    import ast
    tail = [l for l in c.stdout.splitlines() if l.startswith("{")]
    if c.returncode or not tail: rep.bad(f"re-witness control: exit {c.returncode}, no summary line", c.stderr.splitlines()[-5:])
    tot = ast.literal_eval(tail[-1]); nrep, nnot, ntab = tot.get("reproduced", 0), tot.get("not_reproduced", 0), tot.get("table_lines", 0)
    if ntab == 0 and not nnot:
        # the table holds no line witnessed by these rows (NF526 A3: its two deletes removed the only lines): nothing to reproduce. The
        # missing-pair derive above still ran on every row, so this is stated, not passed silently.
        rep.note("re-witness control: the table holds no line witnessed by these rows (nothing to reproduce)")
    elif nrep < 1: rep.bad("re-witness control: 0 table lines reproduced (a vacuous control)")
    adds = sorted(glob.glob(str(dd / "*TABLE_CHANGES_*.tsv"))); dry = []
    for f in adds:
        r = sh(["python3", f"{LT}/naming_batch/apply_table.py", f, "--dry"]); dry.append(f"{Path(f).name}: {r.stdout.strip()[:200]}")
    rep.ok(f"re-witness (slot reader, {len(A)} rows): rows with a missing pair {m.group(1) if m else '?'} of {m.group(2) if m else '?'}; control {nrep} of {ntab} table lines reproduced ({tot.get('reproduced_slot', 0)} through a slot), {nnot} not")
    for x in dry: rep.note("derived add file (apply_table --dry): " + x)
    if nnot or nrep != ntab: rep.bad(f"re-witness control: {nnot} table line(s) of the rows NOT_REPRODUCED", [l for l in c.stdout.splitlines() if "NOT_REPRODUCED" in l])

def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ("pre", "land", "post"): print(__doc__); sys.exit(2)
    if not S: print("S is not set"); sys.exit(2)
    os.chdir(R); cmd, run = sys.argv[1], sys.argv[2]; work = arg("--work")
    if not work: print("--work DIR is required"); sys.exit(2)
    rep = Report(work, cmd)
    try:
        if cmd == "pre":
            tag = arg("--claim")
            if not tag: print("--claim TAG is required"); sys.exit(2)
            stage_screen(rep, run)
            if arg("--handback"): stage_screen(rep, arg("--handback"))
            stage_holds(rep, run, tag); stage_results(rep, run); stage_stale(rep, run, work)
        elif cmd == "land":
            batch, tag = sys.argv[3], sys.argv[4]
            extra = [x for x in sys.argv[5:] if x not in ("--work", work)]
            stage_land(rep, run, batch, tag, extra)
        else:
            batch = sys.argv[3]; base, exp = arg("--base"), arg("--expected")
            if not base or not exp: print("--base and --expected are required"); sys.exit(2)
            ex = [x.lower().replace("0x", "") for x in (arg("--rewitness-extra", "") or "").split(",") if x]
            want = set((arg("--stages", "pk,tracker,rename,witness,linkorder") or "").split(","))
            hw = arg("--head-work", work)
            stage_hand(rep, run)
            if "pk" in want: stage_pk(rep, run, batch, hw)
            if "tracker" in want: rec = stage_tracker(rep, work, base, exp)
            elif want & {"rename", "witness"}: rec = json.load(open(Path(work) / "trk/after.json"))
            if "rename" in want and (Path(run) / "RENAME_MAP.tsv").exists(): stage_rename(rep, run, batch, hw, rec)
            if "witness" in want: stage_witness(rep, run, work, str(Path(work) / "trk/after.json"), ex, arg("--table"))
            if "linkorder" in want: stage_linkorder(rep)
    except Fail:
        rep.write(); print(f"STOPPED at {cmd}: see {work}/UNEXPECTED.txt"); sys.exit(1)
    rep.write(); print(f"PASS {cmd}: {work}/REPORT_{cmd}.md")

if __name__ == "__main__":
    main()
