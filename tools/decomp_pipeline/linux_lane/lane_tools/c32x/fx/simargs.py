#!/usr/bin/env python3
"""simargs.py <tag> <run>...: the tools/trksim2.sh options for a group of runs landing together, as `export NAME=value` lines (eval them).
In-place runs (runs/<run>/head/paths.tsv exists) give RESPELL (their rows/ files over the landed sources) and SSFIX (their SELF_SYMBOLS.tsv
new leaves, else every payload leaf that differs from self_symbols.tsv). Every run gives TABCHG (its TABLE_CHANGES.tsv), DESCDROP / DESC
(DESCRIPTIVE_CHANGES.tsv `delete` / `add` lines and DESCRIPTIVE_NAMES.tsv) and OVL (CATALOG_CHANGES.tsv `auto_re_name` lines applied to a
copy of rebuild/oracles/auto-re-candidates.tsv). Files go to $A/work/sim_<tag>/. New rows' own addresses are passed to trksim2 by the caller
(with their gates workdir); see fx/groupsim.sh."""
import sys, os, json, re
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import c32env as E
tag, runs = sys.argv[1], sys.argv[2:]; D = f"{E.A}/work/sim_{tag}"; os.makedirs(D, exist_ok=True)
def tsv(p): return [l.rstrip("\n").split("\t") for l in open(p).read().splitlines()[1:] if l.strip()] if os.path.exists(p) else []
ss = {l.split("\t")[0]: l.rstrip("\n").split("\t") for l in open(f"{E.W}/rebuild/oracles/self_symbols.tsv").read().splitlines()[1:] if "\t" in l}
desc_lines = open(f"{E.W}/rebuild/oracles/descriptive_names.tsv").read().splitlines()
resp, ssfix, tabchg, ddrop, dadd, cat = [], [], [], [], [], {}
for r in runs:
    R = f"{E.A}/runs/{r}"
    if os.path.exists(f"{R}/head/paths.tsv"):
        for a, src, *_ in tsv(f"{R}/head/paths.tsv"):
            if os.path.exists(f"{R}/rows/{a}.cpp"): resp.append(f"rebuild/src/compiled/{src}={R}/rows/{a}.cpp")
        new = {}
        if os.path.exists(f"{R}/SELF_SYMBOLS.tsv"): new = {x[0]: x[2] for x in tsv(f"{R}/SELF_SYMBOLS.tsv") if len(x) > 2}
        else:
            p = f"{E.A}/x/rw_{r}/new/payload.json"
            if os.path.exists(p):
                new = {e["address"]: e["leaf"] for e in json.load(open(p))["result"]["authored"] if e.get("leaf") and ss.get(e["address"], [0, None])[1] != e["leaf"]}
        for a, leaf in new.items():
            st = ss[a][2] if a in ss and len(ss[a]) > 2 else "RELOCATION_MATCH"; ssfix.append(f"{a}\t{leaf}\t{st}\t{leaf}")
    if os.path.exists(f"{R}/TABLE_CHANGES.tsv"): tabchg.append(f"{R}/TABLE_CHANGES.tsv")
    for x in tsv(f"{R}/DESCRIPTIVE_CHANGES.tsv"):
        if x[0] == "delete": ddrop += [l for l in desc_lines if l.split("\t")[:2] == [x[1], x[2]]]
        elif x[0] == "add": dadd.append("\t".join(x[1:]))
    dadd += ["\t".join(x) for x in tsv(f"{R}/DESCRIPTIVE_NAMES.tsv")]
    for x in tsv(f"{R}/CATALOG_CHANGES.tsv"):
        if len(x) >= 4 and x[1] == "auto_re_name": cat[x[0]] = (x[2], x[3])
env = {"TABCHG": ":".join(tabchg)}
if resp: open(f"{D}/respell.txt", "w").write("\n".join(resp) + "\n"); env["RESPELL"] = f"{D}/respell.txt"
if ssfix: open(f"{D}/ssfix.txt", "w").write("\n".join(ssfix) + "\n"); env["SSFIX"] = f"{D}/ssfix.txt"
if ddrop: open(f"{D}/descdrop.txt", "w").write("\n".join(ddrop) + "\n"); env["DESCDROP"] = f"{D}/descdrop.txt"
if dadd: open(f"{D}/desc.tsv", "w").write("address\tsymbol\tbasis\tnote\n" + "\n".join(dadd) + "\n"); env["DESC"] = f"{D}/desc.tsv"
if cat:
    raw = open(f"{E.W}/rebuild/oracles/auto-re-candidates.tsv", newline="").read(); out = []
    for l in raw.split("\n"):
        x = l.split("\t")
        if len(x) > 1 and x[0] in cat and x[1] == cat[x[0]][1]: x[1] = cat[x[0]][0]
        out.append("\t".join(x))
    open(f"{D}/autore.tsv", "w", newline="").write("\n".join(out)); env["OVL"] = f"rebuild/oracles/auto-re-candidates.tsv={D}/autore.tsv"
env["TAG"] = tag
for k, v in env.items(): print(f"export {k}='{v}'")
