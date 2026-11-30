#!/usr/bin/env python3
"""alloc500.py (NF500, R499-2 re-emit): alloc499 + the constructor declaration respelled to the constructor's own tracker self (the
row declared X(P*) with the stand-in parameter type P while the self is ??0X@@QAE@AAVCThing@@@Z: a constructor split no table line showed).
Only the self form `??0X@@QAE@AAVCThing@@@Z` is respelled: the declaration becomes `X(CThing& owner)` and the call passes the reference
(a reference is passed as the pointer it binds: the pushed value is the same register); any other self form is a SKIP. GEN.tsv gains
the column ctor_self.
alloc499.py <out dir> <entries.tsv>: the NF499 `alloc` route (gen only, no compile). The generated factory family (one of 338 bodies of
the shape `X* __fastcall X_Alloc(P* owner) { return new X(<owner expr>); }`, retail `push esi ; push N ; mov esi,ecx ; call operator new ;
... call X::X ; ret`) becomes the PDB static member `static CTCBase* __fastcall X::Alloc(CThing& owner)` (`?Alloc@X@@SIPAVCTCBase@@AAVCThing@@@Z`).
ABI: both take the owner in ecx and return eax; a reference parameter is passed as the pointer it was; the retail body returns the new
block unadjusted, so the CTCBase* return is the pointer (C-style cast, no adjustment). The constructor call keeps its HEAD binding: every use
of the parameter becomes `((P*)&owner)`, so the callee spelling and the pushed value do not move (objgate proves it).
entries.tsv: target, old, new (header line). Writes <out>/rows/<addr>.cpp and <out>/GEN.tsv (address, verdict GEN / SKIP, old, new, reason).
Declines: the target is not the global-class `SIPAVCTCBase@@AAVCThing@@@Z` form (a class inside a namespace moves its constructor's
binding: hold), the row is not exactly one `X* __fastcall X_Alloc(P name)` definition with one local `class|struct X {` model, CThing /
CTCBase are declared `struct` in the row (class key would change the mangling), the test names X_Alloc."""
import sys, os, re, csv
R = "/home/user/FableDecomp"
out, ef = sys.argv[1:3]; os.makedirs(out + "/rows", exist_ok=True)
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a and kv.get("Source"): ent[a] = kv
def block_end(t, i):
    d = 1
    while d and i < len(t):
        d += {"{": 1, "}": -1}.get(t[i], 0); i += 1
    return i
# identity (NF499, advisor): a factory's name must not rest on the binder (RegisterTCs, R497-1) or on its own manifest label alone
import json
sets = {}
for k, fn in (("egor", "egor_pdb_names.tsv"), ("fablewin", "fablewin_pdb_names.tsv")):
    sets[k] = {l.split("\t")[1] for l in open(f"{R}/ghidra_out/{fn}", encoding="utf-8", errors="replace").read().splitlines() if "\t" in l}
REC = json.load(open(os.environ.get("REC500", os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "work/trk_pre/rec.json"))))
rtti = {}
for l in open(f"{R}/ghidra_out/labels_rtti_port.tsv", encoding="utf-8", errors="replace"):
    q = l.rstrip("\n").split("\t")
    if len(q) > 1: rtti.setdefault(q[0].lower().replace("0x", "").zfill(8), set()).add(q[1])
def identity(a, X, new, src):
    """'' when proven, else the hold reason. Basis: the exact symbol in BOTH PDB sets, ONE ?Alloc@X@@ symbol in the sets, and the constructor
    the body calls (its address from the row's own comment) reads agree_pdb as ??0X@@... in the tracker (or RTTI-labels ??0X@@)."""
    if not (new in sets["egor"] and new in sets["fablewin"]): return "identity: the symbol is not in both PDB name sets (one-set: registered best guess candidate)"
    ov = {s for k in ("egor", "fablewin") for s in sets[k] if s.startswith(f"?Alloc@{X}@@")}
    if len(ov) != 1: return f"identity: {len(ov)} ?Alloc@{X}@@ symbols in the PDB sets"
    m = re.search(r"constructor @ 0x([0-9A-Fa-f]{8})", src) or re.search(r"\b" + X + r"\s*\([^)]*\)\s*;\s*//\s*0x([0-9A-Fa-f]{8})", src)
    if not m: return "identity: the constructor's address is not in the row"
    c = m.group(1).lower(); r = REC.get(c, {})
    if r.get("status") == "agree_pdb" and (r.get("self_leaf") or "").startswith(f"??0{X}@@"): return ""
    if any(x.startswith(f"??0{X}@@") for x in rtti.get(c, ())): return ""
    return f"identity: the constructor 0x{c} reads {r.get('status')} {(r.get('self_leaf') or '')[:40]} (not agree_pdb ??0{X}@@)"
res = []
for e in csv.DictReader(open(ef), delimiter="\t"):
    a, old, new = e["target"], e["self_leaf"], e["rtti_pdb_spelling"]
    def skip(why): res.append((a, "SKIP", old, new, why))
    m = re.match(r"^\?Alloc@([A-Za-z_]\w*)@@SIPAVCTCBase@@AAVCThing@@@Z$", new)
    mo = re.match(r"^\?([A-Za-z_]\w*)_Alloc@@YI", old)
    if not m: skip("alloc: target is not ?Alloc@X@@SIPAVCTCBase@@AAVCThing@@@Z (a namespaced class moves its constructor binding)"); continue
    X = m.group(1)
    if not mo or mo.group(1) != X: skip("alloc: the old self is not X_Alloc of the target class"); continue
    src = open(f"{R}/rebuild/src/compiled/{ent[a]['Source']}", encoding="utf-8").read()
    why = identity(a, X, new, src)
    if why: skip("alloc " + why); continue
    tst = open(f"{R}/rebuild/tests/{ent[a]['TestSource']}", encoding="utf-8", errors="replace").read() if ent[a].get("TestSource") else ""
    if re.search(r"\b" + X + r"_Alloc\b", tst): skip("alloc: the row's test names X_Alloc"); continue
    if re.search(r"\bstruct\s+(CThing|CTCBase)\b", src): skip("alloc: the row declares CThing / CTCBase as struct"); continue
    d = list(re.finditer(r"^([^\n;{}()#/]*?)\b__fastcall\s+" + X + r"_Alloc\s*\(\s*([^()]*?)\s*\b(\w+)\s*\)\s*\{", src, re.M))
    if len(d) != 1: skip(f"alloc: {len(d)} definitions of {X}_Alloc"); continue
    d = d[0]; ptype, pname = d.group(2).strip(), d.group(3)
    if not ptype.endswith("*"): skip("alloc: the parameter is not a pointer"); continue
    cd = list(re.finditer(r"^[ \t]*(class|struct)\s+" + X + r"\b[^;{()]*\{", src, re.M))
    if len(cd) != 1: skip(f"alloc: {len(cd)} local models of {X}"); continue
    if re.search(r"\bAlloc\s*\(", src[cd[0].end():block_end(src, cd[0].end())]): skip("alloc: the local model already declares Alloc"); continue
    be = block_end(src, d.end()); body = src[d.end():be - 1]
    # NF500: the constructor's own self (tracker) and its one declaration in the local model
    mc = re.search(r"constructor @ 0x([0-9A-Fa-f]{8})", src) or re.search(r"\b" + X + r"\s*\([^)]*\)\s*;\s*//\s*0x([0-9A-Fa-f]{8})", src)
    cself = (REC.get(mc.group(1).lower(), {}).get("self_leaf") or "") if mc else ""
    if cself != f"??0{X}@@QAE@AAVCThing@@@Z": skip(f"alloc500: constructor self {cself[:60]} is not ??0{X}@@QAE@AAVCThing@@@Z"); continue
    cdecl = list(re.finditer(r"^([ \t]*)" + X + r"\s*\(\s*([^()]*?)\s*\*\s*(\w*)\s*\)\s*;", src, re.M))
    if len(cdecl) != 1: skip(f"alloc500: {len(cdecl)} one-pointer constructor declarations of {X} in the row"); continue
    if len(re.findall(r"\b" + X + r"\s*\(", src[cd[0].end():block_end(src, cd[0].end())])) != 1: skip("alloc500: the local model declares more than one constructor"); continue
    nb = re.sub(r"(?<![\w.>])" + re.escape(pname) + r"\b", pname, body)
    nb, k = re.subn(r"\breturn\s+new\b", "return (CTCBase*)new", nb)
    if k != 1: skip("alloc: the body is not one `return new X(...)`"); continue
    ndef = f"CTCBase* __fastcall {X}::Alloc(CThing& {pname})\n{{" + nb + "}"
    t = src[:d.start()] + ndef + src[be:]
    c0 = cdecl[0]; cnew = f"{c0.group(1)}{X}(CThing& {c0.group(3) or 'owner'});"
    i0 = t.index(c0.group(0)); e0 = t.find("\n", i0); e0 = len(t) if e0 < 0 else e0
    t = t[:i0] + cnew + t[i0 + len(c0.group(0)):e0] + f" (NF500: the constructor's own self ??0{X}@@QAE@AAVCThing@@@Z; was {c0.group(2).strip()}*)" + t[e0:]
    # the static member, public, at the end of the local model (no data member follows it, so no offset moves)
    cd = list(re.finditer(r"^[ \t]*(class|struct)\s+" + X + r"\b[^;{()]*\{", t, re.M))[0]
    ce = block_end(t, cd.end()) - 1
    t = t[:ce] + f"public:\n    static CTCBase* __fastcall Alloc(CThing& {pname});   // NF500 (alloc500): the PDB static member\n" + t[ce:]
    fw = ""
    if not re.search(r"\bclass\s+CThing\b", t): fw += "class CThing;\n"
    if not re.search(r"\bclass\s+CTCBase\b", t): fw += "class CTCBase;\n"
    if fw:
        cd = list(re.finditer(r"^[ \t]*(class|struct)\s+" + X + r"\b[^;{()]*\{", t, re.M))[0]
        t = t[:cd.start()] + fw + t[cd.start():]
    if re.search(r"^//\s*Leaf:", t, re.M): t = re.sub(r"^//\s*Leaf:.*$", "// Leaf: " + new, t, count=1, flags=re.M)
    else:
        first = t.find("\n", t.find("#pragma")) + 1 if t.startswith("#pragma") else 0
        t = t[:first] + "// Leaf: " + new + "\n" + t[first:]
    t = t.rstrip("\n") + f"\n// Naming (NF500 alloc500): {X}_Alloc -> the PDB static member {X}::Alloc(CThing&) returning CTCBase*; the constructor declaration takes the constructor\'s own self ??0{X}@@QAE@AAVCThing@@@Z (NF500); the call keeps its bytes.\n"
    open(f"{out}/rows/{a}.cpp", "w", encoding="utf-8").write(t)
    res.append((a, "GEN", old, new, "alloc500; identity: both PDB sets, one Alloc overload, constructor agree_pdb; constructor declaration = its self " + cself))
open(out + "/GEN.tsv", "w").write("address\tverdict\told\tnew\treason\n" + "".join("\t".join(r) + "\n" for r in res))
print("alloc", sum(r[1] == "GEN" for r in res), "of", len(res))
