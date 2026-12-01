#!/usr/bin/env bash
# trkdry.sh <tag> <unitdir...>: tracker dry run in work/trk_<tag>: a sandbox root (docs / ghidra_out / refs / tools / rebuild/* symlinked to the
# repo; rebuild/oracles a real dir of per-file symlinks with reloc_bindings.tsv + self_symbols.tsv COPIED; rebuild/src/compiled per-dir
# symlinks, the dirs holding a unit row made real with per-file symlinks and the unit's rows/<a>.cpp copied over the landed Source name),
# each unit's TABLE_CHANGES / HAND_TABLE_CHANGES applied (apply_table, FABLE_ROOT=sandbox) and SELF_SYMBOLS applied (symbol + status), then
# naming_status.py from the sandbox (ROOT = sandbox) --dump-rec. Nothing is written in the repo.
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; A=$S/w22/agentHP37; R=/home/user/FableDecomp
export PYTHONDONTWRITEBYTECODE=1; T=$A/work/trk_$1; shift
python3 $A/tools/clean.py $A $T >/dev/null 2>&1; mkdir -p $T/rebuild/oracles $T/rebuild/src/compiled
for x in docs ghidra_out refs tools; do ln -sfn $R/$x $T/$x; done
for x in $R/rebuild/*; do n=$(basename $x); case $n in oracles|src) ;; *) ln -sfn $x $T/rebuild/$n;; esac; done
for x in $R/rebuild/oracles/*; do ln -sfn $x $T/rebuild/oracles/$(basename $x); done
for f in reloc_bindings.tsv self_symbols.tsv; do rm_target=$T/rebuild/oracles/$f; python3 $A/tools/clean.py $A $rm_target >/dev/null; [ -L $rm_target ] && { echo LINK_STILL_THERE; exit 1; }; cp $R/rebuild/oracles/$f $rm_target; done
for x in $R/rebuild/src/*; do n=$(basename $x); [ $n = compiled ] || ln -sfn $x $T/rebuild/src/$n; done
declare -A REAL; for U in "$@"; do for a in $(cat $U/rows.txt); do f=$(cd $R && ls rebuild/src/compiled/*/*/*_$a.cpp); REAL[$(dirname $f)]=1; done; done
for d1 in $R/rebuild/src/compiled/*; do n1=$(basename $d1); mkdir -p $T/rebuild/src/compiled/$n1
  for d2 in $d1/*; do rel=rebuild/src/compiled/$n1/$(basename $d2)
    if [ -n "${REAL[$rel]}" ]; then mkdir -p $T/$rel; for f in $d2/*; do ln -sfn $f $T/$rel/$(basename $f); done
    else ln -sfn $d2 $T/$rel; fi; done; done
for U in "$@"; do for a in $(cat $U/rows.txt); do f=$(cd $R && ls rebuild/src/compiled/*/*/*_$a.cpp); python3 $A/tools/clean.py $A $T/$f >/dev/null; [ -L $T/$f ] && { echo LINK_STILL_THERE; exit 1; }; cp $U/rows/$a.cpp $T/$f; done
  for f in TABLE_CHANGES HAND_TABLE_CHANGES; do [ -f $U/$f.tsv ] && FABLE_ROOT=$T python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py $U/$f.tsv | tail -2 | sed "s#^#$(basename $U) $f: #"; done
  python3 - $U/SELF_SYMBOLS.tsv $T/rebuild/oracles/self_symbols.tsv <<'PY'
import sys
ss, tgt = sys.argv[1:3]; ch = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(ss).read().splitlines()[1:] if l.strip()}
L = open(tgt, encoding='utf-8').read().split('\n'); n = 0
for i, l in enumerate(L):
    f = l.split('\t')
    if f[0] in ch: f[1] = ch[f[0]][1]; f[2] = ch[f[0]][2]; L[i] = '\t'.join(f); n += 1
open(tgt, 'w', encoding='utf-8').write('\n'.join(L)); print('SELF_SYMBOLS applied', n, 'of', len(ch))
PY
done
cd $T && timeout 1800 python3 $T/tools/decomp_pipeline/naming_status.py --out $T/out --dump-rec $T/after.json > $T/trk.log 2>&1; echo "rc=$?" >> $T/trk.log
echo JOBDONE > $T/done
