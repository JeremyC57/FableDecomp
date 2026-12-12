#!/usr/bin/env python3
"""results.py <run>: the results of an in-place run from its four grade logs (evidence/GRADE_head|new_ns|st.txt) and the head / new
payloads. RESULTS.c32w.tsv: address verdict old_leaf new_leaf head_ns head_st new_ns new_st test (the grade table).
RESULTS.tsv (the land_check / land_scripted format): address verdict old new reason; verdict ACCEPT (OK or CHECK) or HOLD (WORSE);
old = the self_symbols.tsv symbol (else HEAD's leaf), new = the exact symbol the new object grades.
verdict: OK = new strict is MATCH / RELOCATION_MATCH; CHECK = new strict is no match but equals head strict (pre-existing, e.g.
HEADER_POLICY); WORSE = any other drop (plain or strict, or the test) -- never hand back a WORSE row."""
import sys, re, json, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import c32env as E
r = sys.argv[1]; R = f"{E.A}/runs/{r}"; K = f"{E.A}/x/rw_{r}"
def grades(p):
    g = {}
    if not os.path.exists(p): return g
    for l in open(p, errors="replace"):
        m = re.match(r"^([0-9a-f]{8}) +(\S+) +(\S+) ", l)
        if m and m.group(2) != "WARN": g[m.group(1)] = (m.group(2), m.group(3))
    return g
G = {k: grades(f"{R}/evidence/GRADE_{k}.txt") for k in ("head_ns", "head_st", "new_ns", "new_st")}
def leaves(p): return {e["address"]: e.get("leaf", "") for e in json.load(open(p))["result"]["authored"]} if os.path.exists(p) else {}
ol, nl = leaves(f"{R}/head/payload.json"), leaves(f"{K}/new/payload.json")
OKS = ("MATCH", "RELOCATION_MATCH"); out = ["address\tverdict\told_leaf\tnew_leaf\thead_ns\thead_st\tnew_ns\tnew_st\ttest"]
for a in E.rows_of(r):
    hn, hs, nn, ns = (G[k].get(a, ("-", "-")) for k in ("head_ns", "head_st", "new_ns", "new_st"))
    test = nn[1]
    if ns[0] in OKS and nn[0] in OKS and test in ("PASS", "-"): v = "OK"
    elif ns[0] == hs[0] and nn[0] in OKS and test in ("PASS", "-"): v = "CHECK"
    else: v = "WORSE"
    out.append("\t".join([a, v, ol.get(a, ""), nl.get(a, ""), hn[0], hs[0], nn[0], ns[0], test]))
open(f"{R}/RESULTS.c32w.tsv", "w").write("\n".join(out) + "\n")
ss = {l.split("\t")[0]: l.split("\t")[1] for l in open(f"{E.W}/rebuild/oracles/self_symbols.tsv").read().splitlines()[1:] if "\t" in l}
res = ["address\tverdict\told\tnew\treason"]
for x in out[1:]:
    a, v, o, n, hn, hs, nn, ns, t = x.split("\t")
    if v == "OK": why = f"plain {nn} {t}, strict {ns} (HEAD strict {hs})"
    elif v == "CHECK": why = f"plain {nn} {t}; strict {ns}, unchanged from HEAD strict {hs}"
    else: why = f"WORSE: plain {nn} {t}, strict {ns} (HEAD plain {hn}, strict {hs})"
    if n.startswith("?") and not n.endswith("Z") and (ss.get(a) or "").startswith(n): n = ss[a]   # a truncated Leaf prefix: the symbol it resolves to
    res.append("\t".join([a, "ACCEPT" if v in ("OK", "CHECK") else "HOLD", ss.get(a) or o, n, why]))
open(f"{R}/RESULTS.tsv", "w").write("\n".join(res) + "\n"); print("\n".join(" ".join(x.split("\t")[:2] + x.split("\t")[4:]) for x in out))
