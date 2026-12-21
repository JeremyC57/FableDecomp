#!/bin/bash
# build_kit.sh KIT ROWS : GEN4 build + gate. Ownership re-checked before the build and again right before the gate (stop on overlap).
K=$1; ROWS=$2
source $S/gen4/env.sh
cd $S/gen4
mine() { for d in $S/codex_review/kits/GEN_*; do k=$(basename $d); [ "$k" = "$K" ] && continue; [ "$k" = "GEN_PILOT_1" ] && continue; cut -f1 $S/landq.done | grep -qx "$k" && continue; [ -f $d/rows.txt ] && cat $d/rows.txt; done; }
ownchk() { python3 tools/owned.py $CLASSES $S/gen4/OWNED_NOW.build.tsv >/dev/null; ov=$( (cut -f1 $S/gen4/OWNED_NOW.build.tsv; mine) | grep -xFf $ROWS); if [ -n "$ov" ]; then echo "OWNED_OVERLAP $1 (other owners or my unlanded GEN kits): $ov"; exit 3; fi; echo "owned check $1: no overlap"; }
ownchk pre-build
git -C $W fetch -q origin FullDecomp; git -C $W checkout -q --detach FETCH_HEAD
echo START $(date +%T) HEAD $(git -C $W rev-parse --short=10 HEAD)
GEN_CLASSIFIED_AT=${GEN_CLASSIFIED_AT:-?} CLASSES=${CLASSES:?set CLASSES to the current tN/CLASSES.tsv} nice -n 10 python3 tools/gen_kit2.py $K $ROWS
rc=$?; echo BUILD_EXIT $rc $(date +%T)
[ $rc = 0 ] || exit $rc
git -C $W checkout -q -- . ; git -C $W status --porcelain | head -3
ownchk pre-gate
bash $S/gen4/gate_kit.sh $K; tail -3 $S/gen4/gate_$K.log
echo ALL_DONE $(date +%T)
