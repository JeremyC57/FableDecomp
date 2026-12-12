#!/usr/bin/env python3
"""inplace.py <run...>: the in-place hand-back lines from the new payload ($A/x/rw_<run>/new/payload.json), its plain grade
(evidence/GRADE_new_ns.txt), rebuild/oracles/self_symbols.tsv and the run's CATALOG_CHANGES.tsv:
  SELF_SYMBOLS.tsv  the self_symbols.tsv format (address symbol status leaf_given): the full replacement line for every row whose
                    self_symbols symbol is not the leaf the new object emits, or that has no line (an add).
  relabel.tsv       address module name (coordinator/relabel_tab.py input: ps1 Module, functions.tsv name / module, catalog
                    module::name), one line per CATALOG_CHANGES auto_re_name line, split at the last top-level `::`.
  relabel.c32w.tsv  diagnostic: address module_now name_now module_new name_new where the catalog differs from the leaf's demangling.
Run after fx/grade.sh new (after a Leaf-line edit, regrade first: the payload is built at grade time)."""
import sys, os, json, re
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(H, "..")); sys.path.insert(0, os.path.join(H, "..", "tools"))
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import c32env as E
from qname import qname
ps = open(f"{E.W}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read().replace("\r", "")
mod = {k.lower(): v for k, v in re.findall(r"Address = '([0-9a-fA-F]{8})'\s*\n\s*Module = '([^']*)'", ps)}
cat = {l.split("\t")[0]: l.split("\t")[1] for l in open(f"{E.W}/rebuild/oracles/auto-re-candidates.tsv") if "\t" in l}
ssl = {l.split("\t")[0]: l.split("\t") for l in open(f"{E.W}/rebuild/oracles/self_symbols.tsv").read().splitlines()[1:] if "\t" in l}
def split_top(q):
    d = 0
    for i in range(len(q) - 1, 0, -1):
        c = q[i]
        if c == ">": d += 1
        elif c == "<": d -= 1
        elif d == 0 and q[i - 1:i + 1] == "::": return q[:i - 1], q[i + 1:]
    return "_global", q
for r in sys.argv[1:]:
    R = f"{E.A}/runs/{r}"
    n = {e["address"]: e for e in json.load(open(f"{E.A}/x/rw_{r}/new/payload.json"))["result"]["authored"]}
    g = {}
    for l in open(f"{R}/evidence/GRADE_new_ns.txt", errors="replace"):
        m = re.match(r"^([0-9a-f]{8}) +(\S+) +(\S+) ", l)
        if m and m.group(2) != "WARN": g[m.group(1)] = m.group(2)
    ss = ["address\tsymbol\tstatus\tleaf_given"]; rl = ["address\tmodule_now\tname_now\tmodule_new\tname_new"]
    src = {}  # source basename -> run row, for EH funclet rows (leaf_given Unwind@<addr>) whose symbol is their parent's
    for l in open(f"{R}/head/paths.tsv").read().splitlines()[1:]:
        x = l.split("\t")
        if len(x) > 1: src[os.path.basename(x[1])] = x[0]
    def parent_leaf(a):
        for inc in re.findall(r'#include "([^"]+)"', open(f"{R}/rows/{a}.cpp", errors="replace").read()):
            pa = src.get(os.path.basename(inc))
            if pa and pa != a: return n.get(pa, {}).get("leaf", "") or (ssl[pa][1] if pa in ssl else "")
        return ""
    for a in E.rows_of(r):
        nl = n.get(a, {}).get("leaf", "")
        if nl.startswith("Unwind@"):  # self symbol = the parent's (included TU, a row of this run), leaf_given stays Unwind@<addr>
            pl = parent_leaf(a)
            if not pl: sys.exit(f"{r} {a}: Unwind row whose parent TU is not a row of this run")
            if a not in ssl or ssl[a][1] != pl: ss.append(f"{a}\t{pl}\t{g.get(a, 'RELOCATION_MATCH')}\t{nl}")
            continue
        if nl.startswith("?") and not nl.endswith("Z") and a in ssl and ssl[a][1].startswith(nl) and ssl[a][3] == nl: nl = ""  # truncated Leaf prefix, HEAD line already resolves it
        elif nl.startswith("?") and not nl.endswith("Z"): sys.exit(f"{r} {a}: truncated Leaf {nl} with no resolving self_symbols line")
        if nl and (a not in ssl or ssl[a][1] != nl): ss.append(f"{a}\t{nl}\t{g.get(a, 'RELOCATION_MATCH')}\t{nl}")
        q = qname(nl) if nl.startswith("?") else None
        if q:
            mn = mod.get(a, ""); nn = cat.get(a, "").rsplit("::", 1)[-1]
            if (mn, nn) != q: rl.append(f"{a}\t{mn}\t{nn}\t{q[0]}\t{q[1]}")
    rel = ["address\tmodule\tname"]
    cc = f"{R}/CATALOG_CHANGES.tsv"
    if os.path.exists(cc):
        for l in open(cc).read().splitlines()[1:]:
            x = l.split("\t")
            if len(x) >= 3 and x[1] == "auto_re_name": m_, n_ = split_top(x[2]); rel.append(f"{x[0]}\t{m_}\t{n_}")
    open(f"{R}/SELF_SYMBOLS.tsv", "w").write("\n".join(ss) + "\n"); open(f"{R}/relabel.c32w.tsv", "w").write("\n".join(rl) + "\n")
    open(f"{R}/relabel.tsv", "w").write("\n".join(rel) + "\n")
    print(r, "self", len(ss) - 1, "relabel", len(rel) - 1)
