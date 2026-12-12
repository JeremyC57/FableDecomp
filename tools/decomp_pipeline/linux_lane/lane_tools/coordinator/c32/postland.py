# postland.py RUN : after an in-place land step, apply the run's SELF_SYMBOLS.tsv (address old_leaf new_leaf ...) to rebuild/oracles/self_symbols.tsv
# (the address's symbol field becomes new_leaf; a missing address gets a line) and its DESCRIPTIVE_CHANGES.tsv `delete` / `add` lines (descriptive_names.tsv).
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
    h = dc[0]; ix = {k: h.index(k) for k in h}
    dels = [q[ix["address"]].lower() for q in dc[1:] if q[ix["action"]] == "delete"]
    adds = [q for q in dc[1:] if q[ix["action"]] == "add"]
    L = open(DN).read().split("\n")
    for a in dels:
        k = [l for l in L if l.startswith(a + "\t")]; assert len(k) == 1, (a, len(k)); L.remove(k[0])
    have = {l.split("\t")[0] for l in L}
    while L and L[-1] == "": L.pop()
    for q in adds:
        a = q[ix["address"]].lower(); assert a not in have, ("descriptive line exists", a)
        b = q[ix["basis"]]; assert b == "style" or b.startswith("one-source:"), ("bad basis", a, b)
        L.append("\t".join([a, q[ix["symbol"]], b, q[ix["note"]] if "note" in ix else ""]))
    open(DN, "w").write("\n".join(L) + "\n"); print(R, "descriptive deletes", len(dels), "adds", len(adds))
