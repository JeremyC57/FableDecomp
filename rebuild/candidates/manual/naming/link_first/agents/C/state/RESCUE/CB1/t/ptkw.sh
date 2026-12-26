#!/bin/bash
# ptk.sh NAME "BASEFOLDERS" [addr...]: kit_tests.py on the trial inputs of $L/v12/NAME (src, test, inc) over those of the earlier kits (BASEFOLDERS, landing order), in wt_cb4_t; one at a time
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; W=${PTW:-$S/wt_cb4_t}; export W FABLE_ROOT=$W; N=${1:?}; B=$2; shift 2; K=PT_$N; R=$L/ktroot; Q=$R/codex_review/kits/$K; mkdir -p $R/kit_tests; cd $W || exit 1
rm -rf "${L:?}/ktroot/codex_review/kits/${K:?}"; mkdir -p $Q/stage/rebuild/include; for x in $S/*; do b=$(basename $x); [ $b = codex_review -o $b = kit_tests ] || ln -sfn $x $R/$b; done
git ls-files rebuild/src/compiled rebuild/tests > $Q/all
for d in $B $N; do D=$L/v12/$d; cp -r $D/inc/. $Q/stage/rebuild/include/
 for p in $D/src/*.cpp; do a=$(basename $p .cpp); grep -qx $a $D/all.lst || continue; f=$(grep "src/compiled/.*_$a\.cpp$" $Q/all); [ -n "$f" ] || continue; mkdir -p $Q/stage/$(dirname $f); cp $p $Q/stage/$f
  if [ -f $D/test/$a.cpp ]; then t=$(grep "tests/.*${a}.*_test\.cpp$" $Q/all | head -1); mkdir -p $Q/stage/$(dirname $t); cp $D/test/$a.cpp $Q/stage/$t; fi; done; done
python3 - $L/v12/$N/flags $Q/CATALOG_EDITS.tsv <<'P'
import os,re,sys
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); o=['address\tfield\told\tnew']
for a in sorted(os.listdir(sys.argv[1])) if os.path.isdir(sys.argv[1]) else []:
    i=ps.index("Address = '%s'"%a); b=ps[i:ps.index('\n    }',i)]; m=re.search(r"\bCompilerFlags = '([^']*)'",b); c=m[1] if m else '-'; n='/O2 /Oy /W3 '+open(sys.argv[1]+'/'+a).read().strip()
    if c.split()!=n.split(): o.append('\t'.join([a,'CompilerFlags',c,n]))
open(sys.argv[2],'w').write('\n'.join(o)+'\n'); print('flag edits',len(o)-1)
P
[ -n "$PTSPEC" ] && awk -F'\t' '$2=="=pattern"{print $1"\tPassPattern\t"$3"\t"$4}' $PTSPEC >> $Q/CATALOG_EDITS.tsv   # changed pass texts of the kit's spec.tsv
cp $L/v12/$N/all.lst $Q/rows.txt; S=$R nice -n 19 python3 tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/kit_tests.py $K "$@"; echo PTKEND $N
