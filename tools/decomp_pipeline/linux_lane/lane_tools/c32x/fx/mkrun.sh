#!/bin/bash
# mkrun.sh <run> <addr...>: skeleton of an IN-PLACE run (landed rows re-authored at their own address) under $A/runs/<run>:
#   rows.txt, orig/<addr>.cpp + orig/<addr>_test.cpp (HEAD text, read-only reference), rows/<addr>.cpp (the copy you edit),
#   head/payload.json (recheck.py's payload of HEAD), head/paths.tsv (addr Source TestSource), and $A/work/<run>/oracle.tsv.
# Replacement tests go in runs/<run>/tests/<addr>_test.cpp (fx/grade.sh picks them up). Re-running it never touches rows/ or tests/.
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh
[ $# -ge 2 ] || { sed -n 2,5p "$0"; exit 2; }
r=$1; shift; R=$A/runs/$r; mkdir -p $R/orig $R/rows $R/head $R/tests $A/work/$r
printf "%s\n" "$@" | tr 'A-F' 'a-f' | sed 's/^0x//' > $R/rows.txt
K=$A/x/rk_$r; rm -rf $K; mkdir -p $K
(cd $W && python3 $LT/recheck.py $K $(cat $R/rows.txt)) | tail -3
cp $K/payload.json $R/head/payload.json; cp $K/oracle.tsv $A/work/$r/oracle.tsv
python3 - $R $W <<'PY'
import re, sys, os, shutil
R, W = sys.argv[1:3]
ps = open(W + "/rebuild/build_candidates.ps1", encoding="utf-8-sig").read().replace("\r", "")
ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if "Address" in kv: ent[kv["Address"].lower()] = kv
out = ["address\tsource\ttest"]
for a in open(R + "/rows.txt").read().split():
    kv = ent.get(a)
    if not kv: print(a, "not in the catalog (a new row: use tools/mkrun.sh)"); continue
    s = f"{W}/rebuild/src/compiled/{kv['Source']}"; t = f"{W}/rebuild/tests/{kv.get('TestSource', '')}"
    shutil.copyfile(s, f"{R}/orig/{a}.cpp")
    if not os.path.exists(f"{R}/rows/{a}.cpp"): shutil.copyfile(s, f"{R}/rows/{a}.cpp")
    if kv.get("TestSource") and os.path.exists(t): shutil.copyfile(t, f"{R}/orig/{a}_test.cpp")
    out.append(f"{a}\t{kv['Source']}\t{kv.get('TestSource', '')}")
open(R + "/head/paths.tsv", "w").write("\n".join(out) + "\n"); print(len(out) - 1, "rows in", R)
PY
