# imp.sh KIT CB4DIR : copy a draft of CB4 (lanes/CB4/in/CB4DIR, read only) to r/KIT/cb4 and set up e/, inc/, in.txt, new_names.tsv, HAND0.tsv, extra/KIT; prints what differs from HEAD
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; W=$S/wt_cb2_g; K=$1; R=$L/r/$K; I=$S/lanes/CB4/in/$2; X=$L/extra/$K
[ -d $R/e ] && [ -z "$ADD" ] && { echo "exists $R"; exit 1; }
mkdir -p $R/e $R/inc/engine $R/tests $X; cp -r $I $R/cb4_$2; cp $I/src/*.cpp $R/e/; for h in $(cd $I/hdr 2>/dev/null && find . -name '*.h' | sed 's/^..//'); do case $h in */*) mkdir -p $R/inc/$(dirname $h); cp $I/hdr/$h $R/inc/$h;; *) cp $I/hdr/$h $R/inc/engine/$h;; esac; done
[ -d $I/tests ] && find $I/tests -name '*.cpp' -exec cp {} $R/tests/ \;
touch $R/new_names.tsv $R/HAND0.tsv; for f in names.txt; do [ -f $I/$f ] && while IFS= read -r l; do [ -n "$l" ] && python3 $L/tools/addnames.py $K "$l"; done < $I/$f; done | cut -c1-230
ls $R/e/*.cpp | sed 's#.*/##;s/.cpp//' | sort > $R/in.txt; : >> $R/more.patch; touch -d '2 days ago' $R/more.patch
for f in VT_GONE.tsv CATALOG_EDITS.tsv ORACLE_EDITS.tsv HOME_CHANGE.tsv; do [ -f $I/$f ] && { [ -s $X/$f ] && tail -n +2 $I/$f >> $X/$f || cp $I/$f $X/$f; }; done
echo "rows $(wc -l < $R/in.txt) headers $(find $R/inc -name '*.h' | wc -l) tests $(ls $R/tests | wc -l) other: $(ls $I | tr '\n' ' ')"
for h in $(cd $R/inc; find . -name '*.h' | sed 's/^..//'); do git -C $W cat-file -e HEAD:rebuild/include/$h 2>/dev/null || { echo "new $h"; continue; }; n=$(git -C $W show HEAD:rebuild/include/$h | diff - $R/inc/$h | grep -v "STATIC_ASSERT" | grep -c '^<'); [ $n -gt 0 ] && echo "LOOK $h lines of HEAD gone $n"; done
