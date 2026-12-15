#!/bin/bash
# regen.sh [WORKTREE] : rebuild t02's tables and expected files at the current origin/FullDecomp, once t01 has landed there (t02 is
# measured on the table after t01: land_check stops with "regenerate" or "not the table the kit was measured on" otherwise).
# Runs in a scratch worktree (default $S/wt_regen_t02), never in the shared checkout:
#   1. census cache delta (census tools/inv.py BASE -> HEAD, tools/drv.py cache misses) and the never-recorded list (agg.py)
#   2. fresh objects of the binders t02's linkage class reads (tools/fid.py over LINKAGE.tsv's witnesses + the held two-target binders)
#   3. tools/mk_t02.py (TABLE_CHANGES / WITNESS_PROOF / LINKAGE / CLASSES / AUDIT), BASE, TABLE_SHA1_BEFORE, VT_ROWS.txt
#   4. land_check.sh with MEASURE=1 (EXPECTED_MOVES / SPELLING_MOVES / PK / VT / DESCRIPTIVE deltas, MULTI_AFTER, CONFLICT_DELTA)
# Env: S. The census cache ($S/census/cache) is lane scratch.
set -u -o pipefail
: "${S:?set S}"; N=$(cd "$(dirname "$0")/.." && pwd); KIT=$(basename $N); R=$(git -C "$N" rev-parse --show-toplevel 2>/dev/null || echo /home/user/FableDecomp)
NR=rebuild/candidates/manual/pending/2026-12-15_advisor_work/$KIT
W=${1:-$S/wt_regen_$KIT}; CT=$R/rebuild/candidates/manual/pending/2026-12-14_full_census/tools
stop() { echo "REGEN_STOP $*"; exit 1; }
[ "$W" = /home/user/FableDecomp ] && stop "never in the shared checkout"
git -C $R fetch -q origin FullDecomp || stop fetch
if [ -d $W ]; then git -C $W checkout -q --detach origin/FullDecomp || stop checkout; else git -C $R worktree add -q --detach $W origin/FullDecomp || stop worktree; fi
OLD=$(cat $N/BASE); NEW=$(git -C $W rev-parse HEAD); echo "regen $KIT: $OLD -> $NEW"
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$W S PYTHONDONTWRITEBYTECODE=1
mkdir -p $S/census/logs $S/census/work $S/regen_$KIT
python3 $CT/inv.py $W $OLD $NEW $S/census/cache --apply || stop inv
(cd $W && CENSUS_TAG=regen- CENSUS_OVERRIDE=$CT/ovr.json python3 $CT/drv.py 0 1) || stop drv
rm -rf "${S:?}"/census/work/wregen-*
(cd $W && python3 $CT/agg.py $W $S/census/cache $S/regen_$KIT/agg) > $S/regen_$KIT/agg.log 2>&1 || stop agg
K=$W/$NR; rm -rf "${K:?}"; mkdir -p $(dirname $K); cp -r $N $K
# the binders the linkage class reads: LINKAGE witnesses + every binder of a held two-target line (CLASSES.tsv column witness)
(awk -F'\t' 'NR>1{print $3}' $N/LINKAGE.tsv; awk -F'\t' 'NR>1{print $4}' $N/CLASSES.tsv) | grep -E '^[0-9a-f]{8}$' | sort -u > $S/regen_$KIT/link_rows.txt
rm -rf "${S:?}/regen_$KIT/fid"; (cd $W && FID_KEEP=$S/regen_$KIT/link_rows.txt CENSUS_OVERRIDE=$CT/ovr.json FID_DIR=$S/regen_$KIT/fid python3 $K/tools/fid.py $S/regen_$KIT/link_rows.txt) > $S/regen_$KIT/fid.log 2>&1 || stop fid
(cd $W && python3 $K/tools/mk_t02.py $W $S/census/cache $S/regen_$KIT/agg/NEVER_RECORDED.tsv rebuild/oracles/reloc_bindings.tsv $S/regen_$KIT/fid/objects.tsv $S/regen_$KIT/out) || stop mk_t02
cp $S/regen_$KIT/out/{TABLE_CHANGES.tsv,WITNESS_PROOF.tsv,LINKAGE.tsv,CLASSES.tsv,AUDIT.tsv} $K/
awk -F'\t' 'NR>1 && $2 ~ /^\?\?_7/ {print $4}' $K/TABLE_CHANGES.tsv | sort -u | tr '\n' ' ' > $K/VT_ROWS.txt
rm -f $K/MULTI_AFTER $K/CONFLICT_DELTA.tsv
echo $NEW > $K/BASE; sha1sum $W/rebuild/oracles/reloc_bindings.tsv | cut -c1-40 > $K/TABLE_SHA1_BEFORE
(cd $W && MEASURE=1 bash $K/land_check.sh $S/regen_$KIT/lc) > $S/regen_$KIT/land_check.log 2>&1 || { tail -5 $S/regen_$KIT/land_check.log; stop land_check; }
git -C $W checkout -q -- rebuild/oracles/reloc_bindings.tsv
tail -3 $S/regen_$KIT/land_check.log; echo "REGEN_OK $KIT at $NEW: $K"
