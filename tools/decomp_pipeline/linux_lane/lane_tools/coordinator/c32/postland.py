# postland.py RUN : after an in-place land step, apply the run's SELF_SYMBOLS.tsv (address old_leaf new_leaf ...) to rebuild/oracles/self_symbols.tsv
# (the address's symbol field becomes new_leaf; a missing address gets a line) and its DESCRIPTIVE_CHANGES.tsv `delete` lines (descriptive_names.tsv).
import sys, os
R = sys.argv[1]; SS = "rebuild/oracles/self_symbols.tsv"; DN = "rebuild/oracles/descriptive_names.tsv"
def rows(p): return [l.rstrip("\n").split("\t") for l in open(p) if l.strip()] if os.path.exists(p) else []
ss = rows(f"{R}/SELF_SYMBOLS.tsv")
if ss:
    h = ss[0]; ni = h.index("new_leaf") if "new_leaf" in h else (h.index("symbol") if "symbol" in h else 2)
    want = {q[0].lower(): q[ni] for q in ss[1:]}
    L = open(SS, newline="").read().split("\n"); hit = set()
    for i, l in enumerate(L):
        q = l.split("\t")
        if q[0] in want: q[1] = want[q[0]]; L[i] = "\t".join(q); hit.add(q[0])
    miss = [a for a in want if a not in hit]
    for a in miss: L.insert(len(L) - 1 if L[-1] == "" else len(L), f"{a}\t{want[a]}\tRELOCATION_MATCH\t")
    open(SS, "w", newline="").write("\n".join(L)); print(R, "self_symbols", len(hit), "updated", len(miss), "added")
dc = rows(f"{R}/DESCRIPTIVE_CHANGES.tsv")
if dc:
    h = dc[0]; dels = [q[h.index("address")].lower() for q in dc[1:] if q[h.index("action")] == "delete"]
    L = open(DN).read().split("\n")
    for a in dels:
        k = [l for l in L if l.startswith(a + "\t")]; assert len(k) == 1, (a, len(k)); L.remove(k[0])
    open(DN, "w").write("\n".join(L)); print(R, "descriptive deletes", len(dels))
