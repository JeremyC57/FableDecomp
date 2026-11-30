#!/usr/bin/env python3
"""scopeshape502.py <scope_src.tsv> <rec.json> <out.tsv>: no-compile sub-shape of the scope-route pool (R499-5). Per target: the old self
and the PDB spelling parsed into (name, scope list innermost first, tail); shape:
  add_outer      same name, the PDB scope list = the old list + outer components (namespace or outer class), tail equal (back-reference
                 digits may shift: the added names enter the back-reference table)
  add_outer_tail as add_outer, but the tail differs beyond digits (a retype too: two edits)
  rescope        the PDB innermost class differs from the self's (a class move / made-up class)
  noscope_self   the self has no class scope (a free function: a flatten, not a scope add)
  template       a template scope (?$) on either side
  special        not parseable (C names, compiler symbols)
Outer components are classed ns (no struct_layouts_egor class of that qualified name) or class (a known class: an outer class)."""
import sys, json, re, csv
R = "/home/user/FableDecomp"
def parse(s):
    if not s or not s.startswith("?") or s.startswith("??$") or "?$" in s.split("@@")[0]: return None
    m = re.match(r"^\?(\?(?:_[A-Z0-9]|[0-9A-Z]))?", s); i = m.end()
    op = m.group(1); comps = []
    while i < len(s) and s[i] != "@":
        j = s.index("@", i); comps.append(s[i:j]); i = j + 1
    if not s.startswith("@", i): return None
    tail = s[i + 1:]
    if op: name, scopes = op, comps
    else: name, scopes = comps[0], comps[1:]
    return name, scopes, tail
classes = set()
for l in open(f"{R}/ghidra_out/struct_layouts_egor.tsv", encoding="utf-8", errors="replace"):
    q = l.split("\t")
    if q: classes.add(q[0].strip())
rec = json.load(open(sys.argv[2])); out = []
for l in open(sys.argv[1]):
    a, src = l.split()
    r = rec.get(a, {}); old, new = r.get("self_leaf") or "", r.get("pdb_spelling") or ""
    po, pn = parse(old), parse(new)
    if "?$" in old or "?$" in new: sh = "template"
    elif not po or not pn: sh = "special"
    elif not po[1]: sh = "noscope_self"
    elif po[0] != pn[0] or pn[1][:len(po[1])] != po[1] or len(pn[1]) <= len(po[1]): sh = "rescope"
    else: sh = "add_outer" if re.sub(r"\d", "#", po[2]) == re.sub(r"\d", "#", pn[2]) else "add_outer_tail"
    kinds = ""
    if pn and po and sh.startswith("add_outer"):
        inner = pn[1][:len(po[1])]; extra = pn[1][len(po[1]):]
        k = []
        for n in range(len(extra)):
            q = "::".join(list(reversed(extra[n:])))
            k.append("class" if q in classes else "ns")
        kinds = ",".join(k)
    out.append((a, src, r.get("status", ""), sh, kinds, old, new, r.get("source", "")))
with open(sys.argv[3], "w") as o:
    o.write("target\tpool\tstatus\tshape\touter_kinds\told\tnew\tsource\n" + "".join("\t".join(x) + "\n" for x in out))
import collections
print(collections.Counter((x[1], x[3], x[4]) for x in out))
