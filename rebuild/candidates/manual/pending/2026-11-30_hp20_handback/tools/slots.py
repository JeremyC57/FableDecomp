"""slots.py <class>...: HP10. Print a class's primary retail vftable: slot, func_va, inherited/override/new against its direct base,
the PDB name (source), the registered descriptive name if any. Repo root."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import vtlib as V
for c in sys.argv[1:]:
    va, sl = V.primary(c)
    print(f'## {c} vftable {va} slots {len(sl)} direct base {V.base0(c)} all {",".join(V.ALLB.get(c, []))}')
    for j, f, kind, n, src in V.slot_rows(c):
        print(f'{j}\t{f}\t{kind}\t{n or "-"}\t{src or "-"}\t{V.undname(n) if n else ("DESC:" + V.DESC[f] if f in V.DESC else "-")}\t{V.STATUS.get(f, "-")}')
