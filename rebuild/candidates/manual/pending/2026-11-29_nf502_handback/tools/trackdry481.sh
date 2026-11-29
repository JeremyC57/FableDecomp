#!/usr/bin/env bash
# trackdry481.sh <batch...>: tracker dry run. Resets work/trk's table copy from the repo, applies each batch's TABLE_CHANGES.tsv and
# HAND_TABLE_CHANGES.tsv with apply_table.py (FABLE_ROOT=work/trk, so only the copy is written), runs naming_status.py from work/trk
# (ROOT follows the script path) with --dump-rec, and diffs every address's status against the baseline (work/trk_base_rec.json).
: ${S:?}; W=$S/w22/agentNF502; R=/home/user/FableDecomp; cd $W/work; export PYTHONDONTWRITEBYTECODE=1
cp $R/rebuild/oracles/reloc_bindings.tsv trk/rebuild/oracles/reloc_bindings.tsv
for b in "$@"; do for f in TABLE_CHANGES HAND_TABLE_CHANGES; do
  [ -f $W/batches/$b/$f.tsv ] && FABLE_ROOT=$W/work/trk python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py $W/batches/$b/$f.tsv | sed "s/^/$b $f: /"
done; done
timeout 1800 python3 trk/tools/decomp_pipeline/naming_status.py --out $W/work/trk_new --dump-rec $W/work/trk_new_rec.json | tail -1
python3 - $W <<'PY'
import json, sys, collections
W = sys.argv[1]
a = json.load(open(W + '/work/trk_base_rec.json')); b = json.load(open(W + '/work/trk_new_rec.json'))
def idx(x): return {r.get('target') or r.get('address'): r.get('status') for r in (x if isinstance(x, list) else x.values())}
A, B = idx(a), idx(b); ch = collections.Counter((A.get(k), B.get(k)) for k in set(A) | set(B) if A.get(k) != B.get(k))
print('status changes:', dict(ch))
PY
