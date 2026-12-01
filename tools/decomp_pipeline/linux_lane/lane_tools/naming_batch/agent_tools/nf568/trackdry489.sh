#!/usr/bin/env bash
# trackdry489.sh <batch...>: tracker dry run (trackdry481 + self changes). Resets work/trk's reloc_bindings.tsv AND self_symbols.tsv from
# the repo, applies each batch's TABLE_CHANGES.tsv / HAND_TABLE_CHANGES.tsv (apply_table.py, FABLE_ROOT=work/trk) and SELF_SYMBOLS.tsv
# (column 2 symbol and column 3 status of the address's self_symbols line, so a self rename is counted), runs naming_status.py from
# work/trk with --dump-rec, and diffs every address's status against work/trk_base_rec.json.
source /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/tools/guard568.sh
: ${S:?}; W=$S/w22/agentNF568; R=/home/user/FableDecomp; cd $W/work; export PYTHONDONTWRITEBYTECODE=1
cp $R/rebuild/oracles/reloc_bindings.tsv trk/rebuild/oracles/reloc_bindings.tsv
cp $R/rebuild/oracles/self_symbols.tsv trk/rebuild/oracles/self_symbols.tsv
for b in "$@"; do for f in TABLE_CHANGES HAND_TABLE_CHANGES; do
  [ -f $W/batches/$b/$f.tsv ] && FABLE_ROOT=$W/work/trk python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py $W/batches/$b/$f.tsv | sed "s/^/$b $f: /"
done
[ -f $W/batches/$b/SELF_SYMBOLS.tsv ] && python3 - $W/batches/$b/SELF_SYMBOLS.tsv $W/work/trk/rebuild/oracles/self_symbols.tsv $b <<'PY'
import sys
ss, tgt, b = sys.argv[1:4]; ch = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(ss).read().splitlines()[1:] if l.strip()}
L = open(tgt, encoding='utf-8').read().split('\n'); n = 0
for i, l in enumerate(L):
    f = l.split('\t')
    if f[0] in ch: f[1] = ch[f[0]][1]; f[2] = ch[f[0]][2]; L[i] = '\t'.join(f); n += 1
open(tgt, 'w', encoding='utf-8').write('\n'.join(L)); print(b, 'SELF_SYMBOLS applied', n, 'of', len(ch))
PY
done
timeout 1800 python3 trk/tools/decomp_pipeline/naming_status.py --out $W/work/trk_new --dump-rec $W/work/trk_new_rec.json | tail -1
python3 - $W <<'PY'
import json, sys, collections
W = sys.argv[1]
a = json.load(open(W + '/work/trk_base_rec.json')); b = json.load(open(W + '/work/trk_new_rec.json'))
def idx(x): return {r.get('target') or r.get('address'): r.get('status') for r in (x if isinstance(x, list) else x.values())}
A, B = idx(a), idx(b); ch = collections.Counter((A.get(k), B.get(k)) for k in set(A) | set(B) if A.get(k) != B.get(k))
print('status changes:', dict(ch))
for k in sorted(set(A) | set(B)):
    if A.get(k) != B.get(k): print('  ', k, A.get(k), '->', B.get(k))
PY
