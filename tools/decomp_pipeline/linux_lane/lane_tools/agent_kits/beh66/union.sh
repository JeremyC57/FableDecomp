#!/bin/bash
# union.sh <name> <run>...: work/<name> = the runs merged (rows, tests, rows.txt, SELF_SYMBOLS, TABLE_CHANGES, NEWFILES, HEADERS, relabel), then trksim2 + witsim on it
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
N=$1; shift; U=$A/work/$N; rm -rf $U; mkdir -p $U/rows $U/tests $U/logs; : > $U/rows.txt
echo -e "address\tsymbol\tstatus\tleaf_given" > $U/SELF_SYMBOLS.tsv; echo -e "action\tsymbol\ttarget\twitness\tnote" > $U/TABLE_CHANGES.tsv; echo -e "address\tpath" > $U/NEWFILES.tsv
for r in "$@"; do R=$A/runs/$r; cat $R/rows.txt >> $U/rows.txt; cp $R/rows/*.cpp $U/rows/; cp $R/tests/*.cpp $U/tests/ 2>/dev/null
  tail -n +2 $R/SELF_SYMBOLS.tsv >> $U/SELF_SYMBOLS.tsv; tail -n +2 $R/TABLE_CHANGES.tsv >> $U/TABLE_CHANGES.tsv; [ -f $R/NEWFILES.tsv ] && tail -n +2 $R/NEWFILES.tsv >> $U/NEWFILES.tsv
  [ -f $R/relabel.tsv ] && cat $R/relabel.tsv >> $U/relabel.tsv; [ -f $R/DESCRIPTIVE_REMOVE.tsv ] && cat $R/DESCRIPTIVE_REMOVE.tsv >> $U/DESCRIPTIVE_REMOVE.tsv; [ -d $R/HEADERS ] && cp -r $R/HEADERS $U/; done
[ $(wc -l < $U/NEWFILES.tsv) -gt 1 ] || rm $U/NEWFILES.tsv
bash $A/tools/trksim2.sh $U > $U/logs/trksim2.txt 2>&1; echo "moves: $(tail -n +2 $U/EXPECTED_MOVES.tsv | wc -l)"; tail -n +2 $U/EXPECTED_MOVES.tsv
bash $A/tools/witsim.sh $U 2>&1 | tail -6
