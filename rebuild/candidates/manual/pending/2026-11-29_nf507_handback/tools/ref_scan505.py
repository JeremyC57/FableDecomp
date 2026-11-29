#!/usr/bin/env python3
"""NF506 ref_scan505.py = ref_scan491 + `--no-hdr-waive` (R497-4 scoped census) + `--hdr-report` (HDR_DECL.tsv: are the header declarations virtual).
NF491 ref_scan491.py = ref_scan489 + template scopes (`?$Name@args`: Name required, the encoded arguments after it dropped).
NF489 ref_scan489.py: ref_scan.py with the R487-2 candidate rule (see hdr_decl) and --recall (symbol-cache recall control).
Which landed rows' objects reference a symbol? (2026-11-23) A table `replace W -> P` is only safe when no landed row still references
W; reloc_bindings.tsv keeps one witness per (symbol, target), so the other references must be found by compiling.
usage (repo root, lane env sourced, S set): python3 -u ref_scan.py <work> <symbols file> [--cap N]
<symbols file>: one mangled symbol per line (optionally `symbol<TAB>address,address` = rows to leave out, e.g. the callers already edited).
Candidates: landed sources naming the symbol's identifier as a whole word (more than --cap, default 80, is reported as TOO_MANY).
They are compiled at HEAD by vland under <work>/wd; a row references the symbol when its object contains the symbol's bytes.
Output <work>/REFS.tsv: symbol, status (REFS / NONE / TOO_MANY / NOT_COMPILED), addresses."""
import os, re, sys, json, subprocess
sys.path.insert(0, "tools/decomp_pipeline"); argv = sys.argv[1:]; sys.argv = ["x"]
import naming_status as ns
LT = "tools/decomp_pipeline/linux_lane/lane_tools"
work, symf = argv[0], argv[1]; cap = int(argv[argv.index("--cap") + 1]) if "--cap" in argv else 80
os.makedirs(work, exist_ok=True)
ent = ns.landed_rows()
text = {}
for a, e in ent.items():
    try: text[a] = open("rebuild/src/compiled/" + e["Source"], encoding="utf-8", errors="replace").read()
    except OSError: pass
syms = []
for l in open(symf).read().splitlines():
    if not l.strip(): continue
    f = l.split("\t"); syms.append((f[0], set(f[1].split(",")) if len(f) > 1 and f[1] else set()))
cand, status, locked = {}, {}, {}
allcand = {}
want_id = set()
for s, ex in syms:
    m = re.match(r'\?([^@?]+)@', s) or re.match(r'\?\?(?:_[0-9A-Z]|[0-9A-Z])([A-Za-z_]\w*)@', s) or re.match(r'@([A-Za-z_]\w*)@\d+$', s) or re.match(r'_?([A-Za-z_]\w*)', s)
    if m: want_id.add(m.group(1))
ident_rows = {}
_tok = re.compile(r'[A-Za-z_]\w*')
# NF481 round 2: scope tokens. A source can name ?M@S1@S2@@ only if its text also names every scope Si -- unless Si is visible through a
# shared header (rebuild/include), where the row need not spell it. Such scopes are not required (the candidate set stays a superset).
def scopes(s):
    if not s.startswith('?') or s.startswith('??'): return []
    q = s[1:].split('@@', 1)[0].split('@')[1:]
    # NF491: a template scope `?$Name@<args>` ends the chain: its name is required, the tokens after it are encoded template
    # arguments (`VCHeroMarriageInfo`), never row text (the old rule made every CPersistTraits<T> member census NONE)
    out = []
    for i, x in enumerate(q):
        if x.startswith('?$'):
            if re.match(r'^[A-Za-z_]\w*$', x[2:]): out.append(x[2:])
            # a single plain class argument `V<Name>` / `U<Name>` (CPersistTraits<CWideString>): a row naming that instantiation spells
            # the argument class too
            m = re.match(r'^[VU]([A-Za-z_]\w*)$', q[i + 1]) if i + 1 < len(q) else None
            if m and i + 2 == len(q): out.append(m.group(1))
            break
        if re.match(r'^[A-Za-z_]\w*$', x): out.append(x)
    return out
want_sc = {x for s, ex in syms for x in scopes(s)}
# NF489 (R487-2): a scope token is waived only when a header under rebuild/include declares the member's identifier INSIDE that class
# (a class / struct body of the innermost scope's name whose text names the identifier as a whole word; nested bodies count, which only
# widens the candidate set). Every other scope token must be spelled in the row's own text. hdr_decl = {(class, identifier)}.
_cls = re.compile(r'\b(?:class|struct|union)\s+(?:__declspec\([^)]*\)\s*)*(?:[A-Za-z_]\w*\s*::\s*)*([A-Za-z_]\w*)\s*(?::(?!:)[^{;()]*)?\{')   # `class Outer::Inner : Base {` names Inner
def _strip(t):
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S); t = re.sub(r'//[^\n]*', '', t); return re.sub(r'"(?:\\.|[^"\\\n])*"', '""', t)
want_inner = {}
for s, ex in syms:
    q = scopes(s)
    if q:
        m = re.match(r'\?([^@?]+)@', s)
        if m: want_inner.setdefault(q[0], set()).add(m.group(1))
hdr_decl = set()
for dp, dn, fn in os.walk('rebuild/include'):
    for f in fn:
        try: t = _strip(open(os.path.join(dp, f), encoding='utf-8', errors='replace').read())
        except OSError: continue
        if not any(k in t for k in want_inner): continue
        for m in _cls.finditer(t):
            if m.group(1) not in want_inner: continue
            i = m.end(); d = 1
            while i < len(t) and d:
                d += {'{': 1, '}': -1}.get(t[i], 0); i += 1
            body = set(_tok.findall(t[m.end():i]))
            for idn in want_inner[m.group(1)] & body: hdr_decl.add((m.group(1), idn))
def waived(s):
    if "--no-hdr-waive" in argv: return False   # NF506 (R497-4): every scope token must be in the row text
    q = scopes(s); m = re.match(r'\?([^@?]+)@', s)
    return bool(q and m and (q[0], m.group(1)) in hdr_decl)
if "--hdr-report" in argv:
    # NF506 (R497-4 evidence): every header body of the innermost scope class that names the identifier, and whether each declaration
    # line of the identifier there is `virtual` (a header includer then binds the virtual NEW spelling, never the old non-virtual one)
    rep = []
    for dp, dn, fn in os.walk('rebuild/include'):
        for f in fn:
            p_ = os.path.join(dp, f)
            try: t = _strip(open(p_, encoding='utf-8', errors='replace').read())
            except OSError: continue
            for m in _cls.finditer(t):
                if m.group(1) not in want_inner: continue
                i = m.end(); d = 1
                while i < len(t) and d:
                    d += {'{': 1, '}': -1}.get(t[i], 0); i += 1
                for idn in want_inner[m.group(1)]:
                    for dl in re.finditer(r'^[^\n]*\b' + re.escape(idn) + r'\s*\([^\n]*$', t[m.end():i], re.M):
                        rep.append((m.group(1), idn, p_[len('rebuild/include/'):], 'virtual' if re.search(r'\bvirtual\b', dl.group(0)) else 'NOT_VIRTUAL', dl.group(0).strip()[:120]))
    open(f"{work}/HDR_DECL.tsv", "w").write("class\tidentifier\theader\tvirtual\tline\n" + "".join("\t".join(x) + "\n" for x in rep))
hdr_tok = set()   # the old (NF481 round 2) rule, only with --oldrule (recall comparison)
if "--oldrule" in argv:
    for dp, dn, fn in os.walk('rebuild/include'):
        for f in fn:
            try: hdr_tok |= set(_tok.findall(open(os.path.join(dp, f), encoding='utf-8', errors='replace').read())) & want_sc
            except OSError: pass
row_tok = {}
for a, tx in text.items():
    tk = set(_tok.findall(tx))
    for w_ in tk & want_id: ident_rows.setdefault(w_, []).append(a)
    row_tok[a] = tk & want_sc
for s, ex in syms:
    # the member's identifier, or for a special member (`??0X@`, `??_GX@`, an operator) the class's: a superset either way
    m = re.match(r'\?([^@?]+)@', s) or re.match(r'\?\?(?:_[0-9A-Z]|[0-9A-Z])([A-Za-z_]\w*)@', s) or re.match(r'@([A-Za-z_]\w*)@\d+$', s) or re.match(r'_?([A-Za-z_]\w*)', s)
    if not m: status[s] = ("TOO_MANY", "no identifier"); continue
    # NF481: one token set per source (computed once) instead of one regex scan of every source per symbol
    need = [x for x in scopes(s) if x not in hdr_tok] if "--oldrule" in argv else ([] if waived(s) else scopes(s))   # NF489 R487-2
    c = [a for a in ident_rows.get(m.group(1), ()) if a not in ex and all(x in row_tok.get(a, ()) for x in need)]
    # NF481: rows locked by another agent are not compiled (stay off their locks); they are reported as LOCKED_CANDIDATES
    lk = [a for a in c if os.path.exists(f"{os.environ['S']}/w22/nflocks/{a}/owner") and open(f"{os.environ['S']}/w22/nflocks/{a}/owner").read().strip() not in ("released", "NF507")]
    if lk: locked[s] = lk; c = [a for a in c if a not in lk]
    if "--also" in argv:   # NF489: rows compiled for every symbol whatever their text (witnesses / one object per Option S TU)
        c = c + [x for x in argv[argv.index("--also") + 1].split(',') if x and x not in c and x in text]
    allcand[s] = c
    if len(c) > cap: status[s] = ("TOO_MANY", f"{len(c)} sources"); continue
    cand[s] = c
allc = sorted({a for c in cand.values() for a in c})
if "--dumpcand" in argv:   # NF489: every symbol's full candidate list (no cap) for the recall control
    json.dump({k: sorted(v) for k, v in allcand.items()}, open(argv[argv.index("--dumpcand") + 1], "w")); sys.exit(0)
if "--waived" in argv:
    for s, ex in syms: print('WAIVED' if waived(s) else 'REQUIRED', s, scopes(s))
if "--dry" in argv:   # NF481: candidate counts only, no compile
    for s, ex in syms: print(s, status.get(s, ('CAND', len(cand.get(s, ())))), ','.join(cand.get(s, ())))
    sys.exit(0)
# NF481 symbol cache (coordinator 2026-11-28): every compiled census object leaves <cache>/<sha1>.syms (its symbol-table names, one per
# line), keyed by sha1(Source path + CompilerFlags + source text); a later census reuses it instead of recompiling. A header change
# that alters an object without touching the source is NOT seen by the key: rebuild the cache after a header landing (CACHE481_RESET=1).
import hashlib, struct
CACHE = os.environ.get("CACHE481", os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "work", "symcache"))
os.makedirs(CACHE, exist_ok=True)
def ckey(a):
    e = ent[a]; return hashlib.sha1((e["Source"] + "\0" + (e.get("CompilerFlags") or "") + "\0" + text[a]).encode("utf-8", "replace")).hexdigest()
def objsyms(path):
    d = open(path, "rb").read(); psym, nsym = struct.unpack_from("<II", d, 8); strt = d[psym + 18 * nsym:]; out = set(); i = 0
    while i < nsym:
        o = psym + 18 * i; raw = d[o:o + 8]; naux = d[o + 17]
        if raw[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw, 4)[0]; nm = strt[off:strt.index(b"\0", off)]
        else: nm = raw.rstrip(b"\0")
        out.add(nm.decode("latin1")); i += 1 + naux
    return out
symset = {}
if os.environ.get("CACHE481_RESET") != "1":
    for a in allc:
        f = f"{CACHE}/{ckey(a)}.syms"
        if os.path.exists(f): symset[a] = set(open(f, encoding="latin1").read().split("\n"))
todo = [a for a in allc if a not in symset]
print("symbols", len(syms), "rows", len(allc), "cached", len(symset), "to compile", len(todo), flush=True)
if todo and not os.path.exists(f"{work}/vland.log"):
    cat = {l.split("\t")[0].lower(): l for l in open("rebuild/oracles/auto-re-candidates.tsv").read().splitlines()[1:]}
    rs = []
    for a in todo:
        e = ent[a]; tst = ""   # NF481: the census needs the objects only; no test compile / run (halves the scan)
        rs.append(dict(address=a, module=e.get("Module", ""), name=a, source_cpp=text[a], test_cpp=tst, leaf=ns.leaf_of(e["Source"]) or "",
                       pass_pattern=e.get("PassPattern", f"{a}_TEST PASS")))
    json.dump({"result": {"authored": rs}}, open(f"{work}/payload.json", "w"))
    open(f"{work}/oracle.tsv", "w").write("address\tname\tlength\tbytes\n" + "".join("\t".join(cat[x["address"]].split("\t")[:4]) + "\n" for x in rs if x["address"] in cat))
    with open(f"{work}/vland.log", "w") as lf:
        subprocess.run(["timeout", "900", "python3", "-u", f"{LT}/vland.py", f"{work}/payload.json", f"{work}/oracle.tsv", "--recheck-landed"],
                       stdout=lf, stderr=subprocess.STDOUT, env=dict(os.environ, LANDVERIFY_WORK=f"{work}/wd"))
def obj(a): return f"{work}/wd/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
for a in todo:
    if os.path.exists(obj(a)):
        symset[a] = objsyms(obj(a)); open(f"{CACHE}/{ckey(a)}.syms", "w", encoding="latin1").write("\n".join(sorted(symset[a])))
for s, c in cand.items():
    miss = [a for a in c if a not in symset]
    if miss: status[s] = ("NOT_COMPILED", ",".join(miss)); continue
    r = [a for a in c if s in symset[a]]
    status[s] = ("REFS" if r else "NONE", ",".join(r))
with open(f"{work}/REFS.tsv", "w") as o:
    o.write("symbol\tstatus\taddresses\tlocked_not_compiled\n" + "".join(f"{s}\t{st}\t{ad}\t{','.join(locked.get(s, []))}\n" for s, (st, ad) in status.items()))
print({k: sum(1 for v in status.values() if v[0] == k) for k in ("REFS", "NONE", "TOO_MANY", "NOT_COMPILED")})
