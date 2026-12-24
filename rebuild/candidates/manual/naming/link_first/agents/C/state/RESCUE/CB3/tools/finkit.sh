# finkit.sh KIT DRAFT [nofill]: README from the draft + the checks after the pre-check. ends with FINKITDONE
K=$1; DRAFT=$2; NOFILL=$3; L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3; source $L/n.sh; cd $W; D=$KITS/$K
B=$(grep -o "CHAINDONE $K [0-9a-f]*" $L/$K.chain.log | tail -1 | awk '{print substr($3,1,10)}')
[ -n "$NOFILL" ] || { echo "== fill $B"; python3 $L/tools/fill.py $K $DRAFT $B 2>&1 | cut -c1-300; }
echo "== neqold"; python3 $L/tools/neqold.py $K readme 2>&1 | tail -3 | cut -c1-300
echo "== usedcol"; python3 $L/tools/usedcol.py $K 2>&1 | tail -3 | cut -c1-300
echo "== usedck"; bash $L/tools/usedck.sh $K 2>&1 | tail -6 | cut -c1-300
echo "== names_chk"; bash $L/tools/names_chk.sh $K 2>&1 | tail -4 | cut -c1-300
cd $W; echo "== dircheck"; python3 $L/tools/dircheck.py $K obj 2>&1 | tail -4 | cut -c1-300
echo "== sigck"; python3 $L/tools/sigck.py $K obj 2>&1 | tail -4 | cut -c1-300
echo "== overlap"; bash $L/tools/ovl.sh $K 2>&1 | tail -2 | cut -c1-300
cat $L/tools/presha.sh > /dev/null; env -i HOME=$HOME PATH=$PATH bash $L/tools/presha.sh $K 2>&1 | tail -30
bash $L/tools/shas.sh $K; grep -n "GATEDSHA\|TODO\|JOINED\|EFFECT\|PREBASE\|BASESHA" $D/README.md | cut -c1-160
echo FINKITDONE $K
