#!/usr/bin/env python3
"""portscreen525.py <poh.tsv> <out.tsv> <counts.txt>: NF525 item 2 screen (no compile) of HP28's SLOT_PDB_CLASSES.tsv port_onto_header pairs.
Per pair (slot symbol, target row):
  t3        the target appears as 0x<ADDR> in T3_PORT_QUEUE.tsv column 2 (address) or 3 (unit)       -> screened out (lander hold)
  stale     the target's self today (tracker rec dump self_leaf, base run on the current tree; R507-4) differs from the pair's
            target_self (column 10), or the row is gone from the catalog                                                                     -> screened out
  fixed     the HEAD Leaf already equals the slot symbol (??_E folded to ??_G)                           -> screened out
  stayoff   brief stay-off rows (NF524 I1, 0x0052EEC0, 0x00548790, HP30's rows), a live lock of another owner, an open claim
  decl      the engine header (column 3) declares the member inside the slot symbol's class body with the PDB signature
            (llvm-undname: params, const, virtual; a deleting dtor needs `~Class(`): yes / optin (only under #if branches) /
            other_sig (the member exists, the signature differs) / no (the member is absent) / no_header
Text heuristics; the probe compile decides. Writes the per-pair table and the counts."""
import sys, re, os, subprocess, collections
R = "/home/user/FableDecomp"; S = os.environ["S"]
poh, outp, cntp = sys.argv[1:4]
rows = [l.rstrip("\n").split("\t") for l in open(poh, encoding="utf-8") if l.strip()]
# catalog
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a and kv.get("Source"): ent[a] = kv
# T3 columns 2 / 3
t3 = collections.defaultdict(list)
for i, l in enumerate(open(f"{R}/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv", encoding="utf-8")):
    f = l.rstrip("\n").split("\t")
    if i == 0 or len(f) < 3: continue
    for a in re.findall(r"0x([0-9A-Fa-f]{8})", f[1] + " " + f[2]): t3[a.lower()].append(f"{i+1}:{f[0]}")
# stay-off
I1 = set(open(f"{S}/w22/agentNF524/batches/I1/rows.txt").read().split())
STAY = {"0052eec0": "held (brief)", "00548790": "header lane (brief)", "0043b570": "HP30", "00443190": "HP30", "004431f0": "HP30",
        "00443220": "HP30", "00443c50": "HP30", "00443ca0": "HP30", "00436560": "HP30"}
for a in I1: STAY[a] = "NF524 I1 (coordinator landing)"
def lockown(a):
    try: return open(f"{S}/w22/nflocks/{a}/owner").read().strip()
    except OSError: return "released"
claims = [l for l in open(f"{R}/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv", encoding="utf-8") if "\tclaimed\t" in l and "NF525" not in l]
def claimed(a):
    for l in claims:
        if re.search(r"0x" + a, l, re.I): return l.split("\t")[2][:60]
    return ""
# demangle
syms = sorted({r[4] for r in rows} | {r[9] for r in rows})
p = subprocess.run(["llvm-undname"], input="\n".join(syms) + "\n", capture_output=True, text=True)
dem = {}; lines = [l for l in p.stdout.splitlines()]
k = 0
while k < len(lines):
    if lines[k] in syms and k + 1 < len(lines): dem[lines[k]] = lines[k + 1]; k += 2
    else: k += 1
def parse(d):
    """'public: virtual long __thiscall NS::C<T>::M(args) const' -> dict"""
    m = re.match(r"(?:(public|protected|private): )?(virtual )?(?:static )?(.*?)\s*__thiscall (.*)\((.*)\)\s*(const)?\s*$", d or "")
    if not m: return None
    acc, virt, ret, qn, args, const = m.groups()
    # split qn at the last top-level '::'
    depth = 0; cut = -1
    for i, ch in enumerate(qn):
        if ch == "<": depth += 1
        elif ch == ">": depth -= 1
        elif ch == ":" and depth == 0 and qn[i:i+2] == "::": cut = i
    cls, mem = qn[:cut], qn[cut + 2:]
    return dict(acc=acc, virt=bool(virt), ret=ret, cls=cls, mem=mem, args=args, const=bool(const))
def norm_t(t):
    t = re.sub(r"\b(class|struct|enum|union)\s+", "", t); t = re.sub(r"\s+", " ", t).strip()
    t = re.sub(r"\b\w+::", "", t)                  # namespace / enclosing-class qualifiers (compared unqualified)
    t = re.sub(r"\s*([<>,])\s*", r"\1", t)
    t = re.sub(r"^const (\w+)$", r"\1", t); t = re.sub(r"^(\w+) const$", r"\1", t)   # top-level const of a by-value parameter
    t = re.sub(r"\s*([*&])\s*", r"\1", t)
    # const X& -> X const&
    m = re.match(r"^const (.+?)([*&]*)$", t)
    if m: t = m.group(1) + " const" + m.group(2)
    t = t.replace(" const*", " const*")
    return t
def norm_args(a):
    a = a.strip()
    if a in ("void", ""): return []
    out, depth, cur = [], 0, ""
    for ch in a:
        if ch in "<(": depth += 1
        if ch in ">)": depth -= 1
        if ch == "," and depth == 0: out.append(cur); cur = ""
        else: cur += ch
    out.append(cur); return [norm_t(x) for x in out]
BUILTIN = set("void bool char short int long float double unsigned signed wchar_t __int64 const volatile".split())
def hdr_args(a):
    a = re.sub(r"/\*.*?\*/", "", a).strip()
    if a in ("void", ""): return []
    parts, depth, cur = [], 0, ""
    for ch in a:
        if ch in "<(": depth += 1
        if ch in ">)": depth -= 1
        if ch == "," and depth == 0: parts.append(cur); cur = ""
        else: cur += ch
    parts.append(cur); res = []
    for x in parts:
        x = x.split("=")[0].strip()
        m = re.match(r"^(.*?[\w>*&\s])\s*\b([A-Za-z_]\w*)\s*(\[\s*\w*\s*\])?$", x)
        if m and m.group(2) not in BUILTIN and re.search(r"[\w>*&]", m.group(1).strip() or "") and m.group(1).strip() not in ("", "const", "unsigned", "signed"):
            body = m.group(1).strip()
            if m.group(3): body += "*"
            x = body
        res.append(norm_t(x))
    return res
def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), s, flags=re.S)
    return re.sub(r"//[^\n]*", "", s)
def class_bodies(txt, cname):
    """yield (start, end) char spans of `class|struct <cname> ... { ... }` bodies (not forward decls)."""
    base = cname.split("<")[0]; out = []
    for m in re.finditer(r"\b(class|struct)\s+(?:\w+\s+)?" + re.escape(base) + r"\b[^;{()]*\{", txt):
        i = m.end(); depth = 1
        while i < len(txt) and depth:
            if txt[i] == "{": depth += 1
            elif txt[i] == "}": depth -= 1
            i += 1
        out.append((m.start(), i))
    return out
def cond_at(txt, pos):
    """the #if stack around pos (text lines before pos)."""
    st = []
    for l in txt[:pos].split("\n"):
        ls = l.strip()
        if re.match(r"#\s*if", ls): st.append(ls)
        elif re.match(r"#\s*endif", ls) and st: st.pop()
        elif re.match(r"#\s*el", ls) and st: st[-1] = st[-1] + " | " + ls
    return [c for c in st if not re.match(r"#\s*ifndef\s+FABLE_ENGINE_\w+_H", c) and "_H\b" not in c]
HDR_CACHE = {}
def hdr_text(h):
    if h not in HDR_CACHE:
        p = f"{R}/rebuild/include/engine/{h}"
        HDR_CACHE[h] = strip_comments(open(p, encoding="utf-8", errors="replace").read()) if os.path.exists(p) else None
    return HDR_CACHE[h]
def access_at(body, pos, is_struct):
    acc = "public" if is_struct else "private"
    for m in re.finditer(r"\b(public|protected|private)\s*:(?!:)", body[:pos]): acc = m.group(1)
    return acc
def tmpl_map(txt, s0, cls_full):
    """map the template parameter names of the class body at s0 to the demangled template arguments of cls_full."""
    m = re.search(r"template\s*<([^>]*)>\s*$", txt[max(0, s0 - 200):s0])
    if not m or "<" not in cls_full: return {}
    names = [re.split(r"\s+", x.strip())[-1] for x in m.group(1).split(",")]
    args = norm_args(cls_full[cls_full.index("<") + 1:cls_full.rindex(">")])
    return dict(zip(names, args)) if len(names) == len(args) else {}
def subst(ts, mp):
    out = []
    for t in ts:
        for k, v in mp.items(): t = re.sub(r"\b" + re.escape(k) + r"\b", v, t)
        out.append(norm_t(t))
    return out
def top_last(q):
    depth = 0; cut = -2
    for i, ch in enumerate(q):
        if ch == "<": depth += 1
        elif ch == ">": depth -= 1
        elif depth == 0 and q[i:i+2] == "::": cut = i
    return q[cut + 2:]
def decl_check(h, d):
    """-> (verdict, evidence). yes / optin: name, params, const, return type, access, virtual all agree (optin: only under #if).
    sig_partial: params + const agree but access / return / virtual text differ (listed). other_sig / no / nonvirtual_dtor."""
    txt = hdr_text(h)
    if txt is None: return "no_header", ""
    if d is None: return "undemangled", ""
    cls = top_last(d["cls"])
    dtor = "deleting dtor" in d["mem"]
    spans = class_bodies(txt, cls)
    if not spans: return "no_class_body", cls
    want = norm_args(d["args"]); best = ("no", ""); wret = norm_t(d["ret"])
    rank = {"yes": 5, "optin": 4, "sig_partial": 3, "nonvirtual_dtor": 2, "other_sig": 1, "no": 0}
    for (s0, s1) in spans:
        body = txt[s0:s1]; is_struct = body.lstrip().startswith("struct"); mp = tmpl_map(txt, s0, d["cls"])
        pat = (r"~\s*" + re.escape(cls.split("<")[0]) + r"\s*\(([^)]*)\)") if dtor else (r"\b" + re.escape(d["mem"]) + r"\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*(const)?")
        for m in re.finditer(pat, body):
            pre = re.split(r"[;{}]|\b(?:public|protected|private)\s*:(?!:)", body[max(0, m.start() - 200):m.start()])[-1]
            pre = re.sub(r"#[^\n]*", "", pre).strip()
            if not dtor and re.search(r"[.>]\s*$|->\s*$|\b(return|if|while)\b", pre): continue     # a call, not a declaration
            virt = bool(re.search(r"\bvirtual\b", pre)); acc = access_at(body, m.start(), is_struct)
            cond = cond_at(txt, s0 + m.start()); ctag = (" [" + " && ".join(cond) + "]" if cond else "")
            diffs = []
            if d["acc"] and acc != d["acc"]: diffs.append(f"access {acc}!={d['acc']}")
            if d["virt"] and not virt: diffs.append("virtual_not_in_text")
            if dtor:
                v = ("yes" if not cond else "optin") if virt else "nonvirtual_dtor"
                if v in ("yes", "optin") and diffs: v = "sig_partial"
                ev = ("virtual " if virt else "") + "~" + cls + " " + acc + ctag + (" {" + ",".join(diffs) + "}" if diffs else "")
            else:
                got = subst(hdr_args(m.group(1)), mp); cst = bool(m.group(2))
                hret = norm_t(re.sub(r"\b(virtual|static|inline|__forceinline|explicit)\b", "", pre))
                hret = subst([hret], mp)[0] if hret else ""
                if hret and hret != wret: diffs.append(f"return {hret}!={wret}")
                if got == want and cst == d["const"]:
                    v = ("yes" if not cond else "optin") if not diffs else "sig_partial"
                else:
                    v = "other_sig"
                ev = f"{hret} {d['mem']}({', '.join(got)}){' const' if cst else ''} {acc}{' virtual' if virt else ''}" + ctag + (" {" + ",".join(diffs) + "}" if diffs else "")
            if rank[v] > rank[best[0]]: best = (v, ev)
            elif rank[v] == rank[best[0]] and v in ("other_sig", "sig_partial") and len(best[1]) < 300: best = (v, best[1] + " ; " + ev)
    if best[0] == "no": best = ("no", f"{cls}::{'~' + cls if dtor else d['mem']} absent from the class body")
    return best
import json
REC = json.load(open(os.environ.get("REC", S + "/w22/agentNF527/work/trk_base0/rec.json")))
def leaf_of(a):
    """the self: the tracker rec dump's self_leaf (R507-4), the source path from the catalog."""
    kv = ent.get(a)
    if not kv: return None, None
    r = REC.get(a, {})
    return (r.get("self_leaf") or ""), kv["Source"]
def leaf_line_of(a):
    kv = ent.get(a)
    if not kv: return None, None
    p = f"{R}/rebuild/src/compiled/{kv['Source']}"
    if not os.path.exists(p): return None, kv["Source"]
    m = re.search(r"^//\s*Leaf:\s*(\S+)", open(p, encoding="utf-8", errors="replace").read(), re.M)
    return (m.group(1) if m else ""), kv["Source"]
def fold(s): return "??_G" + s[4:] if s.startswith("??_E") else s
HP30H = set()
for dp, dn, fn in os.walk(f"{S}/w22/agentHP30/HEADERS"):
    for x in fn: HP30H.add(x)
# planted controls (stated before the run): one pair made stale (target_self altered), one made fixed (target_self := the slot symbol's
# fold of the HEAD self), one T3, one header miss: each must be screened out with its own reason
CTL = []
if rows:
    import copy
    c1 = list(rows[0]); c1[9] = c1[9] + "_PLANTED"; c1[0] = "CONTROL_stale"; CTL.append(c1)
    c2 = list(rows[0]); c2[0] = "CONTROL_fixed"; CTL.append(c2)
    c3 = list(rows[0]); c3[4] = "?NoSuchMember_Planted@CDiskFileWin32@@UBEJXZ"; c3[0] = "CONTROL_header"; CTL.append(c3)
    dem["?NoSuchMember_Planted@CDiskFileWin32@@UBEJXZ"] = "public: virtual long __thiscall CDiskFileWin32::NoSuchMember_Planted(void) const"
# hand-read overrides of text false negatives (default template arguments, const placement, nested-type return spelling)
# one name, one address: a slot symbol that binds more than one retail address (in HP28's full SLOT_PDB_CLASSES list or the table) is
# an inherited base spelling the emitter's model put in a derived vftable, not the target's own name
SYMT = collections.defaultdict(set)
for _l in open(R + "/rebuild/candidates/manual/pending/2026-11-30_hp28_handback/SLOT_PDB_CLASSES.tsv", encoding="utf-8").read().splitlines()[1:]:
    _f = _l.split("\t")
    if len(_f) > 6: SYMT[("??_G" + _f[4][4:]) if _f[4].startswith("??_E") else _f[4]].add(_f[5].lower())
for _l in open(R + "/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8").read().splitlines()[1:]:
    _f = _l.split("\t")
    if len(_f) > 2: SYMT[("??_G" + _f[0][4:]) if _f[0].startswith("??_E") else _f[0]].add(_f[1].lower())
TSYMS = collections.defaultdict(set)
for _r in rows: TSYMS[_r[5].lower()].add(_r[4])
HAND_DECL = {
 ("00b23430", "?CollectPrimitiveStatsForArea@CIEngine"): ("optin", "CIEngine.h:118 declares it; the map's allocator / pair<const K,V> is the default argument the mangling spells out"),
 ("00b23440", "?ProcessPrimitiveStats@CIEngine"): ("optin", "CIEngine.h:121 declares it (const map&, default arguments)"),
 ("00a19ce0", "?CreateLineList@CSB"): ("optin", "CSB.h:33 std::vector<C3DVector>& (default allocator)"),
 ("00a19cf0", "?CreateLineList@CSB"): ("optin", "CSB.h:33 std::vector<C3DVector>& (default allocator)"),
 ("00a7f2a0", "?GetNeighbours@CNavNavigableLeafNode"): ("optin", "CNavNavigableLeafNode.h:62 non-const overload, CSmallVector<const CANavQuadTreeNode*,8>* ($07 = 8)"),
}
out = []; cnt = collections.Counter(); hdr_lane = collections.Counter(); ctl_out = []
for r in rows + CTL:
    kind, bucket, hdr, gen, sym, tgt, wit, slot, tst, tself = r[:10]
    a = tgt.lower(); leaf, src = leaf_of(a); d = parse(dem.get(sym))
    if kind == "CONTROL_fixed": leaf = sym
    reasons = []
    if a in t3: reasons.append("t3:" + ",".join(t3[a]))
    _ns = SYMT.get(fold(sym), set())
    if len(_ns) > 1: reasons.append("inherited_slot:" + str(len(_ns)) + " retail addresses bind this slot symbol (" + ",".join(sorted(_ns)[:4]) + ")")
    if len(TSYMS.get(a, ())) > 1: reasons.append("folded:" + str(len(TSYMS[a])) + " slot symbols bind this address")
    if leaf is None: reasons.append("stale:not_in_catalog")
    elif fold(leaf) == fold(sym): reasons.append("fixed:leaf_is_slot_symbol")
    elif leaf != tself: reasons.append("stale:leaf=" + (leaf or "none"))
    if a in STAY: reasons.append("stayoff:" + STAY[a])
    if hdr in HP30H: reasons.append("stayoff:HP30 header in edit")
    if re.search(r"Def\.h$", hdr): reasons.append("hp30_def_header:" + hdr)
    lo = lockown(a)
    if lo not in ("released", "NF525"): reasons.append("lock:" + lo)
    c = claimed(a)
    if c: reasons.append("claim:" + c)
    dv, ev = decl_check(hdr, d)
    hk = (a, sym[:40])
    for (ha, hs), (hv, he) in HAND_DECL.items():
        if ha == a and sym.startswith(hs) and dv not in ("yes", "optin"): dv, ev = hv, "hand-read: " + he + " | text: " + ev
    if dv not in ("yes", "optin"): reasons.append("header_lane:" + dv); hdr_lane[hdr] += (0 if kind.startswith("CONTROL") else 1)
    hard = [x for x in reasons if not x.startswith("hp30_def_header")]
    verdict = "candidate" if not hard else hard[0].split(":")[0]
    if kind.startswith("CONTROL"): ctl_out.append((kind, verdict, "; ".join(reasons))); continue
    cnt[verdict] += 1
    for x in reasons: cnt["any_" + x.split(":")[0]] += 1
    _cat = REC.get(a, {}).get("catalog", "") or ""; _cc = _cat.rsplit("::", 1)[0] if "::" in _cat else ""
    _sc = d["cls"] if d else ""
    _base = lambda x: re.sub(r"<.*", "", x).split("::")[-1]
    cls_cmp = "same" if _cc and _base(_cc) == _base(_sc) else ("differs:" + _cc if _cc else "no_catalog_class")
    out.append([a, sym, tself, leaf or "", hdr, gen, bucket, wit, slot, dv, ev, verdict, "; ".join(reasons), src or "", cls_cmp])
with open(outp, "w") as f:
    f.write("target\tslot_symbol\tpair_self\thead_leaf\theader\tgenerated\tbucket\twitness\tvftable_slot\tdecl\tdecl_evidence\tverdict\treasons\tsource\tcatalog_class_v_slot_class\n")
    for o in out: f.write("\t".join(o) + "\n")
with open(cntp, "w") as f:
    f.write(f"pairs {len(rows)} targets {len({o[0] for o in out})}\n")
    for k, v in sorted(cnt.items()): f.write(f"{k}\t{v}\n")
    f.write("controls\t" + repr(ctl_out) + "\n")
    tg = collections.defaultdict(set)
    for o in out: tg[o[0]].add(o[1])
    multi = {k: sorted(v) for k, v in tg.items() if len(v) > 1}
    f.write(f"rows (targets) by verdict\t" + repr(collections.Counter(min((o[11] for o in out if o[0] == t), key=lambda v: v != "candidate") for t in tg)) + "\n")
    f.write(f"targets with two or more slot symbols\t{len(multi)}\t" + repr(multi) + "\n")
    f.write("candidates by catalog class v slot-symbol class\t" + repr(collections.Counter(o[14].split(":")[0] for o in out if o[11] == "candidate")) + "\n")
    f.write("decl\t" + repr(collections.Counter(o[9] for o in out)) + "\n")
    f.write("header_lane by header\t" + repr(hdr_lane.most_common()) + "\n")
print(open(cntp).read())
