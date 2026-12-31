#!/bin/bash
# step3b.sh KITDIR: dry run, on a packed (or draft) kit folder, of the gate's steps 1b (catalog_edits.py) and 3 + 3b (table lines applied, residual-binder census), before a build. The code is the gate's own:
# catalog_edits.py and apply_table.py are called, the two python blocks are cut out of land_check.sh of the head as they stand. Only the tree is a small copy in $S/tmp1/n1_step3b. Ends "STEP3B ok" or "STEP3B STOP ..".
S=/tmp/claude-0/s/912842151751/scratchpad; NR=$(cd "${1:?}" && pwd); C=$S/wt_coord; LT=$C/tools/decomp_pipeline/linux_lane/lane_tools; LK=$LT/coordinator/kit; T=$S/tmp1/n1_step3b
source $S/wine/env.sh >/dev/null 2>&1; export PYTHONDONTWRITEBYTECODE=1 GATE_JOBS=2; stop() { echo "STEP3B STOP $*"; exit 1; }
[ -L $T/rebuild/src/compiled ] && rm $T/rebuild/src/compiled $T/rebuild/tests; rm -rf /tmp/claude-0/s/912842151751/scratchpad/tmp1/n1_step3b
mkdir -p $T/rebuild/oracles $T/rebuild/src; cp $C/rebuild/build_candidates.ps1 $T/rebuild/; cp $C/rebuild/oracles/{library_signatures,reloc_bindings,self_symbols}.tsv $T/rebuild/oracles/; ln -s $C/rebuild/src/compiled $T/rebuild/src/compiled; ln -s $C/rebuild/tests $T/rebuild/tests; cd $T; export FABLE_ROOT=$T W=$T FABLE_REPO=$T
[ -s $NR/CATALOG_EDITS.tsv ] && { python3 -I $LK/catalog_edits.py $NR $T || stop catalog_edits; }
block() { python3 - "$1" $LK/land_check.sh <<'P'
import sys
t=open(sys.argv[2]).read(); i=t.index(sys.argv[1]); a=t.index("<<'PY'",i); a=t.index('\n',a)+1; print(t[a:t.index('\nPY\n',a)])
P
}
block 'table_changes.tsv <<' > f.py; block 'python3 - $NR/TABLE_CHANGES.tsv $NR/FILES.tsv $NR/RESIDUAL_OK.tsv' > c.py
python3 f.py $NR/TABLE_CHANGES.tsv tc.tsv || stop table_filter
if [ "$(grep -vc '^action' tc.tsv)" -gt 0 ]; then python3 $LT/naming_batch/apply_table.py tc.tsv > at.log 2>&1 || { tail -5 at.log; stop apply_table; }; grep -q "misses 0" at.log || stop "apply_table misses"; tail -1 at.log; fi
python3 c.py $NR/TABLE_CHANGES.tsv $NR/FILES.tsv $NR/RESIDUAL_OK.tsv $NR/RENAMED.tsv > CENSUS.tsv; r=$?; tail -1 CENSUS.tsv; [ $r = 0 ] || { grep -P '\tRESIDUAL$' CENSUS.tsv | cut -c1-300; stop census; }
echo "STEP3B ok $(basename $NR)"
