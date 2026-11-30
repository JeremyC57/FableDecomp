#!/usr/bin/env python3
"""famcast500.py <PRESCREEN.tsv> <rank rows.tsv> <out.tsv>: measure (no compiles) how many `family` holds (a retype position with no ruled
route) are pointer / reference class swaps that the R499-4 cast covers: a pointer / reference to the row's local model of a PDB class (or of
a class derived from it) where the PDB signature names that class. Per differing position, a sub-shape:
  cast_same       old and new name the same class, indirection kept or ptr<->ref (`(P*)&x` / `*x` with no adjustment)
  cast_derived    old class derives from the new one at offset 0 (ghidra_out/rtti_bases.tsv: new in old's bases @0)
  cast_base       new class derives from old at offset 0 (a downcast: covered only if the row's model is the derived class; per row)
  standin_model   old is a stand-in spelling (STANDIN pattern, `_<hex>`, ...Methods / _Retail / `T`) : needs a per-row check that it models
                  the new class (counted as candidate)
  void_ptr        old is void* / an integer pointer: not a class model (not R499-4)
  other_class     old and new are unrelated real classes: an identity / type question, not a cast
  scalar_to_class, enum, fnptr, by_value, other: not pointer / reference class swaps
A row is COVERED when every differing position is cast_same / cast_derived (and the rest of the row's differences are already-ruled
families: ptr->ref same type, class-key / cv, integer); CANDIDATE when some position is standin_model / cast_base and none is uncovered."""
import sys, csv, re, collections
R = "/home/user/FableDecomp"
pre, rkp, outp = sys.argv[1:4]
rk = {r["address"]: r for r in csv.DictReader(open(rkp), delimiter="\t")}
bases = collections.defaultdict(set)
for r in csv.DictReader(open(f"{R}/ghidra_out/rtti_bases.tsv"), delimiter="\t"):
    c = r["class"].split("::")[-1]
    for b in (r.get("all") or "").split(";"):
        if b.endswith("@0"): bases[c].add(b[:-2].split("::")[-1])
PDBT = {l.split("\t")[1].split("::")[-1] for l in open(f"{R}/ghidra_out/struct_layouts_egor.tsv", encoding="utf-8", errors="replace") if l.startswith("@STRUCT\t")} | set(bases)
STAND = re.compile(r"_[0-9a-fA-F]{6,8}\b|Methods\b|_Retail\b|^T$|^S$|Native\b|Unproven|Stub\b|Proxy\b")
OKFAM = re.compile(r"^(?:ret )?(?:ptr->ref same type|ptr class-key / cv only|ref class-key / cv only|val class-key / cv only|(?:ptr|ref|val) integer .*)$")
def parse(t):
    t = t.strip(); t = re.sub(r"\b(class|struct|union|enum)\s+", "", t); t = t.replace(" const", "").replace("const ", "").strip()
    ind = "&" if t.endswith("&") else ("*" if t.endswith("*") else "")
    base = t.rstrip("&* ").strip()
    return ind, base
def sub(o, n):
    if "(" in o or "(" in n: return "fnptr"
    io, bo = parse(o); i_n, bn = parse(n)
    if re.search(r"\benum\b", o + " " + n): return "enum"
    if not io or not i_n:
        if not io and not i_n: return "by_value"
        return "scalar_to_class" if re.match(r"^(float|double|int|long|short|char|unsigned|bool|__int64)", bo) else "by_value"
    if bo in ("void",) or re.match(r"^(unsigned |signed )?(char|short|int|long|__int64)$", bo): return "void_ptr"
    lo, ln = bo.split("::")[-1], bn.split("::")[-1]
    if lo == ln: return "cast_same"
    if ln in bases.get(lo, ()): return "cast_derived"
    if lo in bases.get(ln, ()): return "cast_base"
    if STAND.search(lo): return "standin_model"
    return "other_class" if lo in PDBT else "madeup_model"
rows = [r for r in csv.DictReader(open(pre), delimiter="\t") if r["verdict"] == "family"]
pos_c, row_c, fam_c = collections.Counter(), collections.Counter(), collections.Counter()
out = ["target\tklass\tverdict\tpositions"]
for r in rows:
    k = rk.get(r["target"], {})
    diffs = [d for d in k.get("diffs", "").split(" ; ") if ": " in d and " -> " in d]
    fams = [f.strip() for f in r["families"].split("|") if f.strip()]
    subs = []
    for d in diffs:
        o, n = d.split(": ", 1)[1].split(" -> ", 1)
        s = sub(o, n)
        # positions whose own family is already ruled (ptr->ref same type, class-key / cv, integer) count as ruled
        if s == "cast_same" and parse(o)[0] == parse(n)[0]: s = "ruled"
        subs.append(s)
    if not diffs: subs = ["unparsed:" + (k.get("class") or r.get("rank_class") or "?")]
    for s in subs: pos_c[s] += 1
    bad = [s for s in subs if s not in ("ruled", "cast_same", "cast_derived", "standin_model", "cast_base", "madeup_model")]
    v = "UNCOVERED" if bad else ("CANDIDATE" if any(s in ("standin_model", "cast_base", "madeup_model") for s in subs) else "COVERED")
    row_c[v] += 1
    if v == "UNCOVERED": fam_c[" + ".join(sorted(set(bad)))] += 1
    out.append(f"{r['target']}\t{r['klass']}\t{v}\t{' | '.join(subs)}")
open(outp, "w").write("\n".join(out) + "\n")
print("rows", len(rows), dict(row_c)); print("positions", dict(pos_c.most_common())); print("uncovered by blocking sub-shape", dict(fam_c.most_common()))
