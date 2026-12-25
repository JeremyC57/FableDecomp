# rwt.sh KIT ROW FUNC : rw.py + trial + asm diff
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; python3 $L/tools/rw.py $1 $2 $L/r/$1/sp/$2 && timeout 100 bash $L/r/trn19.sh $1 rw_$2.out $2; o=$L/r/$1/rw_$2.out; grep "^00" $o | sed 's/; text symbols.*//' | cut -c1-900; grep -q "^$2 EQUAL" $o || grep -q COMPILE $o || bash $L/tools/ad.sh $1 $2 "$3" ${4:-50}
