#!/usr/bin/env python3
"""prescreen500.py (NF500): prescreen499 + `--stream B` (the RTTI member renames: the fresh record is rtti_identified with rtti == the
target and the self unchanged, instead of split_fixable) + the HP5 / HP6 stay-off rows (coordinator 2026-11-29).
NF499 pre-screen (no compiles) of the stream-E member_rename pool (SCREEN_BE.tsv), recomputed at the working tree.
usage: S=... python3 prescreen499.py <SCREEN_BE.tsv> <rec.json (ns498 --dump-rec, fresh)> <out dir> [--stream E]
Writes <out>/PRESCREEN.tsv (one line per target), <out>/self_edit.tsv (rank489 input) and <out>/rank/ (rank489 output), and prints counts.
Per target, in order (the first hold wins; `route` names the generator route when no hold applies):
  stale        the fresh tracker record is no longer split_fixable with the same self / PDB spelling
  stay_off     an HP4 stay-off row (BRIEF), or a live lane lock not ours (HP4 / any agent), or an open COORDINATION claim naming it
  t3           a T3_PORT_QUEUE line names the target in column 2 or its unit column (land_scripted holds it)
  thin         the self row is an Option S thin row / includer, or another landed source / test #includes the self's file
  shape        not a member rename: c_symbol / compiler name / rename (another member name in the same scope: identity, R497-1) /
               other (wrong class, missing scope, template-argument spelling, flatten under another free name)
  identity     the PDB sets do not hold exactly ONE symbol for the target's Class::Method (an overload choice made by a binder is not a
               name source, R497-1), or the old self spelling is itself a PDB name (OLDPDB: split_pdb_multi work)
  family       a retype position whose family has no ruled route (class-type R491-4, enum, by-value class, ptr->val, wchar R495-W,
               scalar<->class, PARAMCOUNT / CONV / NAME): T3 family line
  two_edit     a retype row that also changes access / static / virtual (two routes on one row: generator gap, counted)
  header       a rebuild/include header names the member identifier inside the target class with the OLD parameter / return type
               (R491-1 text screen; HP4's lane)
routes: access (access_fix --unit-self; `virtual` adds need R484-1), sr491 (ptr2ref / ptr2cref / cv / int positions), flatten (flatten_pilot)."""
import sys, os, re, json, glob, csv, subprocess, collections
A = sys.argv; R = "/home/user/FableDecomp"; S = os.environ["S"]; HERE = os.path.dirname(os.path.abspath(__file__))
screen, recp, out = A[1], A[2], A[3]; stream = A[A.index("--stream") + 1] if "--stream" in A else "E"
os.makedirs(out, exist_ok=True)
rec = json.load(open(recp))
rows = [l.split("\t") for l in open(screen).read().splitlines()[1:]]
rows = [r for r in rows if r[1] == stream and r[2] == "member_rename"]
# PDB sets
sets = {}
for k, fn in (("egor", "egor_pdb_names.tsv"), ("fablewin", "fablewin_pdb_names.tsv")):
    sets[k] = {l.split("\t")[1] for l in open(f"{R}/ghidra_out/{fn}", encoding="utf-8", errors="replace").read().splitlines() if "\t" in l}
sets["egod"] = {l.split("\t")[0] for l in open(f"{R}/ghidra_out/egod_carved_names.tsv", encoding="utf-8", errors="replace").read().splitlines()
                if l and not l.startswith("#")}
allp = sets["egor"] | sets["fablewin"] | sets["egod"]
def mprefix(sym):
    """`?Method@Scope@@` (the qualified-name part of a mangled member / free function), or None"""
    m = re.match(r"^(\?(?:\?\$|\?)?[^@]*@(?:[^@]+@)*@)", sym)
    return m.group(1) if m else None
by_prefix = collections.defaultdict(set)
for s in allp:
    p = mprefix(s)
    if p: by_prefix[p].add(s)
# stay-off, locks, claims, T3
STAY = {x.lower() for x in """00BF8810 00BF6530 00BF65B0 00BF8030 0042D9E0 00630350 006E7A60 006E70A0 004AB170 00A67410 00A67860 00A67950
 00A67A20 009F40A0 009F3B00 00A02140 00A62E40 00A02170 00A028B0 008F5FA0 009D52D0 0081E810 009D5970 004FE2A0 007EA290
 00507C30 00A677D0 00A67480 009FCCF0 009FCD10 00A673E0 00A67420 00A67460 00A674B0 00A67730 00A67770 00A67DA0 009F33E0
 009F36E0 009D5440 009F2F60 004AAAF0 004AAB10 004AAB30 004AABB0 004AABD0 004AABF0""".split()}   # + HP6 (coordinator note to NF500)   # + HP4 landed / HP5 rows (coordinator 2026-11-29)
def lock_of(a):
    o = f"{S}/w22/nflocks/{a}/owner"
    if not os.path.exists(o): return ""
    w = open(o).read().strip(); return "" if w in ("released", "NF518", "") else w
claims = set()
newest = {}
for l in open(f"{R}/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv", encoding="utf-8", errors="replace").read().splitlines():
    f = l.split("\t")
    if len(f) > 4: newest[(f[1], f[2])] = l
for l in newest.values():
    if l.split("\t")[4] not in ("done", "released"): claims |= {x.lower() for x in re.findall(r"0x([0-9a-fA-F]{8})", l)} | set(re.findall(r"\b([0-9a-f]{8})\b", l.lower()))
t3 = collections.defaultdict(list)
for i, l in enumerate(open(f"{R}/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:], 2):
    q = l.split("\t")
    if len(q) < 2: continue
    xs = {q[1].lower().replace("0x", "").strip()} | {x.lower() for x in re.findall(r"0x([0-9a-fA-F]{8})", q[1] + " " + (q[2] if len(q) > 2 else ""))}
    for x in xs: t3[x].append(f"{q[0]}:{i}")
# landed rows, includers
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read()
ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower().replace("0x", "")
    if a and kv.get("Source"): ent[a] = kv
incl = collections.Counter()
for p in glob.glob(f"{R}/rebuild/src/compiled/**/*.cpp", recursive=True) + glob.glob(f"{R}/rebuild/tests/**/*.cpp", recursive=True):
    try: t = open(p, encoding="utf-8", errors="replace").read()
    except OSError: continue
    for m in re.finditer(r'#include\s+"(?:\.\./)+src/compiled/([^"]+)"', t): incl[m.group(1)] += 1
# shapes (shape499 logic)
sys.path.insert(0, HERE)
sh_p = subprocess.run(["python3", f"{HERE}/shape499.py", screen, f"{out}/shape.tsv", stream], capture_output=True, text=True)
shape = {l.split("\t")[0]: l.split("\t") for l in open(f"{out}/shape.tsv").read().splitlines()[1:]}
# rank489 input for access / retype shapes
with open(f"{out}/self_edit.tsv", "w") as o:
    o.write("address\tclass\tpdb_sets\tlanded_self\tpdb_candidate\tretail_vftable_slots\tsource\n")
    for r in rows:
        a, tgt, slf = r[0], r[3], r[4]
        p = mprefix(tgt); n = len(by_prefix.get(p, ())) if p else 0
        cls = "signature_unique" if n == 1 else f"overloads_{n}"
        ins = [k for k in ("egor", "fablewin", "egod") if tgt in sets[k]]
        o.write(f"{a}\t{cls}\t{'both' if 'egor' in ins and 'fablewin' in ins else '+'.join(ins) or 'none'}\t{slf}\t{tgt}\t\t{ent.get(a, {}).get('Source', '')}\n")
# rank489 only reads signature_unique / both: run it on a copy with every row forced, keep our own class / sets columns
tmp = f"{out}/self_edit_forced.tsv"
with open(tmp, "w") as o:
    ls = open(f"{out}/self_edit.tsv").read().splitlines()
    o.write(ls[0] + "\n")
    for l in ls[1:]:
        f = l.split("\t"); f[1] = "signature_unique"; f[2] = "both"; o.write("\t".join(f) + "\n")
subprocess.run(["python3", f"{HERE}/rank489.py", tmp, f"{out}/rank"], capture_output=True, text=True)
rank = {r["address"]: r for r in csv.DictReader(open(f"{out}/rank/rows.tsv"), delimiter="\t")}
se = {r["address"]: r for r in csv.DictReader(open(f"{out}/self_edit.tsv"), delimiter="\t")}
OKFAM = re.compile(r"^(?:ret )?(?:ptr->ref same type|ptr class-key / cv only|ref class-key / cv only|val class-key / cv only|"
                   r"(?:ptr|ref|val) integer .*)$")
hdr_files = glob.glob(f"{R}/rebuild/include/**/*.h", recursive=True)
hdr_text = {}
def hdr_old_decl(klass, meth, old_types):
    """R491-1 text screen: a header that names `meth(` inside `class klass` with an old differing type on that line"""
    hits = []
    for p in hdr_files:
        if p not in hdr_text:
            try: hdr_text[p] = open(p, encoding="utf-8", errors="replace").read()
            except OSError: hdr_text[p] = ""
        t = hdr_text[p]
        if not re.search(r"\b(?:class|struct)\s+" + re.escape(klass) + r"\b", t) or not re.search(r"\b" + re.escape(meth) + r"\s*\(", t): continue
        for m in re.finditer(r"^[^\n]*\b" + re.escape(meth) + r"\s*\([^\n]*$", t, re.M):
            line = m.group(0)
            if any(ot and re.search(re.escape(ot).replace(r"\ ", r"\s*"), line) for ot in old_types): hits.append(os.path.relpath(p, R)); break
    return hits
res = collections.Counter(); outl = []
for r in rows:
    a, tgt, slf, klass = r[0], r[3], r[4], (r[5] if len(r) > 5 else "")
    cur = rec.get(a, {}); sh = shape.get(a, ["", "", "other", ""])[2]; det = shape.get(a, ["", "", "", ""])[3]
    rk = rank.get(a, {}); s_ = se[a]
    hold, route, why = "", "", ""
    src = ent.get(a, {}).get("Source", "")
    fresh = (cur.get("status") == "split_fixable" and cur.get("pdb_spelling") == tgt) if stream != "B" else (cur.get("status") == "rtti_identified" and cur.get("rtti") == tgt)
    if not fresh or cur.get("self_leaf") != slf:
        hold, why = "stale", f"now {cur.get('status')} self {cur.get('self_leaf', '')[:60]}"
    elif a in STAY or lock_of(a) or a in claims:
        hold, why = "stay_off", "HP4 stay-off row" if a in STAY else (f"lock {lock_of(a)}" if lock_of(a) else "open claim")
    elif t3.get(a):
        hold, why = "t3", ",".join(t3[a][:3])
    elif not src or incl.get(src) or "Option S" in open(f"{R}/rebuild/src/compiled/{src}", encoding="utf-8", errors="replace").read():
        hold, why = "thin", "no landed source" if not src else ("included by another landed file" if incl.get(src) else "Option S row")
    elif sh in ("c_symbol", "compiler", "rename", "other"):
        hold, why = "shape", f"{sh}: {det}"[:160]
    elif s_["class"] != "signature_unique" and sh != "flatten":
        hold, why = "identity", f"{s_['class']} for the target's Class::Method in the PDB sets"
    elif slf in allp:
        hold, why = "identity", "OLDPDB: the old self spelling is itself a PDB name"
    elif s_["pdb_sets"] in ("none",):
        hold, why = "identity", "target in no PDB set"
    elif sh == "flatten":
        route = "flatten"
    elif sh == "access":
        route = "access"
    else:   # retype
        fams = [f.strip() for f in rk.get("families", "").split("|") if f.strip()]
        cl = rk.get("class", "")
        if cl != "TYPES_ONLY" and any(x in cl for x in ("PARAMCOUNT", "CONV", "NAME")): hold, why = "family", cl
        elif not fams: hold, why = "family", f"no differing position parsed ({cl})"
        elif not all(OKFAM.match(f) or f in ("ptr->ref other type",) and False for f in fams):
            bad = [f for f in fams if not OKFAM.match(f)]
            hold, why = "family", " | ".join(sorted(set(bad)))[:160]
        elif "ACCESS" in cl: hold, why = "two_edit", f"{cl}: {rk.get('families', '')}"
        else: route = "sr491"
    if not hold and route in ("sr491", "access"):
        # R491-1 text screen of the old types at the differing positions
        meth = re.match(r"^\?([^@?]+)@", tgt); meth = meth.group(1) if meth else ""
        olds = [d.split(": ", 1)[1].split(" -> ")[0] for d in rk.get("diffs", "").split(" ; ") if ": " in d and " -> " in d]
        olds = [re.sub(r"\b(class|struct|enum|union)\s+", "", o).strip() for o in olds]
        h = hdr_old_decl(klass or "", meth, olds) if meth and klass and olds else []
        if h: hold, why = "header", "old type on a header declaration line: " + ",".join(h[:2])
    wchar = "_W" in tgt
    pdbset = s_["pdb_sets"]
    res[hold or ("route:" + route)] += 1
    outl.append("\t".join([a, klass, sh, hold or "READY", route, why, rk.get("class", ""), rk.get("families", ""), pdbset,
                           "wchar" if wchar else "", src, slf, tgt]))
open(f"{out}/PRESCREEN.tsv", "w").write("target\tklass\tshape\tverdict\troute\treason\trank_class\tfamilies\tpdb_sets\tflags\tsource\told\tnew\n" +
                                        "".join(l + "\n" for l in outl))
print(len(rows), dict(res.most_common()))
