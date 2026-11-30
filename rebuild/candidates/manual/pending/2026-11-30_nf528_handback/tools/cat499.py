#!/usr/bin/env python3
"""cat499.py <out CATALOG.tsv> <out DESCRIPTIVE.tsv> <batch dir...>: for every ACCEPT self row, the catalog label (auto-re-candidates.tsv
name) v the qualified name of the new PDB symbol (llvm-undname); a differing label is a CATALOG.tsv line. A new symbol that is in only
one PDB set is a DESCRIPTIVE.tsv line (registered best guess, basis one-source:pdb-<set>)."""
import sys, os, re, subprocess
R = "/home/user/FableDecomp"
co, do, bs = sys.argv[1], sys.argv[2], sys.argv[3:]
cat = {}
for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
    f = l.split("\t", 2); cat[f[0]] = f[1]
sets = {}
for k, fn in (("egor", "egor_pdb_names.tsv"), ("fablewin", "fablewin_pdb_names.tsv")):
    sets[k] = {l.split("\t")[1] for l in open(f"{R}/ghidra_out/{fn}", encoding="utf-8", errors="replace").read().splitlines() if "\t" in l}
rows = []
for b in bs:
    sren = {l.split("\t")[0] for l in open(f"{b}/selfren.tsv").read().splitlines() if l} if os.path.exists(f"{b}/selfren.tsv") else set()
    for l in open(f"{b}/RESULTS.tsv").read().splitlines()[1:]:
        f = l.split("\t")
        if f[1] == "ACCEPT" and f[0] in sren: rows.append((os.path.basename(b), f[0], f[3]))
und = subprocess.run(["llvm-undname"], input="\n".join(r[2] for r in rows) + "\n", capture_output=True, text=True).stdout.split("\n")
dm = {}
for i, l in enumerate(und):
    if l in {r[2] for r in rows} and i + 1 < len(und): dm[l] = und[i + 1]
cl, dl = [], []
for b, a, s in rows:
    m = re.search(r"(?:__thiscall|__cdecl|__stdcall|__fastcall) (.*?)\(", dm.get(s, ""))
    q = re.sub(r"<[^<>]*(?:<[^<>]*>[^<>]*)*>", lambda x: x.group(0).replace(" ", ""), m.group(1)) if m else ""
    if q and cat.get(a) != q: cl.append(f"{a}\t{cat.get(a, '')}\t{q}\t{b}: the label of the new PDB symbol")
    ins = [k for k in ("egor", "fablewin") if s in sets[k]]
    if len(ins) == 1: dl.append(f"{a}\t{s}\tone-source:pdb-{ins[0]}\t{b}")
open(co, "w").write("address\tcatalog_now\tcatalog_new\tnote\n" + "".join(x + "\n" for x in cl))
open(do, "w").write("address\tsymbol\tbasis\tbatch\n" + "".join(x + "\n" for x in dl))
print("catalog lines", len(cl), "descriptive", len(dl))
