#!/bin/bash
# step4.sh KIT OUT: gate steps 4 (regrade with includers), 4c (call targets) and 4d (row data) with the gate's own tools, in the tree $W where the pre-check left the kit applied
[ -n "$1" ] && [ -n "$2" ] || { echo "usage: step4.sh KIT OUT; nothing was done"; exit 2; }; K=$KITS/$1; O=$2; cd $W || exit 1; LT=tools/decomp_pipeline/linux_lane/lane_tools; KT=$LT/coordinator/kit; LC=$LT/coordinator; mkdir -p $O/rs $O/rp; export LANDVERIFY_WORK=$O/lv
hp=$(cat $K/HDR_AS_HEAD.txt 2>/dev/null); st=$(grep -v -x -F -f <(grep . $K/HDR_AS_HEAD.txt 2>/dev/null || echo NONE) $K/rows.txt | tr '\n' ' '); n=0; : > $O/v.log
if [ -n "$st" ]; then python3 $LT/recheck.py $O/rs --with-includers $st > $O/recheck.txt 2>&1 || echo "STOP4 recheck"
 LANDVERIFY_CLEANUP_DIR=$K LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 python3 -u $KT/vland_par.py $O/rs/payload.json $O/rs/oracle.tsv --recheck-landed >> $O/v.log 2>&1 </dev/null
 n=$(python3 -c "import json;print(len(json.load(open('$O/rs/payload.json'))['result']['authored']))"); fi
if [ -n "$hp" ]; then python3 $LT/recheck.py $O/rp --with-includers $hp >> $O/recheck.txt 2>&1 || echo "STOP4 recheck_hp"
 LANDVERIFY_STRICT_LEAF=1 python3 -u $KT/vland_par.py $O/rp/payload.json $O/rp/oracle.tsv --recheck-landed >> $O/v.log 2>&1 </dev/null
 n=$((n + $(python3 -c "import json;print(len(json.load(open('$O/rp/payload.json'))['result']['authored']))"))); fi
ok=$(grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS ' $O/v.log); echo "step4 regrade $ok / $n"; [ "$ok" = "$n" ] || { echo "STOP4 regrade"; grep -E "SECOND_TARGET|MISMATCH|FAIL|NOT_|error" $O/v.log | cut -c1-250 | head -20; }
grep -E '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH)[A-Z_]*\[' $O/v.log && echo "STOP4 swept flag"
python3 -I $LC/kit/calltargets.py $K $O --exe "$FABLE_EXE" > $O/CALLTARGETS.txt 2>&1; rc=$?; grep '^BAD' $O/CALLTARGETS.txt | cut -c1-300 | head; tail -1 $O/CALLTARGETS.txt; [ $rc = 0 ] || echo "STOP4c rc $rc"
python3 -I $KT/rowdata.py $K $O --exe "$FABLE_EXE" > $O/ROWDATA.txt 2>&1; rc=$?; grep -E '^(DIFFERS|NOT READ|NO OBJECT)' $O/ROWDATA.txt | cut -c1-300 | head; tail -1 $O/ROWDATA.txt; [ $rc = 0 ] || echo "STOP4d rc $rc"
