# after.sh KIT BASE10: waits for BPDONE, then movtab, fill, usedck, presha; output r/KIT.after.out
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; K=$1
until grep -q BPDONE $L/$K.chain.log 2>/dev/null; do sleep 8; done
sed -i 's/, 0x::C/, (anonymous namespace)::C/g; s/(0x::C/((anonymous namespace)::C/g' $L/r/$K.draft.md
B=$2; [ -n "$B" ] || B=$(sed -n 's/.* base \([0-9a-f]\{10\}\).*/\1/p' $L/$K.chain.log | head -1)
echo "OUTSIDE COPIES THAT DIFFER: $(grep -c ^OUTSIDE $L/keep_$K/OUTSIDE_COPIES.txt 2>/dev/null)   $(grep STOP6B $L/$K.pb.log)"; grep -q PRECHECK_PASS $L/$K.pb.log || { echo "NO PRECHECK_PASS"; tail -5 $L/$K.pb.log; exit 1; }
source $L/cb.sh; cd $S/wt_cb4_t; grep -q SHORTTABLES $L/r/$K.draft.md && python3 $L/r/vtreadme.py $K $L/r/$K.draft.md; python3 $L/tools/movtab.py $K $L/r/$K.draft.md; python3 $L/tools/fill.py $K $L/r/$K.draft.md $B; bash $L/tools/usedck.sh $K; bash $L/r/ownlink.sh $K; bash $L/tools/presha.sh $K
