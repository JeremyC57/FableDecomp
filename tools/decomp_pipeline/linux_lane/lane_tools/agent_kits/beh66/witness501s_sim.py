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

HP26 (2026-11-30): vftable slots. `one` and `grade_src` also read, from the compiled object before it is cleaned, every external `??_7` the
object defines and its .rdata DIR32 slot symbols (obj_vftables: llvm-readobj -r, which labels each relocation block with its section
index, + llvm-objdump -t / -h; a table ends at the next symbol of its section) and store them raw in the xr JSON (`vftables`). derive and
control resolve them late, against the table in use: the vftable's retail address is its reloc_bindings `??_7` line (the line the row
witnesses, else the symbol's single target), each slot's retail target is rtti-vtables-full.tsv (vtable_va, slot), and (slot symbol,
target) is a pair like a leaf pair, looked up with the ?A0x hash merged and `??_E` folded to `??_G` (normsym) on both sides.
  derive                   a second pass after the unchanged leaf pass: slot pairs in PAIRS.tsv (new last columns source / vftable_slot),
                           missing ones as SLOT_TABLE_CHANGES_<k>.tsv adds (the object's own spelling, deduplicated on the folded key
                           and against the leaf adds; a slot whose target is the row itself is listed as self_target, not added)
  control                  a table line of the row reproduces through a leaf pair or a slot pair (printed REPRODUCED_SLOT)
  slots_obj <tag> <objdir> <list>   census ingest: the slots of existing objects <objdir>/<addr>.obj as xr JSONs (status CENSUS_OBJ, no
                           leaf pairs, no compile, no lock); derive reads them, control skips them
  options: --table <file> (derive / control: a copy of reloc_bindings, e.g. with planted lines), --no-slots (derive / control: the
           leaf-only behaviour). Env: W501_OWNER (lock owner, default COORD); W501_COMPILE_ONLY=1 (pre / one / grade_src also run a row
           whose lock is free, without claiming it; a row another owner holds is still NOLOCK).
"""
import sys, os, re, json, struct, subprocess, collections
from pathlib import Path
os.environ.setdefault("PYTHONDONTWRITEBYTECODE", "1"); sys.dont_write_bytecode = True
A = Path(os.environ["RV_A"])
R = Path(os.environ.get("W501_ROOT", "/home/user/FableDecomp"))   # BEH55 simulation copy: root = the shadow
OWNER = os.environ.get("W501_OWNER", "COORD")      # HP26: the lock owner; the coordinator's default is unchanged
# HP26: W501_COMPILE_ONLY=1 lets pre / one / grade_src run on a row whose lock is free (`released`) without claiming it: a compile-only
# read of the HEAD source needs no lock (brief HP26). A row another owner holds is still refused (NOLOCK), as before.
COMPILE_ONLY = os.environ.get("W501_COMPILE_ONLY") == "1"
TABLE = R / "rebuild/oracles/reloc_bindings.tsv"      # HP26: derive / control --table <file> reads a copy instead (planted controls)
LLVM_OBJDUMP = os.environ.get("W501_LLVM_OBJDUMP", "llvm-objdump"); LLVM_READOBJ = os.environ.get("W501_LLVM_READOBJ", "llvm-readobj")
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
    for l in Path(TABLE).read_text(encoding="utf-8", errors="replace").splitlines()[1:]:
        f = l.split("\t")
        if len(f) >= 3 and f[0] and f[1]: by[(f[0], f[1].lower())].add(f[2].lower())
    return by

def lock_owner(a):
    p = Path(os.environ["S"]) / "w22/nflocks" / a / "owner"
    return p.read_text().strip() if p.exists() else "released"
def may_run(a):
    o = lock_owner(a)
    return o == OWNER or (COMPILE_ONLY and o == "released")

def rd(listfile): return [x.strip().lower().replace("0x", "") for x in open(listfile).read().split() if x.strip()]
def wdir(tag): d = A / "work" / tag; d.mkdir(parents=True, exist_ok=True); return d

# ---------- HP26: vftable slots (the `??_7` an object defines) ----------
# An object's `??_7` slots are .rdata DIR32 relocations. `llvm-objdump -r` names a relocation block by section NAME only and skips sections
# without relocations, so its blocks cannot be mapped to the section a `??_7` lives in when an object has several .rdata COMDATs (GOTCHAS
# nf432). The reader takes the relocations from `llvm-readobj -r` (the same LLVM COFF reader, which labels each block `Section (N)`), the
# symbols from `llvm-objdump -t` ((sec N), value, storage class) and the section sizes from `llvm-objdump -h`. A table runs from its
# symbol's value to the next symbol defined in that section (or the section end); slot = (offset - value) / 4.
SYM_T = re.compile(r"^\[\s*(\d+)\]\(sec\s+(-?\d+)\)\(fl 0x[0-9a-fA-F]+\)\(ty\s+([0-9a-fA-F]+)\)\(scl\s+(\d+)\) \(nx \d+\) 0x([0-9a-fA-F]+) (.*)$")
def obj_vftables(obj):
    """[[vftable symbol, [[slot, slot symbol], ...]], ...] for every external `??_7` the object defines (section > 0); None when unreadable."""
    obj = str(obj)
    if not os.path.exists(obj): return None
    t = subprocess.run([LLVM_OBJDUMP, "-t", obj], capture_output=True, text=True, errors="replace")
    h = subprocess.run([LLVM_OBJDUMP, "-h", obj], capture_output=True, text=True, errors="replace")
    r = subprocess.run([LLVM_READOBJ, "-r", obj], capture_output=True, text=True, errors="replace")
    if t.returncode or h.returncode or r.returncode: return None
    size = {}
    for l in h.stdout.splitlines():
        m = re.match(r"^\s*(\d+) \S+\s+([0-9a-fA-F]{8}) ", l)
        if m: size[int(m.group(1)) + 1] = int(m.group(2), 16)
    syms = []
    for l in t.stdout.splitlines():
        m = SYM_T.match(l)
        if m and int(m.group(2)) > 0: syms.append((int(m.group(2)), int(m.group(5), 16), int(m.group(4)), m.group(6)))
    rel = collections.defaultdict(list); cur = None
    for l in r.stdout.splitlines():
        m = re.match(r"^\s*Section \((\d+)\) \S+ \{$", l)
        if m: cur = int(m.group(1)); continue
        if l.strip() == "}": cur = None; continue
        m = re.match(r"^\s*0x([0-9A-Fa-f]+) (IMAGE_REL_I386_\w+) (.*?)(?: \(\d+\))?$", l)
        if m and cur is not None: rel[cur].append((int(m.group(1), 16), m.group(2), m.group(3)))
    out = []
    for sec, val, scl, name in sorted(syms, key=lambda x: x[3]):
        if scl != 2 or not name.startswith("??_7"): continue
        later = [v for s2, v, _, _ in syms if s2 == sec and v > val]
        end = min(later) if later else size.get(sec, 1 << 30)
        sl = [[(off - val) // 4, sym] for off, ty, sym in sorted(rel.get(sec, ()))
              if ty == "IMAGE_REL_I386_DIR32" and val <= off < end and (off - val) % 4 == 0]
        out.append([name, sl])
    return out
def slot_fields(vt):
    return {"vftables": vt} if vt is not None else {"vftables_unread": True}

_RTTI = None
def rtti():
    """{(vtable_va, slot): func_va} from rebuild/manifest/rtti-vtables-full.tsv (every vftable x slot; R498-1)."""
    global _RTTI
    if _RTTI is None:
        _RTTI = {}
        ls = (R / "rebuild/manifest/rtti-vtables-full.tsv").read_text(encoding="utf-8", errors="replace").splitlines()
        hd = ls[0].split("\t"); iv, isl, ifn = hd.index("vtable_va"), hd.index("slot"), hd.index("func_va")
        for l in ls[1:]:
            q = l.split("\t"); _RTTI[(q[iv].lower(), int(q[isl]))] = q[ifn].lower()
    return _RTTI

def vt_index(tb):
    """{`??_7` symbol (?A0x hash merged): {target: witnesses}} from the table's `??_7` lines."""
    vt7 = collections.defaultdict(dict)
    for (s, t), ws in tb.items():
        if s.startswith("??_7"): vt7[ANON.sub("?A0x@", s)][t] = ws
    return vt7

def slot_pairs(vt7, a, j):
    """[(vftable, slot, slot symbol, retail target or '', vftable source)] for row a's xr record j (empty when no slots were read).
    The vftable resolves to its retail address through its reloc_bindings `??_7` line: the line this row witnesses, else the symbol's
    single target (HP25 slot_derive's rule; the ?A0x hash merged); unresolved tables give one (name, -1, '', '', no_line / multi_line)
    entry. Each slot's retail target is rtti-vtables-full.tsv (vtable_va, slot); '' when retail has no such slot."""
    out = []
    for name, sl in j.get("vftables") or []:
        tg = vt7.get(ANON.sub("?A0x@", name), {})
        own = sorted(t for t, ws in tg.items() if a in ws)
        if own: va, src = own[0], "row_line"
        elif len(tg) == 1: va, src = next(iter(tg)), "single_line"
        else: va, src = None, ("no_line" if not tg else "multi_line")
        if va is None: out.append((name, -1, "", "", src)); continue
        for k, sym in sl:
            out.append((name, k, sym, rtti().get((va, k), ""), src))
    return out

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
        if not may_run(a): print("NOLOCK", a, lock_owner(a), file=log); n["NOLOCK"] += 1; continue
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
    if not may_run(a): return put(status="NOLOCK", owner=lock_owner(a))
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
        vt = obj_vftables(wd / (a + ".obj")) if st.startswith(("MATCH", "RELOCATION")) and built is not None else None
        put(status=st, leaf=sp["leaf"], extra=sp["extra"], pairs=[[o, k, s, "%08x" % t] for o, k, s, t in pairs],
            hard=hard, unchecked=[w for w in warn if w.startswith("RELOC_UNCHECKED")], **slot_fields(vt))
    finally:
        subprocess.run(["python3", CLEAN, str(A), str(wd)], capture_output=True)

def cmd_grade_src(tag, a, srcfile, leaf):
    """grade an arbitrary source's <leaf> against retail <a> (the fold pilot): status, relocation pairs, the object's DEF / UND sets."""
    d = wdir(tag); out = d / ("grade_%s_%s.json" % (a, Path(srcfile).stem))
    if not may_run(a): out.write_text(json.dumps(dict(status="NOLOCK", owner=lock_owner(a)))); return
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
                                       pairs=[[o, k, s, "%08x" % t] for o, k, s, t in pairs],
                                       **slot_fields(obj_vftables(wd / (a + ".obj")) if built is not None else None))))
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

def cmd_slots_obj(tag, objdir, lst):
    """HP26: census ingest. For each address in <lst>, read the `??_7` slots of the existing object <objdir>/<addr>.obj (no compile, no
    lock: a read of a file) and write work/<tag>/xr/<addr>.json {addr, status CENSUS_OBJ, pairs [], vftables}. derive reads these slot
    pairs like any row's; control skips them (no leaf grade)."""
    d = wdir(tag); xd = d / "xr"; xd.mkdir(exist_ok=True); n = collections.Counter()
    for a in rd(lst):
        p = Path(objdir) / (a + ".obj")
        if not p.exists(): (xd / (a + ".json")).write_text(json.dumps(dict(addr=a, status="NO_OBJECT"))); n["NO_OBJECT"] += 1; continue
        vt = obj_vftables(p)
        (xd / (a + ".json")).write_text(json.dumps(dict(addr=a, status="CENSUS_OBJ", leaf="", pairs=[], obj=str(p), **slot_fields(vt))))
        n["CENSUS_OBJ" if vt is not None else "UNREADABLE"] += 1
    print(dict(n))

def cmd_derive(tag, recp, outdir=None, per=500, slots=True):
    rec = json.load(open(recp)); tb = table(); sf = selfs(rec); xr = load_xr(tag)
    # the ?A0x<hash>@ anonymous-namespace tag depends on the build path (GOTCHAS 2026-11-24): match the table under the merged tag
    tbn = collections.defaultdict(set)
    for (s0, t0), ws in tb.items(): tbn[(ANON.sub("?A0x@", s0), t0)] |= ws
    od = Path(outdir) if outdir else (A / "work" / tag / "derive"); od.mkdir(parents=True, exist_ok=True)
    old = [str(p) for p in od.glob("HAND_TABLE_CHANGES_*.tsv")] + [str(p) for p in od.glob("SLOT_TABLE_CHANGES_*.tsv")]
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
            pr.append((a, "%d" % off, k, s, t, where, sk, dk, st[1], st[0][:120], "leaf", "-"))
            if where == "missing" and sk != "e_thunk_symbol" and (s, t) not in seen_add: seen_add[(s, t)] = (a, sk, dk, st[1])
    # HP26: the vftable slots, a second pass so the leaf pairs above keep their witnesses and lines unchanged. A slot pair is looked up in
    # the table with the ?A0x hash merged and `??_E` folded to `??_G` (normsym, both sides); an add keeps the object's own spelling and is
    # deduplicated on the folded key, and against every leaf add.
    sk_n = collections.Counter(); seen_slot = {}; vt_src = collections.Counter()
    if slots:
        tbf = collections.defaultdict(set); exact = set(tb)
        for (s0, t0), ws in tb.items(): tbf[(normsym(s0), t0)] |= ws
        leaf_fold = {(normsym(s0), t0) for (s0, t0) in seen_add}
        vt7 = vt_index(tb); vt_ok = set()
        for a, j in sorted(xr.items()):
            if j.get("vftables_unread"): sk_n["vftables_unread"] += 1
            for name, slot, s, t, src in slot_pairs(vt7, a, j):
                if slot < 0: vt_src[src] += 1; sk_n["vftable_unresolved"] += 1; continue
                sk_n["slots_read"] += 1; vt_ok.add((a, name, src))
                if not t: sk_n["no_retail_slot"] += 1; continue
                if t == a:      # the row's own address in its own vftable: not a binding line (as for leaf pairs); listed in PAIRS.tsv
                    sk_n["self_target"] += 1
                    pr.append((a, "-", "slot", s, t, "self_target", "-", "slot", "-", "-", "slot", "%s#%d" % (name, slot))); continue
                fk = (normsym(s), t); w = tbf.get(fk)
                where = "missing" if not w else ("same_witness" if a in w else "other_witness")
                match = "-" if not w else ("exact" if (s, t) in exact else ("anon" if tbn.get((ANON.sub("?A0x@", s), t)) else "alias"))
                if where == "missing" and ANON.search(s): where = "missing_anon"
                st = sf.get(t, ("", "untracked"))
                if not st[0]: sk = "no_self"
                elif s == "__purecall": sk = "purecall"
                elif normsym(s) == normsym(st[0]): sk = "self"
                else: sk = "other_spelling"
                kinds[("slot", where, sk)] += 1; sk_n["slot_" + where] += 1
                if match != "-": sk_n["slot_match_" + match] += 1
                pr.append((a, "-", "slot", s, t, where, sk, "slot", st[1], st[0][:120], "slot", "%s#%d" % (name, slot)))
                if where == "missing" and (s, t) not in seen_add and fk not in leaf_fold and fk not in seen_slot:
                    seen_slot[fk] = (s, t, a, sk, name, slot, st[1])
        for _, _, src in vt_ok: vt_src[src] += 1
    with open(od / "PAIRS.tsv", "w") as o:
        o.write("witness\toff\tkind\tsymbol\ttarget\ttable\tself_check\tsym_kind\ttarget_status\ttarget_self\tsource\tvftable_slot\n")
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
    # HP26: SLOT_TABLE_CHANGES files (separate from the leaf files, so a slot add can be gated on its own; RHP25-5), partitioned by target
    sbt = collections.defaultdict(list)
    for fk, v in sorted(seen_slot.items(), key=lambda kv: (kv[1][1], kv[1][0])): sbt[v[1]].append(v)
    sfiles, cur = [], []
    for t in sorted(sbt):
        if cur and len(cur) + len(sbt[t]) > per: sfiles.append(cur); cur = []
        cur += sbt[t]
    if cur: sfiles.append(cur)
    for i, fl in enumerate(sfiles, 1):
        with open(od / ("SLOT_TABLE_CHANGES_%d.tsv" % i), "w") as o:
            o.write("action\tsymbol\ttarget\twitness\tnote\n")
            for s, t, a, sk, name, slot, ts in fl:
                o.write("add\t%s\t%s\t%s\tHP26 slot witness: %s slot %d emitted by landed row %s (%s; target %s)\n" % (s, t, a, name, slot, a, sk, ts))
    with open(od / "summary.txt", "w") as o:
        o.write("rows by grade: %s\n" % dict(rows))
        o.write("pairs by (table, self_check, sym_kind):\n")
        for k, v in sorted(kinds.items(), key=lambda kv: str(kv[0])):
            if not (isinstance(k, tuple) and k[0] == "slot"): o.write("  %s\t%d\n" % (k, v))
        o.write("R499-2 other-spelling pairs by (table, target status):\n")
        for k, v in sorted(oth.items()): o.write("  %s\t%d\n" % (k, v))
        o.write("rows with >= 1 missing pair: %d of %d\n" % (len({x[0] for x in pr if x[5] == "missing" and x[10] == "leaf"}), len(xr)))
        o.write("add lines: %d in %d files\n" % (sum(len(f) for f in files), len(files)))
        if slots:
            o.write("slots (HP26): vftables by resolution %s\n" % dict(vt_src))
            o.write("slots (HP26): %s\n" % dict(sorted(sk_n.items())))
            o.write("slot pairs by (slot, table, self_check):\n")
            for k, v in sorted(kinds.items(), key=lambda kv: str(kv[0])):
                if isinstance(k, tuple) and k[0] == "slot": o.write("  %s\t%d\n" % (k, v))
            o.write("slot rows with >= 1 missing slot pair: %d of %d\n" % (len({x[0] for x in pr if x[5] == "missing" and x[10] == "slot"}), len(xr)))
            o.write("slot add lines: %d in %d files (distinct folded (symbol, target), none already a leaf add)\n" % (sum(len(f) for f in sfiles), len(sfiles)))
    print(open(od / "summary.txt").read())

def cmd_control(tag, recp, slots=True):
    tb = table(); xr = load_xr(tag); byw = collections.defaultdict(set); vt7 = vt_index(tb)
    for (s, t), ws in tb.items():
        for w in ws: byw[w].add((s, t))
    tot = collections.Counter()
    for a, j in sorted(xr.items()):
        if not j["status"].startswith(("MATCH", "RELOCATION")): tot["not_graded"] += 1; continue
        got = {(ANON.sub("?A0x@", s), t) for _, _, s, t in j.get("pairs", [])}
        gots = {(normsym(s), t) for _, k, s, t, _ in slot_pairs(vt7, a, j) if k >= 0 and t} if slots else set()
        want = byw.get(a, set())
        for s, t in sorted(want):
            if (ANON.sub("?A0x@", s), t) in got: tot["reproduced"] += 1; tot["reproduced_leaf"] += 1
            elif (normsym(s), t) in gots: tot["reproduced"] += 1; tot["reproduced_slot"] += 1; print("REPRODUCED_SLOT", a, s, t)
            else: tot["not_reproduced"] += 1; print("NOT_REPRODUCED", a, s, t)
        tot["table_lines"] += len(want)
        if slots and j.get("vftables_unread"): tot["vftables_unread"] += 1
    print(dict(tot))

def opt(ar, k, d=None):
    return ar[ar.index(k) + 1] if k in ar else d

if __name__ == "__main__":
    c = sys.argv[1]; ar = sys.argv[2:]
    if opt(ar, "--table"): TABLE = Path(opt(ar, "--table"))
    slots = "--no-slots" not in ar
    if c == "lock": cmd_lock(sys.argv[2], sys.argv[3])
    elif c == "release": cmd_lock(sys.argv[2], sys.argv[3], release=True)
    elif c == "pre": cmd_pre(sys.argv[2], sys.argv[3])
    elif c == "one": cmd_one(sys.argv[2], sys.argv[3])
    elif c == "derive":
        cmd_derive(sys.argv[2], sys.argv[3], opt(ar, "--out"), int(opt(ar, "--lines-per-file", 500)), slots=slots)
    elif c == "control": cmd_control(sys.argv[2], sys.argv[3], slots=slots)
    elif c == "grade_src": cmd_grade_src(*sys.argv[2:6])
    elif c == "slots_obj": cmd_slots_obj(sys.argv[2], sys.argv[3], sys.argv[4])
    else: sys.exit(__doc__)
