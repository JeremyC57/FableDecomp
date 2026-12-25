# sd.sh KIT: gate step 6b (kit/strongdef_check.py), 4c (calltargets.py) and 4d (rowdata.py) on the objects of a built kit, before the gate; cwd tree must be clean. Step 4 itself (regrade) compiles; the builder's own proof of each row (LEAFEQ.tsv: bytes and called names against HEAD) stands for it here
source ${ENVF:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/cb.sh}; cd $W; K=$1; O=$L/b/$K/_work/obj; X=$L/sd_$K; rm -rf $X; mkdir -p $X/own_head
[ -z "$(git --no-optional-locks status --porcelain -- rebuild | head -1)" ] || { echo "$K 6b: tree not clean"; exit 1; }
R=$(tail -n +2 $KITS/$K/OWNERS.tsv | cut -f1); for a in $R; do d=$X/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $d; cp $O/$a.new.obj $d/$a.obj; cp $O/$a.head.obj $X/own_head/$a.obj; done; echo $R | tr ' ' '\n' > $X/rows.txt
CENSUS_CACHE=${FC:-$S/census/cache} nice -n 10 python3 $LT/coordinator/kit/strongdef_check.py $KITS/$K $X $R > $L/$K.sd.txt 2>&1; r=$?; tail -n 6 $L/$K.sd.txt | cut -c1-300
nice -n 10 python3 -I $LT/coordinator/kit/calltargets.py $KITS/$K $X --exe "$FABLE_EXE" > $L/$K.4c.txt 2>&1; c=$?; grep '^BAD' $L/$K.4c.txt | head -5 | cut -c1-250; tail -1 $L/$K.4c.txt | cut -c1-250
nice -n 10 python3 -I $LT/coordinator/kit/rowdata.py $KITS/$K $X --exe "$FABLE_EXE" > $L/$K.4d.txt 2>&1; e=$?; grep -E '^(DIFFERS|NOT READ|NO OBJECT)' $L/$K.4d.txt | head -5 | cut -c1-250; tail -1 $L/$K.4d.txt | cut -c1-250
mkdir -p $L/keep_$K; cp $X/OUTSIDE_COPIES.txt $X/STRONGDEF*.txt $X/SAME* $L/keep_$K/ 2>/dev/null; echo "SD $K rc $((r+c+e)) (6b $r, 4c $c, 4d $e)"; rm -rf $X
