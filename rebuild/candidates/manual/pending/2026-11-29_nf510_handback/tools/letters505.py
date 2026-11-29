#!/usr/bin/env python3
"""letters505.py (NF506): letters504 with LETTER_KINDS (env, default access,const; NF506 runs virtual) for the R504-1 virtual-letter prescreen.
letters504.py: NF504 item 1 (F503-6), no compiles.
  prescreen <LETTERS.tsv> <pool.txt> <rec.json> <out dir>
      the 64 access-only / const-only letter rows re-screened at the working tree; writes <out>/PRESCREEN.tsv in gen499's PRE499 form
      (target route verdict reason old new) plus <out>/SCREEN.tsv (every check per row). Checks, first hold wins:
        stale    tracker record no longer agree_unverified with the LETTERS self, or a landed Leaf that differs from it
        stay_off T3_PORT_QUEUE (column 2 or unit column), Codex reserved, open COORDINATION claim, lock not ours / released, research HOLDS.tsv
        thin     the self row is an Option S thin row (includes ../src/compiled/) or another landed source / test includes its file
        identity the PDB spelling is not in Ego_r AND FableWin (or one set with the other silent on that member), or another self / catalog
                 claims it, or the self's old spelling is itself a PDB name
        kind     the letter difference is not access-only or const-only
  vptr <LETTERS.tsv> <rec.json> <out.tsv>
      for the virtual-only rows: does the row's own local model of the self's class already carry a vptr (a `virtual` member, or a
      vptr-like field at +0 such as `void* vtbl`)? Reads the landed source text only."""
import sys, os, re, json, csv, collections
R = "/home/user/FableDecomp"; S = os.environ["S"]; A = sys.argv
KINDS = tuple(os.environ.get("LETTER_KINDS", "access,const").split(","))
SPLIT = re.compile(r'^(\?[^@?]+@((?:[^@]+@)*?)@)([A-Z])(.*)$')
def cat():
    ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
        if a and kv.get("Source"): ent[a] = kv
    return ent
def nameset(fn):
    return {l.split("\t")[1] for l in open(f"{R}/ghidra_out/{fn}", encoding="utf-8", errors="replace").read().splitlines() if "\t" in l}

if A[1] == "prescreen":
    letters, pool, rec, out = A[2], A[3], json.load(open(A[4])), A[5]
    os.makedirs(out, exist_ok=True)
    L = {l.split("\t")[0]: l.rstrip("\n").split("\t") for l in open(letters).read().splitlines()[1:]}
    want = open(pool).read().split(); ent = cat()
    egor, fwin = nameset("egor_pdb_names.tsv"), nameset("fablewin_pdb_names.tsv")
    egod = set()
    if os.path.exists(f"{R}/ghidra_out/egod_carved_names.tsv"):
        for l in open(f"{R}/ghidra_out/egod_carved_names.tsv", encoding="utf-8", errors="replace").read().splitlines():
            for x in l.split("\t"):
                if x.startswith("?"): egod.add(x)
    t3 = [l.rstrip("\n").split("\t") for l in open(f"{R}/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv", encoding="utf-8", errors="replace")]
    hdr = t3[0]
    def t3hit(a):
        for f in t3[1:]:
            cols = " ".join(f[1:2] + [x for i, x in enumerate(f) if i < len(hdr) and hdr[i] in ("unit", "addresses")]).lower()
            if re.search(r"(0x)?" + a + r"\b", cols): return "T3:" + f[0]
        return ""
    resv = open(f"{R}/rebuild/candidates/manual/pending/2026-11-22_codex_pass28/RESERVED.tsv", encoding="utf-8", errors="replace").read().lower() \
        if os.path.exists(f"{R}/rebuild/candidates/manual/pending/2026-11-22_codex_pass28/RESERVED.tsv") else ""
    claims = [l for l in open(f"{R}/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv", encoding="utf-8", errors="replace")] \
        if os.path.exists(f"{R}/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv") else []
    holds = open(f"{R}/rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv", encoding="utf-8", errors="replace").read().lower()
    # includers: every landed source / test that #includes a ../src/compiled/ file
    inc = collections.defaultdict(set)
    for a, kv in ent.items():
        for k, d in (("Source", "src/compiled"), ("TestSource", "tests")):
            if not kv.get(k): continue
            p = f"{R}/rebuild/{d}/{kv[k]}"
            if not os.path.exists(p): continue
            for m in re.finditer(r'#\s*include\s*"(?:\.\./)+src/compiled/([^"]+)"', open(p, encoding="utf-8", errors="replace").read()):
                inc[m.group(1)].add(a + ("" if k == "Source" else "_test"))
    selfsym = collections.defaultdict(set)
    for l in open(f"{R}/rebuild/oracles/self_symbols.tsv", encoding="utf-8").read().splitlines()[1:]:
        f = l.split("\t")
        if len(f) > 1 and f[1]: selfsym[f[1]].add(f[0])
    catname = collections.defaultdict(set)
    for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
        q = l.split("\t")
        if len(q) > 1: catname[q[1]].add(q[0].lower())
    pre, scr = [], []
    for a in want:
        l = L[a]; kind, ncall, old, new = l[1], l[2], l[4], l[5]; r = rec.get(a, {}); why = []
        if r.get("status") != "agree_unverified" or r.get("self_leaf") != old: why.append(f"stale:{r.get('status')}:{r.get('self_leaf','')[:60]}")
        h = t3hit(a)
        if h: why.append(h)
        if a in resv: why.append("RESERVED")
        for c in claims:
            if a in c.lower() and "\tdone" not in c.lower(): why.append("CLAIM"); break
        p = f"{S}/w22/nflocks/{a}/owner"; o = open(p).read().strip() if os.path.exists(p) else "released"
        if o not in ("released", "NF510"): why.append("LOCK:" + o)
        if a in holds or ("0x" + a) in holds: why.append("RESEARCH_HOLD")
        src = ent.get(a, {}).get("Source", "")
        txt = open(f"{R}/rebuild/src/compiled/{src}", encoding="utf-8", errors="replace").read() if src else ""
        if re.search(r'#\s*include\s*"(?:\.\./)+src/compiled/', txt): why.append("THIN:self includes a compiled file")
        if inc.get(src): why.append("INCLUDED_BY:" + ",".join(sorted(inc[src]))[:60])
        if kind not in KINDS: why.append("KIND:" + kind)
        m = SPLIT.match(new)
        both = new in egor and new in fwin
        one = (new in egor) != (new in fwin) and m and not any(x.startswith(m.group(1)) for x in (fwin if new in egor else egor))
        if not (both or one): why.append("IDENTITY:pdb sets " + ("egor " if new in egor else "") + ("fwin " if new in fwin else "") + ("egod" if new in egod else ""))
        if old in egor or old in fwin: why.append("IDENTITY:old spelling is a PDB name")
        cl = (selfsym.get(new, set()) | catname.get(new, set())) - {a}
        if cl: why.append("CLAIMED_ELSEWHERE:" + ",".join(sorted(cl))[:40])
        basis = "pdb2" if both else ("one-set:" + ("egor" if new in egor else "fablewin") if one else "-")
        v = "READY" if not why else "HOLD"
        pre.append((a, "access", v, "; ".join(why), old, new))
        scr.append((a, kind, ncall, r.get("status", ""), basis, v, "; ".join(why)))
    with open(f"{out}/PRESCREEN.tsv", "w") as o:
        o.write("target\troute\tverdict\treason\told\tnew\n" + "".join("\t".join(x) + "\n" for x in pre))
    with open(f"{out}/SCREEN.tsv", "w") as o:
        o.write("target\tkind\tcallers\tstatus\tbasis\tverdict\treason\n" + "".join("\t".join(x) + "\n" for x in scr))
    print(collections.Counter((x[1], x[2], x[5]) for x in scr))
    print(collections.Counter(w.split(":")[0] for x in scr for w in x[6].split("; ") if w))

elif A[1] == "vptr":
    VTBL = re.compile(r'^(\s*(?:(?:public|protected|private)\s*:\s*)*)(?:void\s*\*|const\s+void\s*\*|void\s*\*\s*const|void\s*\*\*|const\s+void\s*\*\*|unsigned\s+(?:int|long)|int|long|const\s+\w+\s*\*|\w+\s*\*)\s*(?:vtbl|__vftable|vtable|vft|vptr|m_vtbl|_vtbl|vfptr|m_vftable|m_pVtbl|vtbl_|pVtbl|m_vfptr)\s*;[^\n]*\n?')
    PAD = re.compile(r'^(\s*(?:(?:public|protected|private)\s*:\s*)*)((?:unsigned\s+)?char)\s+(\w+)\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]\s*;')
    def make_room_for_vptr(body):
        """the class body with its leading 4-byte vptr stand-in removed (a `void* vtbl`-like member, or 4 bytes off a leading char pad), or None"""
        lead = re.match(r'(\s*(?://[^\n]*\n\s*|/\*.*?\*/\s*)*)', body, re.S).group(0); rest = body[len(lead):]
        m = VTBL.match(rest)
        if m: return lead + m.group(1) + rest[m.end():]
        m = PAD.match(rest)
        if m:
            n = int(m.group(4), 0) - 4
            if n < 0: return None
            return lead + m.group(1) + (f"{m.group(2)} {m.group(3)}[{hex(n)}];" if n else "") + rest[m.end():]   # keep the element type
        return None
    letters, rec, out = A[2], json.load(open(A[3])), A[4]
    L = [l.rstrip("\n").split("\t") for l in open(letters).read().splitlines()[1:]]
    ent = cat()
    VT = re.compile(r'^\s*(?:(?:public|protected|private)\s*:\s*)*(?:void\s*\*|const\s+void\s*\*|void\s*\*\s*const|void\s*\*\*|const\s+void\s*\*\*|'
                    r'unsigned\s+(?:int|long)|int|long|const\s+\w+\s*\*|\w+\s*\*)\s*(?:vtbl|__vftable|vtable|vft|vptr|m_vtbl|_vtbl|vfptr|m_vftable|m_pVtbl|vtbl_|pVtbl|m_vfptr|\w*[vV]t(?:bl|able)\w*|\w*[vV]f(?:ptr|table)\w*)\s*;', re.M)
    def strip(t): return re.sub(r"/\*.*?\*/", "", re.sub(r"//[^\n]*", "", t), flags=re.S)
    hdrtext = {}
    for root, _, fs in os.walk(f"{R}/rebuild/include"):
        for fn in fs:
            if fn.endswith((".h", ".hpp")): hdrtext[os.path.join(root, fn)] = None
    def body_of(code, cls):
        mm = re.search(r'\b(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?' + re.escape(cls) + r'\b\s*(:[^{;]*)?\{', code)
        if not mm: return None
        i = mm.end(); d = 1; j = i
        while d and j < len(code):
            d += {"{": 1, "}": -1}.get(code[j], 0); j += 1
        return (mm.group(1) or "", code[i:j - 1])
    def header_body(cls):
        for p in [f"{R}/rebuild/include/engine/{cls}.h"] + list(hdrtext):
            if not os.path.exists(p): continue
            if hdrtext.get(p) is None: hdrtext[p] = strip(open(p, encoding="utf-8", errors="replace").read())
            if cls not in hdrtext[p]: continue
            b = body_of(hdrtext[p], cls)
            if b: return b, os.path.relpath(p, R)
        return None, ""
    def has_vptr(code, cls, depth, where):
        b = body_of(code, cls); src = where
        if b is None:
            b, src = header_body(cls)
            if b is None: return ("UNRESOLVED", f"{cls}: no model found")
        bases, body = b
        if re.search(r'\bvirtual\b', body): return ("VIRTUAL", f"{cls} ({src})")
        if depth == 0 and not bases.strip():
            # no base, no virtual: is there room for the vptr at +0 (access499's VTBL / PAD rule), or is the model empty (R488-1)?
            if not re.sub(r'\b(?:public|protected|private)\s*:', '', body).strip(): return ("EMPTY", f"{cls} ({src}): empty model")
            mr = make_room_for_vptr(body)
            if mr is not None: return ("ROOM", f"{cls} ({src}): leading vptr stand-in field / pad at +0")
        if VT.search(body): return ("FIELD", f"{cls} ({src}): " + re.sub(r"\s+", " ", VT.search(body).group(0).strip())[:50])
        if depth > 5: return ("NONE", "depth")
        for bb in re.findall(r'(?:public|protected|private)?\s*(?:virtual\s+)?([A-Za-z_]\w*(?:::\w+)*)\s*(?:,|$)', bases.lstrip(":").strip()):
            bb = bb.split("::")[-1]
            v = has_vptr(code, bb, depth + 1, where)
            if v[0] in ("VIRTUAL", "FIELD"): return (v[0], f"{cls} <- " + v[1])
            if v[0] == "UNRESOLVED": return v
        return ("NONE", f"{cls} ({src})" + (" bases " + bases.strip()[:40] if bases.strip() else ""))
    res = []
    for l in L:
        if l[1] != "virtual": continue
        a, old = l[0], l[4]
        m = re.match(r'^\?\?(?:_[0-9A-Z]|[0-9A-Z])((?:[^@]+@)+)@', old) or re.match(r'^\?[^@?]+@((?:[^@]+@)+)@', old)
        scope = m.group(1).rstrip("@").split("@") if m else []
        cls = scope[0] if scope else ""
        src = ent.get(a, {}).get("Source", "")
        txt = open(f"{R}/rebuild/src/compiled/{src}", encoding="utf-8", errors="replace").read() if src else ""
        code = strip(txt)
        if not cls or cls.startswith("?"): verdict, how = "TEMPLATE_OR_UNPARSED", old[:40]
        else:
            local = body_of(code, cls) is not None
            v = has_vptr(code, cls, 0, "row")
            verdict = {"VIRTUAL": "VPTR_VIRTUAL", "FIELD": "VPTR_FIELD_NOT_AT_0", "NONE": "NO_VPTR_NO_ROOM", "UNRESOLVED": "UNRESOLVED", "EMPTY": "NO_VPTR_EMPTY", "ROOM": "NO_VPTR_ROOM_AT_0"}[v[0]]
            verdict += "" if local else "@HEADER_MODEL"
            how = v[1]
        res.append((a, cls, verdict, how.replace("\t", " "), l[2]))
    with open(out, "w") as o:
        o.write("target\tclass\tverdict\thow\tcallers\n" + "".join("\t".join(x) + "\n" for x in res))
    print(len(res), collections.Counter(x[2] for x in res))
