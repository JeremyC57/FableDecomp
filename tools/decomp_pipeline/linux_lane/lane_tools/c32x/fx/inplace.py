#!/usr/bin/env python3
"""inplace.py <run...>: the in-place hand-back lines from the head and new payloads ($A/runs/<run>/head/payload.json,
$A/x/rw_<run>/new/payload.json): SELF_SYMBOLS.tsv (address old_leaf new_leaf basis: every leaf the new object emits differently) and
relabel.tsv (address module_now name_now module_new name_new: catalog module / name that differ from the new leaf's demangled name).
Run after fx/grade.sh new (after a Leaf-line edit, regrade first: the payload is built at grade time)."""
import sys, os, json, re
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(H, "..")); sys.path.insert(0, os.path.join(H, "..", "tools"))
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import c32env as E
from qname import qname
ps = open(f"{E.W}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read().replace("\r", "")
mod = {k.lower(): v for k, v in re.findall(r"Address = '([0-9a-fA-F]{8})'\s*\n\s*Module = '([^']*)'", ps)}
cat = {l.split("\t")[0]: l.split("\t")[1] for l in open(f"{E.W}/rebuild/oracles/auto-re-candidates.tsv") if "\t" in l}
for r in sys.argv[1:]:
    R = f"{E.A}/runs/{r}"
    h = {e["address"]: e for e in json.load(open(f"{R}/head/payload.json"))["result"]["authored"]}
    n = {e["address"]: e for e in json.load(open(f"{E.A}/x/rw_{r}/new/payload.json"))["result"]["authored"]}
    ss = ["address\told_leaf\tnew_leaf\tbasis"]; rl = ["address\tmodule_now\tname_now\tmodule_new\tname_new"]
    for a in E.rows_of(r):
        ol = h.get(a, {}).get("leaf", ""); nl = n.get(a, {}).get("leaf", "")
        if ol != nl: ss.append(f"{a}\t{ol}\t{nl}\tthe symbol the new object emits (strict leaf gate)")
        q = qname(nl) if nl.startswith("?") else None
        if q:
            mn = mod.get(a, ""); nn = cat.get(a, "").rsplit("::", 1)[-1]
            if (mn, nn) != q: rl.append(f"{a}\t{mn}\t{nn}\t{q[0]}\t{q[1]}")
    open(f"{R}/SELF_SYMBOLS.tsv", "w").write("\n".join(ss) + "\n"); open(f"{R}/relabel.tsv", "w").write("\n".join(rl) + "\n")
    print(r, "self", len(ss) - 1, "relabel", len(rl) - 1)
