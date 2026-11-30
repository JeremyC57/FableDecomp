#!/usr/bin/env python3
"""witness501.py (NF501, 2026-11-29): the table-witness pass. A landed row's leaf relocations, resolved against retail, give the
`symbol <tab> target <tab> witness` lines rebuild/oracles/reloc_bindings.tsv should hold; the tracker only sees what the table records.

Derivation = reloc_identity.check() (the code reloc_audit.py built the table with: objdump -dr leaf block, the object's addend
subtracted so `sym+4` resolves to the symbol base, SKIP_PREFIXES `$SG` / `??_C` / section / `$L` / `__real` ..., jump tables checked),
fed by verify_and_land.parity_of() with recheck.py's leaf / flags rule. nf.py `xr` reads the same relocations but keeps the addend
(it reports base+offset); the table convention is the base, so this tool follows reloc_identity (positive control: `control`).

Subcommands (run from anywhere; FABLE_ROOT must be set, env.sh sets it; the repo is read only):
  lock <tag> <list>        claim NF501 locks for the rows in <list> (one bare lowercase address per line); HELD rows -> work/<tag>/held.txt
  release <tag> <list>     release them
  pre <tag> <list>         clang -fsyntax-only precheck of each row's HEAD source (owner_source for a thin row is included by the
                           compile itself) -> work/<tag>/pre.log  (PASS / TOOLCHAIN_ONLY / FAIL)
  one <tag> <addr>         compile one row (HEAD source, catalog flags / compiler) and write work/<tag>/xr/<addr>.json
                           {addr, status, leaf, pairs[[off, kind, symbol, target]]}; launch under `timeout 900` (drive.sh does)
  derive <tag> <rec.json> [--out DIR] [--lines-per-file N]
                           read every work/<tag>/xr/*.json, classify every pair against the table and the tracker records:
                           missing (no (symbol, target) line: an `add`), other_witness (the pair is there under another witness:
                           apply_table rejects an add as a dup), same_witness, and per pair the self check (R499-2: the symbol
                           string-equals the target's self, after norm() and the ?A0x hash merge) -> DIR/PAIRS.tsv, DIR/summary.txt,
                           DIR/HAND_TABLE_CHANGES_<k>.tsv (<= N lines each, partitioned by target)
  control <tag> <rec.json> positive control: every pair whose witness is this row must already be in the table (reports the table lines
                           of the row the derivation does not reproduce, and the reproduced ones)
"""
import sys, os, re, json, struct, subprocess, collections
from pathlib import Path
os.environ.setdefault("PYTHONDONTWRITEBYTECODE", "1"); sys.dont_write_bytecode = True
A = Path(os.environ.get("S", "/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad")) / "w22" / "agentNF515"
R = Path("/home/user/FableDecomp")
OWNER = "NF515"
os.environ["LANDVERIFY_WORK"] = str(A / "work" / "lv")       # never the shared landverify dir: clean.py only works inside A
sys.path.insert(0, str(R / "tools/decomp_pipeline"))
CLEAN = str(R / "tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py")
LOCK = str(R / "tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/lock.sh")
BASE = ["/O2", "/Oy", "/W3"]
E_THUNK = re.compile(r"^_\$E\d+$")
DATA_SYM = re.compile(r"\?[^@]+@(?:[^@]+@)*@[0-4]")
ANON = re.compile(r"\?A0x[0-9a-fA-F]{8}@")

_ENT = None
def ent():
    global _ENT
    if _ENT is None:
        ps = (R / "rebuild/build_candidates.ps1").read_text(encoding="utf-8-sig", errors="replace"); _ENT = {}
        for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
            kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
            a = kv.get("Address", "").lower().replace("0x", "")
            if a and kv.get("Source"): _ENT[a] = kv
    return _ENT

_CAT = None
def cat():
    global _CAT
    if _CAT is None:
        _CAT = {}
        for l in (R / "rebuild/oracles/auto-re-candidates.tsv").read_text(encoding="utf-8", errors="replace").splitlines()[1:]:
            q = l.split("\t"); _CAT[q[0].lower()] = q
    return _CAT

def table():
    """{(symbol, target): set(witness)} and the raw lines."""
    by = collections.defaultdict(set)
    for l in (R / "rebuild/oracles/reloc_bindings.tsv").read_text(encoding="utf-8", errors="replace").splitlines()[1:]:
        f = l.split("\t")
        if len(f) >= 3 and f[0] and f[1]: by[(f[0], f[1].lower())].add(f[2].lower())
    return by

def lock_owner(a):
    p = Path(os.environ["S"]) / "w22/nflocks" / a / "owner"
    return p.read_text().strip() if p.exists() else "released"

def rd(listfile): return [x.strip().lower().replace("0x", "") for x in open(listfile).read().split() if x.strip()]
def wdir(tag): d = A / "work" / tag; d.mkdir(parents=True, exist_ok=True); return d

# ---------- leaf / flags: recheck.py's rule ----------
OPS = {"operator=": "??4", "operator==": "??8", "operator!=": "??9", "operator[]": "??A", "operator()": "??R",
       "operator<": "??M", "operator new": "??2", "operator delete": "??3", "operator new[]": "??_U",
       "operator delete[]": "??_V", "operator+=": "??Y", "operator-=": "??Z", "operator->": "??C"}
def mangled_leaf(leafname, mod):
    cls = mod.rsplit("::", 1)[-1]
    def head(n): return ("?$" + n.split("<")[0]) if "<" in n else n
    if leafname.startswith("~"): return "??1" + head(leafname[1:]) + "@"
    if leafname == cls or (leafname.split("<")[0] == cls.split("<")[0] and mod != "_global"): return "??0" + head(cls) + "@"
    if leafname in OPS and mod != "_global": return OPS[leafname] + head(cls) + "@"
    return leafname
def row_spec(a):
    kv = ent()[a]; src = (R / "rebuild/src/compiled" / kv["Source"]).read_text(encoding="utf-8")
    q = cat()[a]; name = q[1]; mod, leafname = name.rsplit("::", 1) if "::" in name else ("_global", name)
    m = re.search(r"^//\s*Leaf:\s*(\S+)", src, re.M)
    leaf = m.group(1) if m else mangled_leaf(leafname, mod)
    fl = kv.get("CompilerFlags", "").split(); extra = [f for f in fl if f not in BASE] if fl else []
    if fl and any(re.match(r"/O[12sxtdgib]", f) for f in fl) and "/Oy" not in fl and "/Oy-" not in extra: extra.append("/Oy-")
    funclet = bool(re.search(r"funclet block offset", src)) and "Unwind@" in name
    return dict(src=src, leaf=leaf, extra=extra, funclet=funclet, qfe=kv.get("Compiler") == "qfe4035",
                toolchain=kv.get("Grade") == "toolchain_library", retail=bytes.fromhex(q[3]), source=kv["Source"])

# ---------- subcommands ----------
def cmd_lock(tag, lst, release=False):
    d = wdir(tag); held = []
    for a in rd(lst):
        r = subprocess.run(["bash", LOCK, OWNER, a] + (["release"] if release else []), capture_output=True, text=True)
        if not release and not r.stdout.startswith("OK"): held.append(a + "\t" + r.stdout.strip())
    if not release:
        (d / "held.txt").write_text("\n".join(held) + ("\n" if held else "")); print("locked", len(rd(lst)) - len(held), "held", len(held))
    else: print("released", len(rd(lst)))

def cmd_pre(tag, lst):
    d = wdir(tag); log = open(d / "pre.log", "a"); S = os.environ["S"]; n = collections.Counter()
    for a in rd(lst):
        if lock_owner(a) != OWNER: print("NOLOCK", a, file=log); n["NOLOCK"] += 1; continue
        f = str(R / "rebuild/src/compiled" / ent()[a]["Source"])
        r = subprocess.run(["clang", "-x", "c++", "--target=i686-pc-windows-msvc", "-fms-extensions", "-fms-compatibility",
                            "-fms-compatibility-version=13.10", "-w", "-Xclang", "-fno-wchar", "-I" + str(R / "rebuild/include"),
                            "-isystem", S + "/wine/vc71/include", "-fsyntax-only", f], capture_output=True, text=True, timeout=120)
        e = [l for l in (r.stdout + r.stderr).splitlines() if " error: " in l][:3]
        if not e: v = "PASS"
        elif all(S + "/wine/vc71/include" in l for l in e): v = "TOOLCHAIN_ONLY"
        else: v = "FAIL"
        n[v] += 1; print(v, a, f, (e[0][:200] if e else ""), file=log); log.flush()
    print("PRE_DONE", file=log); log.close(); print(dict(n))

def pre_ok(tag):
    p = A / "work" / tag / "pre.log"; ok = set()
    if p.exists():
        for l in p.read_text().splitlines():
            f = l.split()
            if len(f) > 1 and f[0] == "PASS": ok.add(f[1])
    return ok

def cmd_one(tag, a):
    d = wdir(tag); xd = d / "xr"; xd.mkdir(exist_ok=True); out = xd / (a + ".json")
    def put(**k): k["addr"] = a; out.write_text(json.dumps(k))
    if lock_owner(a) != OWNER: return put(status="NOLOCK")
    if a not in pre_ok(tag): return put(status="NOPRECHECK")
    sp = row_spec(a)
    if sp["toolchain"]: return put(status="SKIP_TOOLCHAIN")
    if sp["funclet"]: return put(status="SKIP_FUNCLET")
    import verify_and_land as V, reloc_identity as RI
    if sp["qfe"]: V.use_qfe()
    wd = d / "g" / a; wd.mkdir(parents=True, exist_ok=True)
    try:
        st, built, sec = V.parity_of(V.vc71(sp["src"]), a, sp["leaf"], sp["retail"], wd, V.env(), extra=tuple(sp["extra"]))
        pairs, hard, warn = [], [], []
        if st.startswith(("MATCH", "RELOCATION")) and built is not None:
            retail = sp["retail"][:len(built)]
            hard, warn, pairs = RI.check(str(R), V.OBJDUMP, wd / (a + ".obj"), sp["leaf"], a, retail, built=built)
        put(status=st, leaf=sp["leaf"], extra=sp["extra"], pairs=[[o, k, s, "%08x" % t] for o, k, s, t in pairs],
            hard=hard, unchecked=[w for w in warn if w.startswith("RELOC_UNCHECKED")])
    finally:
        subprocess.run(["python3", CLEAN, str(A), str(wd)], capture_output=True)

def cmd_grade_src(tag, a, srcfile, leaf):
    """grade an arbitrary source's <leaf> against retail <a> (the fold pilot): status, relocation pairs, the object's DEF / UND sets."""
    d = wdir(tag); out = d / ("grade_%s_%s.json" % (a, Path(srcfile).stem))
    if lock_owner(a) != OWNER: out.write_text(json.dumps(dict(status="NOLOCK"))); return
    import verify_and_land as V, reloc_identity as RI
    retail = bytes.fromhex(cat()[a][3]); wd = d / "g" / ("src_" + Path(srcfile).stem); wd.mkdir(parents=True, exist_ok=True)
    try:
        st, built, sec = V.parity_of(V.vc71(Path(srcfile).read_text(encoding="utf-8")), a, leaf, retail, wd, V.env())
        pairs = []
        if built is not None:
            hard, warn, pairs = RI.check(str(R), V.OBJDUMP, wd / (a + ".obj"), leaf, a, retail[:len(built)] if len(built) <= len(retail) else retail, built=built)
        import hashlib
        out.write_text(json.dumps(dict(status=st, leaf=leaf, src=str(srcfile), built_len=len(built or b""),
                                       built_sha1=hashlib.sha1(built or b"").hexdigest(), section=str(sec),
                                       pairs=[[o, k, s, "%08x" % t] for o, k, s, t in pairs])))
    finally:
        subprocess.run(["python3", CLEAN, str(A), str(wd)], capture_output=True)

def load_xr(tag):
    xd = A / "work" / tag / "xr"; out = {}
    for p in sorted(xd.glob("*.json")): j = json.loads(p.read_text()); out[j["addr"]] = j
    return out

def selfs(rec):
    """target -> (self spelling or '', status). The self is the landed row's own resolved leaf when it is a full spelling (rec self_leaf),
    else the address's one spelling when it agrees (n_spellings 1)."""
    out = {}
    for t, r in rec.items():
        s = r.get("self_leaf") or ""
        if not s and r.get("n_spellings") == 1 and r.get("names"): s = r["names"][0]
        out[t] = (s, r.get("status", ""))
    return out

def normsym(s): return ANON.sub("?A0x@", "??_G" + s[4:] if s.startswith("??_E") else s)

def cmd_derive(tag, recp, outdir=None, per=500):
    rec = json.load(open(recp)); tb = table(); sf = selfs(rec); xr = load_xr(tag)
    # the ?A0x<hash>@ anonymous-namespace tag depends on the build path (GOTCHAS 2026-11-24): match the table under the merged tag
    tbn = collections.defaultdict(set)
    for (s0, t0), ws in tb.items(): tbn[(ANON.sub("?A0x@", s0), t0)] |= ws
    od = Path(outdir) if outdir else (A / "work" / tag / "derive"); od.mkdir(parents=True, exist_ok=True)
    old = [str(p) for p in od.glob("HAND_TABLE_CHANGES_*.tsv")]
    if old: subprocess.run(["python3", CLEAN, str(A)] + old, capture_output=True)
    rows = collections.Counter(); kinds = collections.Counter(); pr = []; oth = collections.Counter()
    seen_add = {}
    for a, j in sorted(xr.items()):
        rows[j["status"].split("(")[0]] += 1
        for off, k, s, t in j.get("pairs", []):
            if t == a: kinds["self_target"] += 1; continue       # the row's own address (recursion / own data): not a binding line
            w = tb.get((s, t)) or tbn.get((ANON.sub("?A0x@", s), t))
            where = "missing" if not w else ("same_witness" if a in w else "other_witness")
            if where == "missing" and ANON.search(s): where = "missing_anon"      # our hash is not the landed build's: listed, not added
            st = sf.get(t, ("", "untracked"))
            if E_THUNK.match(s): sk = "e_thunk_symbol"
            elif not st[0]: sk = "no_self"
            elif normsym(s) == normsym(st[0]): sk = "self"
            else: sk = "other_spelling"
            dk = "data" if DATA_SYM.match(s) else ("vftable" if s.startswith("??_7") else ("c" if not s.startswith("?") else "func"))
            kinds[(where, sk, dk)] += 1
            if sk == "other_spelling": oth[(where, st[1])] += 1
            pr.append((a, "%d" % off, k, s, t, where, sk, dk, st[1], st[0][:120]))
            if where == "missing" and sk != "e_thunk_symbol" and (s, t) not in seen_add: seen_add[(s, t)] = (a, sk, dk, st[1])
    with open(od / "PAIRS.tsv", "w") as o:
        o.write("witness\toff\tkind\tsymbol\ttarget\ttable\tself_check\tsym_kind\ttarget_status\ttarget_self\n")
        for x in pr: o.write("\t".join(x) + "\n")
    # HAND_TABLE_CHANGES files: one add per missing (symbol, target), partitioned by target (no target in two files)
    bytgt = collections.defaultdict(list)
    for (s, t), (a, sk, dk, ts) in sorted(seen_add.items(), key=lambda kv: (kv[0][1], kv[0][0])): bytgt[t].append((s, t, a, sk, dk, ts))
    files, cur = [], []
    for t in sorted(bytgt):
        if cur and len(cur) + len(bytgt[t]) > per: files.append(cur); cur = []
        cur += bytgt[t]
    if cur: files.append(cur)
    for i, fl in enumerate(files, 1):
        with open(od / ("HAND_TABLE_CHANGES_%d.tsv" % i), "w") as o:
            o.write("action\tsymbol\ttarget\twitness\tnote\n")
            for s, t, a, sk, dk, ts in fl:
                o.write("add\t%s\t%s\t%s\tNF501 witness: leaf relocation of landed row %s (%s, %s; target %s)\n" % (s, t, a, a, dk, sk, ts))
    with open(od / "summary.txt", "w") as o:
        o.write("rows by grade: %s\n" % dict(rows))
        o.write("pairs by (table, self_check, sym_kind):\n")
        for k, v in sorted(kinds.items(), key=lambda kv: str(kv[0])): o.write("  %s\t%d\n" % (k, v))
        o.write("R499-2 other-spelling pairs by (table, target status):\n")
        for k, v in sorted(oth.items()): o.write("  %s\t%d\n" % (k, v))
        o.write("rows with >= 1 missing pair: %d of %d\n" % (len({x[0] for x in pr if x[5] == "missing"}), len(xr)))
        o.write("add lines: %d in %d files\n" % (sum(len(f) for f in files), len(files)))
    print(open(od / "summary.txt").read())

def cmd_control(tag, recp):
    tb = table(); xr = load_xr(tag); byw = collections.defaultdict(set)
    for (s, t), ws in tb.items():
        for w in ws: byw[w].add((ANON.sub("?A0x@", s), t))
    tot = collections.Counter()
    for a, j in sorted(xr.items()):
        if not j["status"].startswith(("MATCH", "RELOCATION")): tot["not_graded"] += 1; continue
        got = {(ANON.sub("?A0x@", s), t) for _, _, s, t in j.get("pairs", [])}; want = byw.get(a, set())
        miss = want - got; tot["table_lines"] += len(want); tot["reproduced"] += len(want & got); tot["not_reproduced"] += len(miss)
        for s, t in sorted(miss): print("NOT_REPRODUCED", a, s, t)
    print(dict(tot))

if __name__ == "__main__":
    c = sys.argv[1]
    if c == "lock": cmd_lock(sys.argv[2], sys.argv[3])
    elif c == "release": cmd_lock(sys.argv[2], sys.argv[3], release=True)
    elif c == "pre": cmd_pre(sys.argv[2], sys.argv[3])
    elif c == "one": cmd_one(sys.argv[2], sys.argv[3])
    elif c == "derive":
        ar = sys.argv[4:]
        cmd_derive(sys.argv[2], sys.argv[3], ar[ar.index("--out") + 1] if "--out" in ar else None,
                   int(ar[ar.index("--lines-per-file") + 1]) if "--lines-per-file" in ar else 500)
    elif c == "control": cmd_control(sys.argv[2], sys.argv[3])
    elif c == "grade_src": cmd_grade_src(*sys.argv[2:6])
    else: sys.exit(__doc__)
