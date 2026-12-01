#!/usr/bin/env bash
# trkdry569.sh <name> [batch...]: tracker dry run in work/trk (table + self_symbols copied from the repo, the other oracles symlinked).
# Applies each batch's TABLE_CHANGES / HAND_TABLE_CHANGES (apply_table.py, FABLE_ROOT=work/trk) and SELF_SYMBOLS (col 2 / 3 of that
# address's self_symbols line), runs naming_status --dump-rec into tracker/<name>_rec.json. With no batch it is the same-tree base.
set -u
: ${S:?}; W=$S/w22/agentNF569; R=/home/user/FableDecomp; n=$1; shift; cd $W/work; export PYTHONDONTWRITEBYTECODE=1
cp $R/rebuild/oracles/reloc_bindings.tsv trk/rebuild/oracles/reloc_bindings.tsv
cp $R/rebuild/oracles/self_symbols.tsv trk/rebuild/oracles/self_symbols.tsv
md5sum $R/rebuild/oracles/reloc_bindings.tsv $R/rebuild/oracles/self_symbols.tsv > $W/tracker/${n}_inputs.md5
for b in "$@"; do for f in TABLE_CHANGES HAND_TABLE_CHANGES; do
  [ -f $W/batches/$b/$f.tsv ] && FABLE_ROOT=$W/work/trk python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py $W/batches/$b/$f.tsv | sed "s/^/$b $f: /"
done
[ -f $W/batches/$b/SELF_SYMBOLS.tsv ] && python3 - $W/batches/$b/SELF_SYMBOLS.tsv $W/work/trk/rebuild/oracles/self_symbols.tsv $b <<'PY'
import sys
ss, tgt, b = sys.argv[1:4]; ch = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(ss).read().splitlines()[1:] if l.strip()}
L = open(tgt, encoding='utf-8').read().split('\n'); n = 0
for i, l in enumerate(L):
    f = l.split('\t')
    if f[0] in ch and f[1] != ch[f[0]][1]: f[1] = ch[f[0]][1]; f[2] = ch[f[0]][2]; L[i] = '\t'.join(f); n += 1
open(tgt, 'w', encoding='utf-8').write('\n'.join(L)); print(b, 'SELF_SYMBOLS changed', n, 'of', len(ch))
PY
done
mkdir -p $W/work/trk_out_$n
timeout 1800 python3 trk/tools/decomp_pipeline/naming_status.py --out $W/work/trk_out_$n --dump-rec $W/tracker/${n}_rec.json | tail -1
