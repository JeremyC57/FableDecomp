# tolane.sh : in/C_ONE_14 -> r/C_ONE_14 (lay.py) and extra/C_ONE_14 (own helper). Own tests stand in t/et/ROW.cpp
S=${SCRATCH:?}; L=$S/lanes/CB2; M=$L/names14; K=C_ONE_14; I=$M/in/$K; R=$L/r/$K; X=$L/extra/$K; Y=$M/t/lay; W=$S/wt_coord
rm -rf "$S/lanes/CB2/names14/t/lay"; mkdir -p $Y/e $Y/et $Y/inc $R $X/logs $M/t/et; cp $I/src/*.cpp $Y/e/; for f in $M/t/et/*.cpp; do [ -f "$f" ] && cp $f $Y/et/; done
while IFS=$'\t' read -r b p; do q=${p#rebuild/include/}; mkdir -p $Y/inc/$(dirname $q); cp $I/hdr/$b $Y/inc/$q; done < $I/HDRPATH.tsv
ls $Y/e | cut -c1-8 | sort > $R/in.txt; cp $R/in.txt $R/all.txt; cp $L/r/C_WCURE_13/rdir $R/rdir
python3 $L/tools/lay.py $K $Y; cp $I/HAND.tsv $R/HAND0.tsv; rm -f $R/new_names.tsv; python3 $L/tools/newnames.py $K pre
for f in CATALOG_EDITS ORACLE_EDITS MANIFEST_RELABEL LABELS DESCRIPTIVE MODEL_TESTS; do cp $I/$f.tsv $X/; done; sed -i 's/\tLOOK: /\t/' $X/DESCRIPTIVE.tsv; sed -i "/^add\t008077b0\t/d" $X/DESCRIPTIVE.tsv
[ -f $M/t/HOME_CHANGE.tsv ] && cp $M/t/HOME_CHANGE.tsv $X/; [ -s $I/TABLE_ADD.tsv ] && cp $I/TABLE_ADD.tsv $X/
(cd $W; S=$S python3 $L/tools/dryin.py $K base)
for f in $M/t/et/*.cpp; do sed -i "/^$(basename $f .cpp)\t/d" $X/MODEL_TESTS.tsv; done; wc -l $X/*.tsv | head -20
