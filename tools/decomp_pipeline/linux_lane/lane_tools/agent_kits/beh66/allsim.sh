#!/bin/bash
# allsim.sh <run>...: one trksim2 over the union of the runs (rows, SELF_SYMBOLS, TABLE_CHANGES) -> $A/EXPECTED_MOVES_ALL.tsv
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
U=$A/work/ALL; rm -rf $U; mkdir -p $U/rows; : > $U/rows.txt; echo -e "address\tsymbol\tstatus\tleaf_given" > $U/SELF_SYMBOLS.tsv; echo -e "action\tsymbol\ttarget\twitness\tnote" > $U/TABLE_CHANGES.tsv
for r in "$@"; do R=$A/runs/$r; cat $R/rows.txt >> $U/rows.txt; cp $R/rows/*.cpp $U/rows/; tail -n +2 $R/SELF_SYMBOLS.tsv >> $U/SELF_SYMBOLS.tsv; tail -n +2 $R/TABLE_CHANGES.tsv >> $U/TABLE_CHANGES.tsv; [ -f $R/relabel.tsv ] && cat $R/relabel.tsv >> $U/relabel.tsv; done   # BEH55: relabel lines too
bash $A/tools/trksim2.sh $U > /dev/null; cp $U/EXPECTED_MOVES.tsv $A/EXPECTED_MOVES_ALL.tsv; cat $A/EXPECTED_MOVES_ALL.tsv | tail -n +2 | awk '{print $2" -> "$3}' | sort | uniq -c
