#!/bin/bash
# vtpre.sh OUT : (CX1k) gate step 6 ahead of the gate: apply the kit's staged files + CATALOG_EDITS in $W, compile every row / owner that
# defines a ??_7 with cc.py (catalog flags) and run vtgate2; writes OUT/../<kit>.vt/vt_<a>.txt; restores the tree.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh; O=$(realpath $1); cd $W
LT=tools/decomp_pipeline/linux_lane/lane_tools; D=$O.vt; rm -rf $D; mkdir -p $D
git checkout -q -- rebuild; git clean -fdq -- rebuild
tail -n +2 $O/FILES.tsv | while IFS=$'\t' read sp sh ln loc kind hs; do [ "$kind" = replace ] && cp $O/$loc $sp; done
python3 $S/p9_cx1/tools/catedit.py $O/CATALOG_EDITS.tsv >/dev/null
{ cat $O/rows.txt; tail -n +2 $O/OWNERS.tsv | cut -f1; } | sort -u > $D/rows.txt
python3 - $D/rows.txt > $D/plan.tsv <<'PY'
import re, sys
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
for a in open(sys.argv[1]).read().split():
    e = ent[a]; fl = [f for f in e.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
    print(a, e['Source'], ' '.join(fl), sep='\t')
PY
while IFS=$'\t' read a src fl; do python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $D/$a.obj $fl > $D/$a.log 2>&1 || { echo "$a CC_FAIL"; continue; }
  [ "$(llvm-objdump -t $D/$a.obj 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue
  timeout 600 python3 $LT/coordinator/vtgate2.py $D/$a.obj > $D/vt_$a.txt 2>&1; echo "$a $(tail -1 $D/vt_$a.txt)"; done < $D/plan.tsv
git checkout -q -- rebuild; git clean -fdq -- rebuild; echo VTPRE_DONE
