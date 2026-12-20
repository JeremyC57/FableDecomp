#!/bin/bash
# hb.sh KIT "cleared" "notes"
source /tmp/claude-0/s/990992108023/scratchpad/p9_b1c.env; K=$1; O=$FABLE_KITS_OUT/$K
grep -q "KIT_${K}_GATES_PASS" $O/logs/land_check.log || { echo "NOPASS $K"; exit 1; }
[ -z "$(grep -rl /tmp/claude $O)" ] || { echo "SCRATCH PATH in $K"; exit 1; }
F=$(($(wc -l < $O/FILES.tsv)-1)); [ $F -ge 1 ] || { echo "EMPTY FILES $K"; exit 1; }
E=$(grep -c "owners: 0$" $O/logs/land_check.log); [ "$E" = 0 ] || { echo "GATE READ 0 ROWS $K"; exit 1; }
G=$S/p9_b1c/gate/$K; if ls $G/OUTSIDE_COPIES*.txt >/dev/null 2>&1 && [ -n "$(cat $G/OUTSIDE_COPIES*.txt)" ]; then cp $G/OUTSIDE_COPIES*.txt $O/logs/; grep -q "OUTSIDE_COPIES" $O/README.md || { echo "OUTSIDE COPIES listed but no README line in $K"; exit 1; }; fi
B=$(cat $S/p9_b1c/kitwork/$K/BASE); R=$(($(wc -l < $O/SELF_SYMBOLS.tsv)-1)); M=$(($(wc -l < $O/EXPECTED_MOVES.tsv)-1)); R=$(($(wc -l < $S/p9_b1c/kits/$K/KIT.tsv)-1))
printf '%s\tKIT %s — KIT_%s_GATES_PASS\t%s\tbase %s\trows %s\tmoves %s\tcleared %s\t%s\n' "$(date -u +%FT%TZ)" $K $K $O $B $R $M "$2" "$3" >> $S/p9_b1c/HANDBACK.log; echo "HB $K base $B rows $R moves $M"
