#!/bin/bash
# final.sh : move the census worktree to the shared HEAD, compile the delta, aggregate everything into $S/census/out
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; C=$S/census; W=$S/wt_census; export S
OLD=$(git -C $W rev-parse HEAD); NEW=$(git -C /home/user/FableDecomp rev-parse HEAD)
if [ "$OLD" != "$NEW" ]; then
  git -C $W checkout -q --detach $NEW
  python3 $C/inv.py $W $OLD $NEW $C/cache --apply
fi
echo "HEAD $NEW"
source $S/wine/env.sh
export FABLE_ROOT=$W FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 CENSUS_OVERRIDE=$C/ovr.json
cd $W
for w in 0 1; do CENSUS_TAG=delta- python3 $C/drv.py $w 2 > $C/logs/delta-$w.out 2>&1 & done; wait
rm -rf $C/work/wdelta-*
tail -qn1 $C/logs/wdelta-0.log $C/logs/wdelta-1.log
# library proofs for every LIBRARY row (cheap)
L=$(cd $C/cache && find . -name '*.tsv' -exec grep -l "^#	LIBRARY" {} + | sed 's|./||' | cut -c1-8 | sort -u)
python3 $C/libproof.py $C/libproof.tsv $L > $C/libproof.log 2>&1
rm -rf $C/out; mkdir -p $C/out/census $C/out/fix4 $C/out/trk
# the real tracker on HEAD
python3 tools/decomp_pipeline/naming_status.py --out $C/out/trk/real --dump-rec $C/out/trk/real.json > $C/out/trk/real.log 2>&1
$C/mkroot.sh $C/troot_obj
python3 $C/nw.py $W $C/cache $C/libproof.tsv $C/out/trk/real.json $C/troot_obj $C/out/census > $C/out/census_nw.log 2>&1
python3 $C/agg.py $W $C/cache $C/out/fix4 > $C/out/fix4_agg.log 2>&1
# fix4: dry run, then apply in a tracker root, tracker before/after
$C/mkroot.sh $C/troot_fix
FABLE_ROOT=$C/troot_fix python3 tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py $C/out/fix4/TABLE_CHANGES.tsv --dry > $C/out/fix4/apply_dry.log 2>&1 || true
python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/bindings_multi_check.py $C/troot_fix/rebuild/oracles/reloc_bindings.tsv > $C/out/fix4/multi_before.log
FABLE_ROOT=$C/troot_fix python3 tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py $C/out/fix4/TABLE_CHANGES.tsv > $C/out/fix4/apply.log 2>&1
python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/bindings_multi_check.py $C/troot_fix/rebuild/oracles/reloc_bindings.tsv > $C/out/fix4/multi_after.log
(cd $C/troot_fix && python3 tools/decomp_pipeline/naming_status.py --out $C/out/trk/fix --dump-rec $C/out/trk/fix.json > $C/out/trk/fix.log 2>&1)
python3 $C/mv.py $C/out/trk/real.json $C/out/trk/fix.json $C/out/fix4/EXPECTED_MOVES.tsv > $C/out/fix4/moves.log
# never-recorded: predicted effect on top of fix4 (adds whose symbol is not already at another target)
python3 - $C/out/fix4/NEVER_RECORDED.tsv $C/troot_fix/rebuild/oracles/reloc_bindings.tsv $C/out/fix4/_nev_changes.tsv <<'EOF'
import sys, collections
nev = [l.split('\t') for l in open(sys.argv[1]).read().splitlines()[1:]]
tb = collections.defaultdict(set)
for l in open(sys.argv[2]).read().splitlines()[1:]:
    s, t, w = l.split('\t'); tb[s].add(t)
ns = collections.defaultdict(set)
for x in nev: ns[x[1]].add(x[2])
out = ['action\tsymbol\ttarget\twitness\tnote']; held = 0
for x in nev:
    if (tb.get(x[1], set()) | ns[x[1]]) - {x[2]}: held += 1; continue
    out.append(f'add\t{x[1]}\t{x[2]}\t{x[3]}\tnever recorded ({x[0]})')
open(sys.argv[3], 'w').write('\n'.join(out) + '\n'); print(len(out) - 1, 'never-recorded adds simulated;', held, 'held (symbol at another target)')
EOF
cp -r $C/troot_fix/rebuild/oracles/reloc_bindings.tsv $C/out/fix4/_after_fix4.tsv
$C/mkroot.sh $C/troot_nev; cp $C/out/fix4/_after_fix4.tsv $C/troot_nev/rebuild/oracles/reloc_bindings.tsv
FABLE_ROOT=$C/troot_nev python3 tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py $C/out/fix4/_nev_changes.tsv > $C/out/fix4/nev_apply.log 2>&1 || true
(cd $C/troot_nev && python3 tools/decomp_pipeline/naming_status.py --out $C/out/trk/nev --dump-rec $C/out/trk/nev.json > $C/out/trk/nev.log 2>&1)
python3 $C/mv.py $C/out/trk/fix.json $C/out/trk/nev.json $C/out/fix4/NEVER_RECORDED_MOVES.tsv > $C/out/fix4/nev_moves.log
echo FINAL_OK $NEW
