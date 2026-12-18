#!/bin/bash
# pl_kit.sh KIT RUNDIR : build one kit of the pipeline. Inputs RUNDIR/kits/KIT/{G.txt (??_G addresses), A.tsv (addr sym class: autoport rows),
# R.tsv (KIT.tsv lines of plain respells, optional: pl_redit.py renames their tokens after prep)}, RUNDIR/survey.jsonl. FABLE_ROOT is reset to the fetched branch tip first
# (p5_reset: refused on a dirty tree or the main clone without FABLE_SCRATCH_OK=1). Output: $FABLE_KITS_OUT/KIT. Settings: README.md.
source "$(dirname "$0")/p5env.sh"; A=$P5DIR/autoport; KIT=$1; RUN=$2; export RESERVED_SKIP_KIT=$1; K=$RUN/kits/$KIT; OUT=$FABLE_KITS_OUT/$KIT
p5_reset; p5_compiler; export C32X_CC_TIMEOUT=${C32X_CC_TIMEOUT:-400}; echo "AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $K/w $OUT; mkdir -p $K/w/ap "$FABLE_KITS_OUT" "$FABLE_CENSUS_CACHE"
G=$(cat $K/G.txt 2>/dev/null | tr '\n' ' ')
export GD_AVOID="$(cat $K/AVOID.txt 2>/dev/null | tr '\n' ' ')"
if [ -n "$G" ]; then python3 $A/gd_edit.py $RUN/survey.jsonl $K/w $G || exit 1; else printf 'address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n' > $K/w/KIT.tsv; printf 'owner\told\tnew\ttarget\n' > $K/w/HAND.tsv; echo '{"plans": [], "skipped": []}' > $K/w/PLAN.json; fi
git checkout -q -- .
[ -s $K/A.tsv ] && while IFS=$'\t' read a sym cls; do printf '%s\tE3\trespell\tX_self\tself_other\t%s\t%s\t\n' $a "$sym" $a >> $K/w/KIT.tsv; done < $K/A.tsv
[ -s $K/R.tsv ] && cat $K/R.tsv >> $K/w/KIT.tsv
cp $K/w/KIT.tsv $K/w/KIT.full
python3 $RB prep $K/w/KIT.tsv $OUT --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -4
[ -s $K/R.tsv ] && python3 $P5DIR/pl_redit.py $K/R.tsv $OUT/_work/LINES.tsv --report $K/w/redit.tsv | cut -c1-200   # route R: token renames in the row's own files
if [ -s $K/B.tsv ]; then   # route B: binder declaration ports (hport). (P3) a missing libclang binding must stop the build, not port nothing in silence
  PYTHONPATH="${FABLE_PYLIB:+$FABLE_PYLIB:}$PYTHONPATH" python3 -c 'import clang.cindex' 2> $K/w/brebind.err || { echo "pl_kit: route B needs python clang.cindex (set FABLE_PYLIB): $(tail -1 $K/w/brebind.err)"; exit 1; }
  python3 $P5DIR/hport/brebind.py --jobs $K/B.tsv --keep --out $K/w/o > $K/w/brebind.jsonl 2> $K/w/brebind.err || { echo "pl_kit: brebind.py failed: $(tail -3 $K/w/brebind.err)"; exit 1; }
  cut -c1-160 $K/w/brebind.jsonl
fi
[ -n "$G" ] && { python3 $A/gd_edit.py $RUN/survey.jsonl $K/w $G > /dev/null || exit 1; }
cp $K/w/KIT.full $K/w/KIT.tsv
[ -s $K/A.tsv ] && while IFS=$'\t' read a sym cls; do
  python3 $A/autoport.py $a "$sym" --max-preludes 8 --keep --optin FABLE_RETAIL_$(echo $cls | tr a-z A-Z | tr -cd 'A-Z0-9_')_SELFROWS_$KIT --siblings $K/A.tsv --out $K/w/o 2>/dev/null | tail -1 > $K/w/ap/$a.json; cut -c1-200 $K/w/ap/$a.json; done < $K/A.tsv
git status --short | wc -l; git diff > $K/w/edits.patch
nice -n 5 python3 $RB build $K/w/KIT.tsv $OUT --hand $K/w/HAND.tsv --kit-id $KIT --headers --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -12
echo BUILD_END
[ -d $OUT ] || exit 2
mkdir -p $OUT/logs; cp $K/w/KIT.tsv $OUT/logs/$KIT.tsv; cp $K/w/HAND.tsv $K/w/PLAN.json $OUT/logs/; cp $K/w/edits.patch $OUT/logs/edits.patch; mkdir -p $OUT/logs/autoport; cp $K/w/ap/*.json $OUT/logs/autoport/ 2>/dev/null; cp $K/w/redit.tsv $K/w/brebind.jsonl $OUT/logs/ 2>/dev/null; rm -rf $K/w/_work; mv $OUT/_work $K/w/_work
python3 - $K/w/ap $OUT/VIRTUAL_PROOF.tsv <<'PY'
import sys, json, glob
rows = [j['virtual_proof'] for j in (json.load(open(f)) for f in sorted(glob.glob(sys.argv[1] + '/*.json')) if open(f).read().strip()) if j.get('status') == 'PORTED' and j.get('virtual_proof')]
if rows:   # EXTRA_RULES 2026-12-18 (proven new virtuals), condition (d): the kit's proof table
    open(sys.argv[2], 'w').write('row\tclass\tslot\tvftable\tpdb_sets\tsymbol\tevidence\n' + ''.join('%s\t%s\t%d\t%s\t%s\t%s\t%s\n' % (r['row'], r['cls'], r['slot'], r['vftable'], ','.join(r['pdb_sets']), r['symbol'], r['evidence']) for r in rows))
PY
mkdir -p $FABLE_P5_WORK/kitwork/$KIT; git rev-parse --short=10 HEAD > $FABLE_P5_WORK/kitwork/$KIT/BASE
