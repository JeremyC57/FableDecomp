#!/bin/bash
# grade.sh <run> head|new: grade an in-place run, plain and strict (LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1), with
# tools/vgrade.py --recheck-landed. head = runs/<run>/head/payload.json in the worktree. new = the same entries with source_cpp and
# leaf from runs/<run>/rows/<addr>.cpp and test_cpp from runs/<run>/tests/<addr>_test.cpp when present, graded in a shadow root
# ($A/x/rw_<run>/sbx, the rows' and tests' files overlaid) so includers see the new text.
# Out: $A/x/rw_<run>/<mode>/payload.json, objects in $A/x/rw_<run>/lvw_<mode>_ns|st, logs runs/<run>/evidence/GRADE_<mode>_ns|st.txt.
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh; c32_lane
[ $# -eq 2 ] || { sed -n 2,7p "$0"; exit 2; }
r=$1; m=$2; R=$A/runs/$r; K=$A/x/rw_$r; mkdir -p $K/$m $R/evidence
if [ $m = head ]; then cp $R/head/payload.json $K/head/payload.json; ROOT=$W
else
  python3 - $R $K/new/payload.json $K/ovl.txt <<'PY'
import json, re, sys, os
R, out, ovl = sys.argv[1:4]
p = json.load(open(R + "/head/payload.json")); paths = {l.split("\t")[0]: l.rstrip("\n").split("\t") for l in open(R + "/head/paths.tsv").read().splitlines()[1:]}
ov = []
for e in p["result"]["authored"]:
    a = e["address"]; f = f"{R}/rows/{a}.cpp"; t = f"{R}/tests/{a}_test.cpp"
    if os.path.exists(f):
        e["source_cpp"] = open(f, encoding="utf-8").read(); m = re.search(r"^//\s*Leaf:\s*(\S+)", e["source_cpp"], re.M)
        if m: e["leaf"] = m.group(1)
        if a in paths: ov.append(f"rebuild/src/compiled/{paths[a][1]}={f}")
    if os.path.exists(t):
        e["test_cpp"] = open(t, encoding="utf-8").read()
        if a in paths and paths[a][2]: ov.append(f"rebuild/tests/{paths[a][2]}={t}")
json.dump(p, open(out, "w")); open(ovl, "w").write("\n".join(ov) + "\n"); print(len(ov), "overlays")
PY
  python3 $C/tools/mkshadow.py $K/sbx $W $(cat $K/ovl.txt); ROOT=$K/sbx
fi
O=$A/work/$r/oracle.tsv
for g in ns st; do rm -rf $K/lvw_${m}_$g
  if [ $g = st ]; then SE="LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1"; else SE=; fi
  (cd $ROOT && env FABLE_ROOT=$ROOT LANDVERIFY_WORK=$K/lvw_${m}_$g $SE timeout ${C32X_GRADE_TIMEOUT:-5400} python3 -u $C/tools/vgrade.py $K/$m/payload.json $O --recheck-landed) > $R/evidence/GRADE_${m}_$g.txt 2>&1
  echo "== $r $m $g: $(grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) ' $R/evidence/GRADE_${m}_$g.txt) match of $(wc -l < $R/rows.txt)"
done
