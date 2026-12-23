# mkho.sh kNN KIT TRIALBASE [PRE.patch]
source LANEROOT/p9_b6/env2; cd $S/p9_b6; k=$1; K=$S/p9_b6/$k; H=$S/sr/handover/$2; mkdir -p $H
bash tools/throw.sh | tail -1; base=$(git -C $W log -1 --format=%H)
for f in $k/thin/*.cpp $k/ho/src/*.cpp; do [ -e $f ] || continue; a=$(basename $f .cpp); git -C $W diff --name-only $3 HEAD -- rebuild/src rebuild/tests | grep -- "$a" | sed 's/^/CHANGED SINCE TRIAL /'; done
if [ -n "$4" ]; then git -C $W apply $4 || { echo "PRE FAIL"; exit 1; }; git -C $W add -A rebuild; git -C $W -c user.name=b6 -c user.email=b6@localhost commit -q -m "THROWAWAY (never pushed)"; fi
python3 $k/hdr.py $W || echo "HDR FAIL"
python3 $k/apply.py | tail -2 || echo "APPLY FAIL"
for f in $k/ho/src/*.cpp $k/ho/tests/*_test.cpp; do [ -e $f ] || continue; b=$(basename $f .cpp); p=$(git -C $W ls-files "rebuild/*_$b.cpp"); [ $(echo "$p" | wc -l) = 1 ] || { echo "HO? $b $p"; continue; }; if grep -q $'\r' $W/$p; then sed 's/\r$//;s/$/\r/' $f > $W/$p; else cp $f $W/$p; fi; done
cd $W; git add -N rebuild/include rebuild/src rebuild/tests; git diff --binary -- rebuild/include rebuild/src rebuild/tests > $H/edits.patch
git diff --stat -- rebuild | tail -1; git reset -q --hard; git clean -fdq -- rebuild
git apply --check $H/edits.patch && echo "CHECK OK base $base ${4:+plus $4} $(stat -c %s $H/edits.patch) bytes"
