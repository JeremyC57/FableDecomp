#!/bin/bash
# witsim.sh <run>: the land_check post witness stage (witness501s pre / one / derive / control, compile-only) on a symlink shadow of the
# worktree with the run landed: rows/ and tests/ over HEAD's files, HEADERS/ over rebuild/include, self_symbols from SELF_SYMBOLS.tsv,
# TABLE_CHANGES.tsv applied to reloc_bindings.tsv; rec from trksim (work/trk_sim.json). -> <run>/logs/witsim_*.log
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; n=$(basename $R); SH=$A/shadow_w; args=(); unset FABLE_HDR_OVERLAY
for a in $(cat $R/rows.txt); do f=$(cd $W && ls rebuild/src/compiled/*/*/*_$a.cpp 2>/dev/null | head -1); [ -z "$f" ] && f=$(awk -F'\t' -v a=$a '$1""==a""{print $2}' $R/NEWFILES.tsv); args+=("$f=$R/rows/$a.cpp")   # BEH56: new rows
  if [ -f $R/tests/${a}_test.cpp ]; then t=$(cd $W && ls rebuild/tests/*/*/*_${a}_test.cpp 2>/dev/null | head -1); [ -z "$t" ] && t=$(awk -F'\t' -v a=${a}_test '$1""==a""{print $2}' $R/NEWFILES.tsv); args+=("$t=$R/tests/${a}_test.cpp"); fi; done
[ -d $R/HEADERS ] && for h in $(cd $R/HEADERS && find . -name '*.h' | sed 's#^\./##'); do args+=("rebuild/include/$h=$R/HEADERS/$h"); done
python3 $A/tools/mkshadow.py $SH $W "${args[@]}" rebuild/oracles/self_symbols.tsv=$W/rebuild/oracles/self_symbols.tsv rebuild/oracles/reloc_bindings.tsv=$W/rebuild/oracles/reloc_bindings.tsv rebuild/oracles/auto-re-candidates.tsv=$W/rebuild/oracles/auto-re-candidates.tsv
[ -n "$CATADD" ] && cat $CATADD >> $SH/rebuild/oracles/auto-re-candidates.tsv   # BEH58: new rows need a catalog line (oracle form, outside the run dir)
[ -f $R/NEWFILES.tsv ] && python3 $A/tools/psadd.py $SH $R   # BEH56: new rows need a build_candidates entry
python3 - $SH $R <<'PY'
import sys
SH,R=sys.argv[1:3]; p=SH+'/rebuild/oracles/self_symbols.tsv'
new={l.split('\t')[0]:l.split('\t') for l in open(R+'/SELF_SYMBOLS.tsv').read().splitlines()[1:]}
out=[]
for l in open(p).read().splitlines():
    f=l.split('\t')
    if f[0] in new: f[1]=new[f[0]][1]; f[3]=new[f[0]][3]; new[f[0]]=None
    out.append('\t'.join(f))
out+=['\t'.join(v) for v in new.values() if v]   # BEH56: new rows
open(p,'w').write('\n'.join(out)+'\n')
PY
AT=$(find $W/tools -name apply_table.py | head -1); for t in TABLE_CHANGES.tsv HAND_TABLE_CHANGES.tsv; do [ -s $R/$t ] && FABLE_ROOT=$SH python3 $AT $R/$t | tail -1; done
WT=$A/tools/witness501s_sim.py; tag=ws_$n; export W501_ROOT=$SH FABLE_ROOT=$SH RV_A=$A/work/rv_$n W501_COMPILE_ONLY=1 W501_OWNER=COORD
rm -rf $RV_A; mkdir -p $RV_A; { cat $R/rows.txt; for x in $EXTRA; do echo $x; done; } | grep . > $RV_A/list.txt; cd $SH
: > $R/logs/witsim_one.log; python3 -I -B $WT pre $tag $RV_A/list.txt > $R/logs/witsim_pre.log 2>&1
for a in $(cat $RV_A/list.txt); do timeout 900 python3 -I -B $WT one $tag $a >> $R/logs/witsim_one.log 2>&1; done
REC=${REC:-$A/work/trk_sim.json}
python3 -I -B $WT derive $tag $REC --out $RV_A/derive > $R/logs/witsim_derive.log 2>&1; cp $RV_A/derive/summary.txt $R/logs/witsim_summary.txt 2>/dev/null
python3 -I -B $WT control $tag $REC > $R/logs/witsim_control.log 2>&1
tail -2 $R/logs/witsim_control.log; grep -c NOT_REPRODUCED $R/logs/witsim_control.log; ls $RV_A/derive/ | head
cd $A; rm -rf $SH
