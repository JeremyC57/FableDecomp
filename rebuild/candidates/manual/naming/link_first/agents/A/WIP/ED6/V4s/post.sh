cd $N; K=$S/codex_review/kits/C_VORBIS_2; O=$K/_work/obj; W=$W bash $S/keep/ED2/restore.sh | tail -1; git -C $W status --short | head -2
cat w/V4/thinold >> w/C_VORBIS_2/rows; sort -u w/C_VORBIS_2/rows -o w/C_VORBIS_2/rows; diff w/C_VORBIS_2/rows <(sort $K/rows.txt) && echo same rows
KIT=C_VORBIS_2 $PY -B $S/keep/ED6/F7/cmpobj.py > w/V4/copies.txt; echo "rows not equal: $(grep "^==" w/V4/copies.txt | grep -vc "equal -> equal")"; grep -v "^==" w/V4/copies.txt | awk -F'|' '{print $2"|"$3}' | sort | uniq -c
{ echo "strong functions that stand in more than one unit, library rows 0x00C89B00 to 0x00CA4FFF; objects: kit rows from the builder (head and new), the other units compiled at the head"; $PY -B w/V4/dbl4.py; } > w/V4/doubles.txt; grep "^before\|^after" w/V4/doubles.txt
$PY -B w/V4/need4.py | grep -v "no object" | sed 's/^head$/== at the head: names that a library row (0x00C89B00 to 0x00CA4FFF; the object of its unit) needs and no object of these rows offers/; s/^new$/== with the kit/' > w/V4/need.txt
cp -r w/C_VORBIS_2/rebuild/tests w/V4/ts4/rebuild/; cp -r w/C_VORBIS_2/rebuild/tests w/V4/th2/rebuild/; for a in $(cat w/C_VORBIS_2/rows); do cp $O/$a.new.obj w/V4/ts4/on/$a.obj; done; R=$(ls w/C_VORBIS_2/rebuild/tests/00/*/ | grep -o "00c[0-9a-f]*_test" | cut -c1-8 | sort); for a in $R; do cp $O/$a.head.obj w/V4/th2/on/$a.obj; done
cp w/C_VORBIS_2/rebuild/include/libpk/PKCBufferedReader.h $W/rebuild/include/libpk/
bash w/T14/t.sh w/V4/ts4 $(cat w/C_VORBIS_2/rows) 2>&1 | grep -v "^   Z:" > w/V4/tests_run.txt; tail -1 w/V4/tests_run.txt
bash w/T14/t.sh w/V4/th2 $R > w/V4/th2.raw 2>&1; grep -B1 "^   [A-Z_]*FAIL" w/V4/th2.raw | grep "^00\|FAIL" | tr '\n' ' '; tail -1 w/V4/th2.raw
W=$W bash $S/keep/ED2/restore.sh | tail -1; git -C $W status --short | head -2
{ printf 'row\tfunction\toffset\tinstruction\tchange\tresult\n'; cat w/V4/ts3/var_*.tsv; } > w/V4/changes.tsv
