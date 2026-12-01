#!/usr/bin/env bash
# trkdry568.sh <batch> [<batch>...]: tracker dry run. Base: work/trkb (fresh sandbox, repo src, oracles copied now). New: work/trkn_<tag>
# (fresh sandbox, src overlaid with every batch's rows/, the batches' TABLE_CHANGES / HAND_TABLE_CHANGES applied with apply_table.py,
# SELF_SYMBOLS applied). naming_status.py --dump-rec on both, git shadowed by tools/stubbin/git; per-address status diff.
source /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/tools/guard568.sh
: ${S:?}; W=$S/w22/agentNF568; R=/home/user/FableDecomp; cd $W; export PYTHONDONTWRITEBYTECODE=1 PATH=$W/tools/stubbin:$PATH
tag=$(echo "$@" | tr ' ' '_')
if [ ! -f work/trkb_rec.json ]; then
  bash tools/mksb568.sh trkb && ln -sfn $R/rebuild/src work/trkb/rebuild/src
  timeout 1800 python3 work/trkb/tools/decomp_pipeline/naming_status.py --out $W/work/trkb_out --dump-rec $W/work/trkb_rec.json > work/trkb.log 2>&1
fi
bash tools/mksb568.sh trkn_$tag || exit 1
python3 tools/trkov568.py $W/work/trkn_$tag $(for b in "$@"; do echo $W/batches/$b/rows; done)
for b in "$@"; do for f in TABLE_CHANGES HAND_TABLE_CHANGES; do
  [ -f batches/$b/$f.tsv ] && FABLE_ROOT=$W/work/trkn_$tag python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py batches/$b/$f.tsv | sed "s/^/$b $f: /"
done
[ -f batches/$b/SELF_SYMBOLS.tsv ] && python3 - batches/$b/SELF_SYMBOLS.tsv work/trkn_$tag/rebuild/oracles/self_symbols.tsv $b <<'PY'
import sys
ss, tgt, b = sys.argv[1:4]; ch = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(ss).read().splitlines()[1:] if l.strip()}
L = open(tgt, encoding='utf-8').read().split('\n'); n = 0
for i, l in enumerate(L):
    f = l.split('\t')
    if f[0] in ch: f[1] = ch[f[0]][1]; f[2] = ch[f[0]][2]; L[i] = '\t'.join(f); n += 1; ch[f[0]] = None
miss = [a for a, v in ch.items() if v]
for a in miss:
    c = [x for x in open(ss).read().splitlines() if x.startswith(a + '\t')][0].split('\t')
    for i, l in enumerate(L[1:], 1):
        if l and l.split('\t')[0] > a: L.insert(i, '\t'.join([a, c[1], c[2], c[3] or c[1]])); n += 1; break
open(tgt, 'w', encoding='utf-8').write('\n'.join(L)); print(b, 'SELF_SYMBOLS applied', n)
PY
done
timeout 1800 python3 work/trkn_$tag/tools/decomp_pipeline/naming_status.py --out $W/work/trkn_${tag}_out --dump-rec $W/work/trkn_${tag}_rec.json > work/trkn_$tag.log 2>&1
python3 - $W/work/trkb_rec.json $W/work/trkn_${tag}_rec.json <<'PY'
import json, sys, collections
a = json.load(open(sys.argv[1])); b = json.load(open(sys.argv[2]))
def idx(x): return {(r.get('target') or r.get('address')): r for r in (x if isinstance(x, list) else x.values())}
A, B = idx(a), idx(b); ch = collections.Counter((A.get(k, {}).get('status'), B.get(k, {}).get('status')) for k in set(A) | set(B) if A.get(k, {}).get('status') != B.get(k, {}).get('status'))
print('status changes:', dict(ch))
for k in sorted(set(A) | set(B)):
    x, y = A.get(k, {}), B.get(k, {})
    if x.get('status') != y.get('status') or x.get('n_spellings') != y.get('n_spellings'): print('  ', k, x.get('status'), x.get('n_spellings'), '->', y.get('status'), y.get('n_spellings'))
PY
echo TRK_DONE
