#!/usr/bin/env python3
"""mkovl504.py <overlay dir> <catalog.tsv or -> <batch dir>...: a git-free tracker overlay of the CURRENT working tree with NF504's batches
applied, catalog lines FIRST (RHP7-7 / RHP8-7): auto-re-candidates.tsv names relabelled; then per batch: rows/<a>.cpp at the catalog
Source path, SELF_SYMBOLS.tsv (columns 2-4 replace the address's line), TABLE_CHANGES.tsv (naming_batch/apply_table.py with FABLE_ROOT =
overlay), DATUM_WITNESSES.tsv (a line with the same row + datum replaces, else appends: hash-keyed lists take replacements, never a second
line), EINIT_THUNKS.tsv (same rule, keyed by row). Prints what it applied."""
import os, re, sys, shutil, subprocess
R = "/home/user/FableDecomp"; O, catf, batches = sys.argv[1], sys.argv[2], sys.argv[3:]
os.makedirs(f"{O}/rebuild/oracles", exist_ok=True)
for f in ("self_symbols.tsv", "reloc_bindings.tsv", "datum_witnesses.tsv", "einit_thunks.tsv", "auto-re-candidates.tsv"):
    shutil.copy(f"{R}/rebuild/oracles/{f}", f"{O}/rebuild/oracles/{f}")
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a and kv.get("Source"): ent[a] = kv
if catf != "-":
    ch = {}
    for l in open(catf).read().splitlines()[1:]:
        q = l.split("\t")
        if len(q) >= 4: ch[q[1].lower()] = (q[2], q[3])
    p = f"{O}/rebuild/oracles/auto-re-candidates.tsv"; L = open(p, encoding="utf-8", errors="replace").read().split("\n"); k = 0
    for i, l in enumerate(L):
        q = l.split("\t")
        if q and q[0].lower() in ch and len(q) > 1:
            assert q[1] == ch[q[0].lower()][0], (q[0], q[1], ch[q[0].lower()][0]); q[1] = ch[q[0].lower()][1]; L[i] = "\t".join(q); k += 1
    open(p, "w", encoding="utf-8").write("\n".join(L)); print("catalog relabels", k, "of", len(ch))
def keyed(fn, lines, keyf):
    p = f"{O}/rebuild/oracles/{fn}"; L = open(p, encoding="utf-8").read().splitlines(); hdr, body = L[0], L[1:]
    idx = {keyf(l.split("\t")): i for i, l in enumerate(body) if l.strip()}; rep = add = 0
    for l in lines:
        k = keyf(l.split("\t"))
        if k in idx: body[idx[k]] = l; rep += 1
        else: body.append(l); idx[k] = len(body) - 1; add += 1
    open(p, "w", encoding="utf-8").write(hdr + "\n" + "".join(x + "\n" for x in body if x.strip())); return rep, add
for B in batches:
    rows = open(f"{B}/rows.txt").read().split()
    for a in rows:
        d = f"{O}/rebuild/src/compiled/{ent[a]['Source']}"; os.makedirs(os.path.dirname(d), exist_ok=True); shutil.copy(f"{B}/rows/{a}.cpp", d)
    ss = f"{B}/SELF_SYMBOLS.tsv"
    if os.path.exists(ss):
        chg = {l.split("\t")[0]: l.split("\t") for l in open(ss).read().splitlines()[1:] if l.strip()}
        p = f"{O}/rebuild/oracles/self_symbols.tsv"; L = open(p, encoding="utf-8").read().split("\n"); k = 0
        for i, l in enumerate(L):
            f = l.split("\t")
            if f[0] in chg: f[1:4] = chg[f[0]][1:4]; L[i] = "\t".join(f); k += 1
        seen = {l.split("\t")[0] for l in L}   # NF506: a row with no line yet gets one appended (as the landing does)
        for a_, v_ in chg.items():
            if a_ not in seen: L.insert(len(L) - (1 if L and L[-1] == "" else 0), "\t".join([a_] + list(v_[1:4]))); k += 1
        open(p, "w", encoding="utf-8").write("\n".join(L)); print(B, "SELF_SYMBOLS", k, "of", len(chg))
    for tc in (f"{B}/TABLE_CHANGES.tsv", f"{B}/HAND_TABLE_CHANGES.tsv"):
      if os.path.exists(tc) and len(open(tc).read().splitlines()) > 1:
        r = subprocess.run(["python3", f"{R}/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py", tc],
                           env=dict(os.environ, FABLE_ROOT=O, PYTHONDONTWRITEBYTECODE="1"), capture_output=True, text=True)
        print(B, os.path.basename(tc), r.stdout.strip()[-300:], r.stderr.strip()[-300:])
    dw = f"{B}/DATUM_WITNESSES.tsv"
    if os.path.exists(dw):
        print(B, "DATUM_WITNESSES replace/add", keyed("datum_witnesses.tsv", [l for l in open(dw).read().splitlines()[1:] if l.strip()], lambda f: (f[0], f[1])))
    et = f"{B}/EINIT_THUNKS.tsv"
    if os.path.exists(et):
        print(B, "EINIT_THUNKS replace/add", keyed("einit_thunks.tsv", [l for l in open(et).read().splitlines()[1:] if l.strip()], lambda f: f[0]))
