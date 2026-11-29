#!/usr/bin/env python3
"""scope505.py (NF505): scope502 + a global forward declaration for an elaborated type specifier inside the moved model (F504-6).
scope502.py <out dir> <entries.tsv> [--callers callers.tsv]: the NF502 scope route (R499-5), gen only (no compile, no lock).
The namespace or outer class comes from the PDB spelling: the self's local model `class|struct C {...};` moves into the scope chain the
PDB symbol names after C (innermost first in the mangling, so `?M@C@CQ_X@NScript@@` is NScript (namespace) > CQ_X (class) > C).
  - a namespace component (no @STRUCT of that name in struct_layouts_egor.tsv) becomes `namespace N { ... }`;
  - an outer-class component (an @STRUCT of that name) becomes a stub `class O { public: <model> };` (only when the row does not model O
    itself, else hold OUTER_MODELLED); namespaces must enclose classes;
  - after the wrapped model: `using N::C;` (namespaces only) or `typedef O::C C;` (an outer class), so the row's other references keep
    resolving; every top-level forward declaration `class C;` moves into the same chain;
  - every `C::` not already qualified becomes the qualified chain (the self's out-of-line definition and any other member defined here);
  - the access letter (R499-5 tail, one extra edit): when the tail differs from the old self only by the non-virtual access letter
    (Q -> A private / I protected), the member's one declaration in the model gets that label (and `public:` after it); every other tail
    difference (const, virtual, static, a parameter type) is a hold (TAIL_RETYPE: two edits);
  - the `// Leaf:` line (if any) is set to the PDB spelling; a provenance line is appended. The body is never edited.
Route alloc (alloc entries): alloc500's X_Alloc -> X::Alloc edit, then the same wrap (the constructor declaration takes the constructor's own
self ??0X@<scope>@@QAE@AAVCThing@@@Z; hold when the constructor's self is not that, R499-2 / R500-5).
Caller role (--callers: caller address, old, new, unit): the same wrap of C's model in the caller's own row, no self qualification beyond
`C::` respell; the compile and the gates decide.
entries.tsv: target, old, new, route (scope / alloc). Writes <out>/rows/<addr>.cpp, <out>/GEN.tsv (address, unit, role, verdict, reason)."""
import sys, os, re, csv, json
R = "/home/user/FableDecomp"
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
out, ef = sys.argv[1:3]; os.makedirs(out + "/rows", exist_ok=True)
CALLERS = sys.argv[sys.argv.index("--callers") + 1] if "--callers" in sys.argv else ""
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a and kv.get("Source"): ent[a] = kv
STRUCTS = {l.split("\t")[1] for l in open(f"{R}/ghidra_out/struct_layouts_egor.tsv", encoding="utf-8", errors="replace") if l.startswith("@STRUCT\t")}
SETS = [{l.split("\t")[1].rstrip("\n") for l in open(f"{R}/ghidra_out/{n}_pdb_names.tsv", encoding="utf-8", errors="replace") if "\t" in l}
        for n in ("egor", "fablewin")]
REC = json.load(open(os.environ.get("REC502", f"{W}/work/trk_pre/rec.json")))

def parse(s):
    """(name, scopes innermost first, tail) of a plain ?name@scope@...@@tail symbol (no template scope), else None"""
    if not s or not s.startswith("?") or "?$" in s: return None
    m = re.match(r"^\?(\?(?:_[A-Z0-9]|[0-9A-Z]))?", s); i = m.end(); comps = []
    while i < len(s) and s[i] != "@":
        j = s.find("@", i)
        if j < 0: return None
        comps.append(s[i:j]); i = j + 1
    if not s.startswith("@", i): return None
    return (m.group(1) or comps[0]), (comps if m.group(1) else comps[1:]), s[i + 1:]
def block_end(t, i):
    d = 1
    while d and i < len(t):
        d += {"{": 1, "}": -1}.get(t[i], 0); i += 1
    return i
def strip_comments(t):
    return re.sub(r"//[^\n]*|/\*.*?\*/", lambda m: " " * len(m.group(0)) if "\n" not in m.group(0) else re.sub(r"[^\n]", " ", m.group(0)), t, flags=re.S)
def depth_at(t, i):
    sc = strip_comments(t[:i]); return sc.count("{") - sc.count("}")

def wrap(t, C, chain):
    """chain: outer components outermost first [(name, kind)]. Returns (text, '') or (None, reason)."""
    kinds = [k for _, k in chain]
    if "class" in kinds and "ns" in kinds[kinds.index("class"):]: return None, "NS_INSIDE_CLASS"
    sc = strip_comments(t)
    defs = [m for m in re.finditer(r"^[ \t]*(class|struct)\s+" + re.escape(C) + r"\b[^;{()]*\{", sc, re.M) if depth_at(t, m.start()) == 0]
    if len(defs) != 1: return None, f"MODEL_DEFS_{len(defs)}"
    qual = "::".join(n for n, _ in chain)
    cls = [n for n, k in chain if k == "class"]
    om = [m for m in re.finditer(r"^[ \t]*(class|struct)\s+" + re.escape(cls[-1]) + r"\b[^;()]*?\{", sc, re.M)] if cls else []
    if len(om) > 1: return None, "OUTER_MODELLED_TWICE"
    if om:
        # the innermost outer class is modelled in the row: declare C inside it and define C with a qualified class-head in place
        if om[0].start() > defs[0].start(): return None, "OUTER_MODEL_AFTER_SELF_MODEL"
        if fwd_any(sc, C): return None, "FORWARD_DECL_WITH_MODELLED_OUTER"
        key = defs[0].group(1); okey = om[0].group(1)
        ins = om[0].end(); nt = t[:ins] + (f" public: {key} {C}; private:" if okey == "class" else f" {key} {C};") + "   // NF502 scope route: the nested class (PDB scope)\n" + t[ins:]
        sh = len(nt) - len(t)
        hs = defs[0].start() + sh; m2 = re.compile(r"(class|struct)\s+" + re.escape(C) + r"\b").search(nt, hs)
        nt = nt[:m2.start()] + f"{key} {qual}::{C}" + nt[m2.end():]
        be = block_end(nt, nt.index("{", m2.start()) + 1); semi = re.match(r"\s*;", nt[be:])
        if not semi: return None, "MODEL_NOT_TERMINATED"
        me = be + semi.end(); alias = f"typedef {qual}::{C} {C};"
        nt = nt[:me] + "\n" + alias + nt[me:]
        ws = m2.start(); we = nt.index(alias, ws)
        return qualify(nt[:ws], C, qual) + nt[ws:we] + qualify(nt[we:], C, qual), ""
    for n, k in chain:
        if k == "class":
            if re.search(r"\b" + re.escape(n) + r"\b", sc): return None, f"OUTER_CLASS_NAMED_IN_ROW {n}"
        else:
            hits = [m for m in re.finditer(r"\b" + re.escape(n) + r"\b", sc)]
            if any(not (re.search(r"namespace\s*$", sc[:m.start()]) or sc[m.end():m.end() + 2] == "::") for m in hits):
                return None, f"SCOPE_NAME_IN_ROW {n}"
    d = defs[0]; be = block_end(t, d.end()); semi = re.match(r"\s*;", t[be:])
    if not semi: return None, "MODEL_NOT_TERMINATED"
    me = be + semi.end()
    model = t[d.start():me]
    if re.match(r"[ \t]*(class|struct)\s+" + re.escape(C) + r"\s*:\s*", model) is None and not re.match(r"[ \t]*(class|struct)\s+" + re.escape(C) + r"\s*\{", model):
        pass  # a base list is fine (bases stay at global scope and resolve from inside the namespace)
    def enclose(body):
        o, c = "", ""
        for n, k in chain:
            if k == "ns": o += f"namespace {n} {{ "; c = " }" + c
            else: o += f"class {n} {{ public: "; c = " };" + c
        return o + "\n" + body + "\n" + c.strip() + "\n"
    alias = (f"using {qual}::{C};" if "class" not in kinds else f"typedef {qual}::{C} {C};")
    note = f"// NF502 scope route: {C} lives in {qual} (the PDB spelling's scope)\n"
    # NF505 (F504-6, 0x00AEE940): an elaborated type specifier `class X` / `struct X` inside the moved model would DECLARE N::X; when X is
    # not declared at global scope before the model, a global forward declaration `class X;` goes in front of the chain, so the
    # parameter keeps naming the global X (the PDB spelling's `PAV<X>@@`)
    pre_ = strip_comments(t[:d.start()]); fwd_ = []
    for em in re.finditer(r"\b(class|struct)\s+([A-Za-z_]\w*)\s*[*&]", strip_comments(model)):
        X_ = em.group(2)
        if X_ == C or X_ in fwd_: continue
        if not re.search(r"^[ \t]*(class|struct)\s+" + re.escape(X_) + r"\b", pre_, re.M): fwd_.append(em.group(1) + " " + X_)
    lead_ = "".join(f"{x};   // NF505: global forward declaration (the moved model's elaborated `{x}` names the global type)\n" for x in fwd_)
    nt = t[:d.start()] + note + lead_ + enclose(model) + alias + "\n" + t[me:]
    # forward declarations at top level move into the chain
    fw = [m for m in re.finditer(r"^([ \t]*)(class|struct)\s+" + re.escape(C) + r"\s*;", strip_comments(nt), re.M) if depth_at(nt, m.start()) == 0]
    for m in reversed(fw):
        nt = nt[:m.start()] + enclose(f"{m.group(2)} {C};").replace("\n", " ").strip() + " " + alias + nt[m.end():]
    # qualify unqualified C:: (out-of-line definitions); skip inside the wrapped model itself
    ws = nt.index(note); we = nt.index(alias, ws)
    return qualify(nt[:ws], C, qual) + nt[ws:we] + qualify(nt[we:], C, qual), ""
def fwd_any(sc, C):
    return bool(re.search(r"(class|struct)\s+" + re.escape(C) + r"\s*;", sc))
def qualify(seg, C, qual):
    """unqualified `C::` -> `qual::C::` in code only (comments untouched)"""
    sc = strip_comments(seg); outp, last = [], 0
    for m in re.finditer(r"(?<![\w:])" + re.escape(C) + r"::", sc):
        outp.append(seg[last:m.start()] + f"{qual}::{C}::"); last = m.end()
    return "".join(outp) + seg[last:]

ACC = {"A": "private", "I": "protected", "Q": "public"}
def access_edit(t, C, member, old_tail, new_tail):
    """'' when the tails are equal (digits aside); a label insert when only the non-virtual access letter differs."""
    if re.sub(r"\d", "#", old_tail) == re.sub(r"\d", "#", new_tail): return t, ""
    if not (old_tail[:1] in ACC and new_tail[:1] in ACC and re.sub(r"\d", "#", old_tail[1:]) == re.sub(r"\d", "#", new_tail[1:])): return None, "TAIL_RETYPE"
    lab = ACC[new_tail[0]]
    sc = strip_comments(t)
    d = [m for m in re.finditer(r"^[ \t]*(class|struct)\s+" + re.escape(C) + r"\b[^;{()]*\{", sc, re.M) if depth_at(t, m.start()) == 0]
    if len(d) != 1: return None, "MODEL_DEFS"
    s0, e0 = d[0].end(), block_end(t, d[0].end())
    decl = list(re.finditer(r"^([ \t]*)[^\n;{}]*\b" + re.escape(member) + r"\s*\([^;{]*\)[^;{]*;[^\n]*$", sc[s0:e0], re.M))
    if len(decl) != 1: return None, f"ACCESS_DECLS_{len(decl)}"
    m = decl[0]; i0, i1 = s0 + m.start(), s0 + m.end()
    return t[:i0] + f"{m.group(1)}{lab}:   // NF502: the PDB access letter {new_tail[0]}\n" + t[i0:i1] + f"\n{m.group(1)}public:" + t[i1:], ""

def finish(t, new, why):
    if re.search(r"^//\s*Leaf:", t, re.M): t = re.sub(r"^//\s*Leaf:.*$", "// Leaf: " + new, t, count=1, flags=re.M)
    else:   # land_scripted reads the self's Leaf line: put it after the leading comment block (before the first code line)
        ls = t.split("\n"); k = 0
        while k < len(ls) and ls[k].startswith("//"): k += 1
        ls.insert(k, "// Leaf: " + new); t = "\n".join(ls)
    return t.rstrip("\n") + f"\n// Naming (NF502 scope route, R499-5): {why}\n"

res = []
def chain_of(scopes_new, k_old):
    extra = scopes_new[k_old:]
    return [(n, "class" if n in STRUCTS else "ns") for n in reversed(extra)]
for e in csv.DictReader(open(ef), delimiter="\t"):
    a, old, new, route = e["target"], e["old"], e["new"], e["route"]
    def skip(why): res.append((a, a, "self", "SKIP", why))
    if a not in ent: skip("NOT_LANDED"); continue
    src = open(f"{R}/rebuild/src/compiled/{ent[a]['Source']}", encoding="utf-8").read()
    pn = parse(new)
    if not pn: skip("PDB_UNPARSED"); continue
    if not all(new in s for s in SETS): skip("ID_NOT_BOTH_PDB"); continue
    if route == "alloc":
        m = re.match(r"^\?Alloc@(\w+)@((?:\w+@)+)@SIPAVCTCBase@@AAVCThing@@@Z$", new)
        mo = re.match(r"^\?(\w+)_Alloc@@YI", old)
        if not m or not mo or mo.group(1) != m.group(1): skip("ALLOC_FORM"); continue
        X, scm = m.group(1), m.group(2)
        ov = {s for st in SETS for s in st if s.startswith(f"?Alloc@{X}@{scm}@")}
        if len(ov) != 1: skip(f"ALLOC_OVERLOADS_{len(ov)}"); continue
        mc = re.search(r"constructor @ 0x([0-9A-Fa-f]{8})", src) or re.search(r"\b" + X + r"\s*\([^)]*\)\s*;\s*//\s*0x([0-9A-Fa-f]{8})", src)
        if not mc: skip("ALLOC_CTOR_ADDR"); continue
        cr = REC.get(mc.group(1).lower(), {}); cself = cr.get("self_leaf") or ""
        want = f"??0{X}@{scm}@QAE@AAVCThing@@@Z"
        if cself != want or cr.get("status") != "agree_pdb": skip(f"ALLOC_CTOR_SELF {cr.get('status')} {cself[:70]} (want agree_pdb {want[:70]})"); continue
        tst = open(f"{R}/rebuild/tests/{ent[a]['TestSource']}", encoding="utf-8", errors="replace").read() if ent[a].get("TestSource") else ""
        if re.search(r"\b" + X + r"_Alloc\b", tst): skip("ALLOC_TEST_NAMES_X_ALLOC"); continue
        if re.search(r"\bstruct\s+(CThing|CTCBase)\b", src): skip("ALLOC_STRUCT_KEY"); continue
        d = list(re.finditer(r"^([^\n;{}()#/]*?)\b__fastcall\s+" + X + r"_Alloc\s*\(\s*([^()]*?)\s*\b(\w+)\s*\)\s*\{", src, re.M))
        if len(d) != 1: skip(f"ALLOC_DEFS_{len(d)}"); continue
        d = d[0]; pname = d.group(3)
        if not d.group(2).strip().endswith("*"): skip("ALLOC_PARAM"); continue
        be = block_end(src, d.end()); body = src[d.end():be - 1]
        nb, k = re.subn(r"\breturn\s+new\b", "return (CTCBase*)new", body)
        if k != 1: skip("ALLOC_BODY"); continue
        cdecl = list(re.finditer(r"^([ \t]*)" + X + r"\s*\(\s*([^()]*?)\s*\*\s*(\w*)\s*\)\s*;", src, re.M))
        if len(cdecl) != 1: skip(f"ALLOC_CTOR_DECLS_{len(cdecl)}"); continue
        t = src[:d.start()] + f"CTCBase* __fastcall {X}::Alloc(CThing& {pname})\n{{" + nb + "}" + src[be:]
        c0 = cdecl[0]; i0 = t.index(c0.group(0))
        t = t[:i0] + f"{c0.group(1)}{X}(CThing& {c0.group(3) or 'owner'});   // NF502: the constructor's own self {want}; was {c0.group(2).strip()}*" + t[i0 + len(c0.group(0)):]
        cd = [mm for mm in re.finditer(r"^[ \t]*(class|struct)\s+" + X + r"\b[^;{()]*\{", t, re.M) if depth_at(t, mm.start()) == 0]
        if len(cd) != 1: skip(f"MODEL_DEFS_{len(cd)}"); continue
        if len(re.findall(r"\b" + X + r"\s*\(", t[cd[0].end():block_end(t, cd[0].end())])) != 1: skip("ALLOC_CTORS"); continue
        ce = block_end(t, cd[0].end()) - 1
        t = t[:ce] + f"public:\n    static CTCBase* __fastcall Alloc(CThing& {pname});   // NF502: the PDB static member\n" + t[ce:]
        fw = ("" if re.search(r"\bclass\s+CThing\b", t) else "class CThing;\n") + ("" if re.search(r"\bclass\s+CTCBase\b", t) else "class CTCBase;\n")
        if fw: t = t[:cd[0].start()] + fw + t[cd[0].start():]
        t, why = wrap(t, X, chain_of(pn[1], 1))
        if why: skip(why); continue
        open(f"{out}/rows/{a}.cpp", "w", encoding="utf-8").write(finish(t, new, f"{X}_Alloc -> the PDB static member {'::'.join(reversed(pn[1]))}::Alloc(CThing&) returning CTCBase*; constructor declaration = its self {want}; body bytes kept"))
        res.append((a, a, "self", "GEN", "alloc+scope")); continue
    po = parse(old)
    if not po or not po[1]: skip("SELF_NO_CLASS_SCOPE (a flatten, not a scope add)"); continue
    if po[0] != pn[0] or pn[1][:len(po[1])] != po[1] or len(pn[1]) <= len(po[1]): skip("RESCOPE (another class or member)"); continue
    if len(po[1]) != 1: skip("SELF_NESTED_MODEL"); continue
    C = po[1][0]; member = po[0]
    if member.startswith("?"): skip("SPECIAL_MEMBER"); continue
    t, why = access_edit(src, C, member, po[2], pn[2])
    if why: skip(why); continue
    t, why = wrap(t, C, chain_of(pn[1], 1))
    if why: skip(why); continue
    open(f"{out}/rows/{a}.cpp", "w", encoding="utf-8").write(finish(t, new, f"{C} moved into {'::'.join(reversed(pn[1][1:]))} from the PDB spelling (was {old}); body unchanged"))
    res.append((a, a, "self", "GEN", "scope" + ("+access" if t.count("NF502: the PDB access letter") else "")))
if CALLERS:
    for c in csv.DictReader(open(CALLERS), delimiter="\t"):
        a, old, new, u = c["caller"], c["old"], c["new"], c["unit"]
        po, pn = parse(old), parse(new)
        if a not in ent or not po or not pn or not po[1]: res.append((a, u, "caller", "SKIP", "CALLER_UNPARSED")); continue
        src = open(f"{R}/rebuild/src/compiled/{ent[a]['Source']}", encoding="utf-8").read()
        p0 = f"{out}/rows/{a}.cpp"
        if os.path.exists(p0): src = open(p0, encoding="utf-8").read()
        t, why = wrap(src, po[1][0], chain_of(pn[1], 1))
        if why: res.append((a, u, "caller", "SKIP", why)); continue
        open(p0, "w", encoding="utf-8").write(t.rstrip("\n") + f"\n// Naming (NF502 scope route, caller of {u}): {po[1][0]} moved into its PDB scope so the call binds {new}\n")
        res.append((a, u, "caller", "GEN", "scope caller"))
open(out + "/GEN.tsv", "w").write("address\tunit\trole\tverdict\treason\n" + "".join("\t".join(r) + "\n" for r in res))
import collections
print(collections.Counter((r[2], r[3], r[4].split(" ")[0]) for r in res))
