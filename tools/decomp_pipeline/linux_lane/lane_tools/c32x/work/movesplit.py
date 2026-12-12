#!/usr/bin/env python3
"""movesplit.py <group_sim.tsv> <base_sim.tsv> <newrun> <inplace_run>...: split a group tracker sim into per-run EXPECTED_MOVES.tsv
(address old new run; real moves only, old != new) so that the runs' files together equal the group sim's real moves exactly.
A move goes to <newrun> when the in-place runs alone (<base_sim>) do not produce that same new status; otherwise to the in-place run
that owns the address (rows.txt), else the one whose own TRACKER_SIM lists it (the first such run on a tie)."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import c32env as E
def rd(p):
    d = {}
    for l in open(p).read().splitlines()[1:]:
        x = l.split("\t")
        if len(x) >= 3: d.setdefault(x[0], x)
    return d
g, b = rd(sys.argv[1]), rd(sys.argv[2]); nr, ins = sys.argv[3], sys.argv[4:]
own = {a: r for r in ins for a in open(f"{E.A}/runs/{r}/rows.txt").read().split()}
solo = {r: rd(f"{E.A}/runs/{r}/evidence/TRACKER_SIM.tsv") for r in ins}
out = {r: [] for r in [nr] + ins}
for a in sorted(g):
    o, n = g[a][1], g[a][2]
    if o == n: continue
    if a not in b or b[a][2] != n: r = nr
    elif a in own: r = own[a]
    else: r = next((q for q in ins if a in solo[q]), ins[0])
    out[r].append(f"{a}\t{o}\t{n}\t{r}")
for r, L in out.items():
    open(f"{E.A}/runs/{r}/EXPECTED_MOVES.tsv", "w").write("address\told\tnew\trun\n" + "".join(l + "\n" for l in L))
    print(r, len(L))
print("group real moves", sum(1 for a in g if g[a][1] != g[a][2]), "split", sum(len(L) for L in out.values()))
