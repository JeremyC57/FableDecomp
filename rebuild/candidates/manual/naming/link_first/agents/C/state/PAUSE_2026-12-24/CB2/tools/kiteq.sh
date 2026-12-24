# kiteq.sh PATCH : rows whose preprocessed text changes by the headers of PATCH alone (should be 0: add-only opt-ins, asserts pinned), against the include tree of W
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $L/t; R=$L/c1f/eqk; mkdir -p $R/n; rsync -a --delete $W/rebuild/include/ $R/n/include/ 2>/dev/null || { rm -rf "${R:?}/n/include"; cp -r $W/rebuild/include $R/n/include; }
H=$(grep "^+++" $1 | sed 's#+++ b/##' | grep rebuild/include/); for x in $H; do mkdir -p $R/n/include/$(dirname ${x#rebuild/include/}); cp $L/t/$x $R/n/include/${x#rebuild/include/}; done
cd $W; names=$(for x in $H; do basename $x; done | sort -u); for i in 1 2 3; do r=$(grep -rlE "#include \"[^\"]*($(echo $names | tr ' ' '|'))\"" rebuild/include); names=$( (echo "$names"; for x in $r; do basename $x; done) | sort -u ); done
grep -rlE "#include \"[^\"]*($(echo $names | tr ' ' '|'))\"" rebuild/src/compiled rebuild/tests | grep -oE '_[0-9a-f]{8}(_test)?\.cpp' | cut -c2-9 | sort -u > $R/rows
python3 $LT/lane_merge/equiv_check.py rebuild/include $R/n/include $R/EQ.tsv $R/rows; cut -f1,2,3,4 $R/EQ.tsv
