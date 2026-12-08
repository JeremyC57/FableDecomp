#!/bin/bash
# wit.sh <label> <run>...: land_check post's witness stage (witness501s pre/one/derive/control, compile-only) on the trkrun sandbox
# x/trk_<label>/after/sbx (the runs' sources at their landed paths + the after tables), with its rec.json; output x/wit_<label>/
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF50; L=$1; shift; SB=$A/x/trk_$L/after/sbx; O=$A/x/wit_$L; rm -rf $O; mkdir -p $O
WT=$A/gen/witness501s_sim.py; export W501_SIM_ROOT=$SB
{ cat $(for r in "$@"; do echo $A/runs/$r/rows.txt; done); for x in ${EXTRA:-}; do echo $x; done; } > $O/rw.txt
export FABLE_ROOT=$SB RV_A=$O/rv W501_COMPILE_ONLY=1 W501_OWNER=COORD; cd $SB
python3 -B $WT pre wit $O/rw.txt > $O/rw.log 2>&1
for a in $(cat $O/rw.txt); do timeout 900 python3 -B $WT one wit $a >> $O/rw.log 2>&1; done
python3 -B $WT derive wit $A/x/trk_$L/after/rec.json --out $O/derive --table $SB/rebuild/oracles/reloc_bindings.tsv >> $O/rw.log 2>&1
python3 -B $WT control wit $A/x/trk_$L/after/rec.json --table $SB/rebuild/oracles/reloc_bindings.tsv > $O/control.log 2>&1
tail -3 $O/control.log; cat $O/derive/summary.txt 2>/dev/null | head -8; ls $O/derive 2>/dev/null
