#!/usr/bin/env bash
# trkdry571.sh <name> [batch...]: trkdry569 plus the batches' new sources: work/trk/rebuild/build_candidates.ps1 is a COPY whose Source for
# each batch row points at batches/<b>/rows/<a>.cpp (absolute; naming_status joins it), so the tracker reads the new `// Leaf:` lines.
set -u
: ${S:?}; W=$S/w22/wfb1/P3; R=/home/user/FableDecomp; n=$1; shift; cd $W/work; export PYTHONDONTWRITEBYTECODE=1
[ -e $S/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused"; exit 3; }
cp $R/rebuild/oracles/reloc_bindings.tsv trk/rebuild/oracles/reloc_bindings.tsv
cp $R/rebuild/oracles/self_symbols.tsv trk/rebuild/oracles/self_symbols.tsv
[ -L trk/rebuild/build_candidates.ps1 ] && mv trk/rebuild/build_candidates.ps1 trk/rebuild/build_candidates.ps1.link_old
cp $R/rebuild/build_candidates.ps1 trk/rebuild/build_candidates.ps1
[ -L trk/rebuild/oracles/auto-re-candidates.tsv ] && mv trk/rebuild/oracles/auto-re-candidates.tsv trk/rebuild/oracles/auto-re-candidates.tsv.link_old
cp $R/rebuild/oracles/auto-re-candidates.tsv trk/rebuild/oracles/auto-re-candidates.tsv
md5sum $R/rebuild/oracles/reloc_bindings.tsv $R/rebuild/oracles/self_symbols.tsv $R/rebuild/build_candidates.ps1 > $W/tracker/${n}_inputs.md5
for b in "$@"; do for f in TABLE_CHANGES HAND_TABLE_CHANGES; do
  [ -f $W/batches/$b/$f.tsv ] && FABLE_ROOT=$W/work/trk python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py $W/batches/$b/$f.tsv | sed "s/^/$b $f: /"
done
python3 - $W/batches/$b $W/work/trk/rebuild $b <<'PY'
import sys, re, os
B, T, b = sys.argv[1:4]
rows = [l.strip() for l in open(B + '/rows.txt') if l.strip()]
ps = open(T + '/build_candidates.ps1', encoding='utf-8-sig').read(); n = 0
for a in rows:
    pat = re.compile(r"(Address = '%s'\s*\n\s*Module = '[^']*'\s*\n\s*Source = ')([^']*)(')" % a, re.I)
    ps, k = pat.subn(lambda m: m.group(1) + B + '/rows/' + a + '.cpp' + m.group(3), ps); n += k
open(T + '/build_candidates.ps1', 'w', encoding='utf-8').write(ps); print(b, 'Source redirected', n, 'of', len(rows))
ss = B + '/SELF_SYMBOLS.tsv'; tgt = T + '/oracles/self_symbols.tsv'
ch = {l.split('\t')[0]: l.split('\t') for l in open(ss).read().splitlines()[1:] if l.strip()}
L = open(tgt, encoding='utf-8').read().split('\n'); m = 0
for i, l in enumerate(L):
    f = l.split('\t')
    if f[0] in ch and f[1] != ch[f[0]][1]: f[1] = ch[f[0]][1]; f[2] = ch[f[0]][2]; L[i] = '\t'.join(f); m += 1
open(tgt, 'w', encoding='utf-8').write('\n'.join(L)); print(b, 'SELF_SYMBOLS changed', m)
cf = B + '/CATALOG.tsv'
if os.path.exists(cf):
    nm = {l.split('\t')[0]: l.split('\t')[2] for l in open(cf).read().splitlines()[1:] if l.split('\t')[1] == 'name'}
    c = T + '/oracles/auto-re-candidates.tsv'; L = open(c, encoding='utf-8').read().split('\n'); k = 0
    for i, l in enumerate(L):
        f = l.split('\t')
        if f[0] in nm: f[1] = nm[f[0]]; L[i] = '\t'.join(f); k += 1
    open(c, 'w', encoding='utf-8').write('\n'.join(L)); print(b, 'CATALOG names changed', k)
PY
done
mkdir -p $W/work/trk_out_$n
timeout 1800 python3 trk/tools/decomp_pipeline/naming_status.py --out $W/work/trk_out_$n --dump-rec $W/tracker/${n}_rec.json | tail -1
