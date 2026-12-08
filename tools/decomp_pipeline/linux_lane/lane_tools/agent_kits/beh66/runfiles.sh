#!/bin/bash
# runfiles.sh <run>: evidence (catalog lengths) + empty record files a run lacks (HAND_TABLE_CHANGES, DESCRIPTIVE_NAMES, R522_7, HELD, NAME_FIXES)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; args=(); for a in $(cat $R/rows.txt); do n=$(awk -F'\t' -v a=$a '$1==a{print $3}' $W/rebuild/oracles/auto-re-candidates.tsv); args+=($a ${n:-512}); done
bash $A/tools/evid.sh $R "${args[@]}"
[ -f $R/HAND_TABLE_CHANGES.tsv ] || echo -e "action\tsymbol\ttarget\twitness\tnote" > $R/HAND_TABLE_CHANGES.tsv
[ -f $R/DESCRIPTIVE_NAMES.tsv ] || echo -e "address\tname\tbasis" > $R/DESCRIPTIVE_NAMES.tsv
[ -f $R/R522_7.tsv ] || echo -e "address\tnote" > $R/R522_7.tsv
[ -f $R/HELD.tsv ] || echo -e "address\trow\treason\twhat it needs" > $R/HELD.tsv
ls $R/evidence | wc -l
