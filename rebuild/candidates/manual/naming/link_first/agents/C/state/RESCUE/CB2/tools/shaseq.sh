# shaseq.sh KIT NROWS : the checks between "GO done" and the sha; result r/KIT/shaseq.out (ends SHASEQ_DONE)
# 2026-12-28: stagecheck.sh reads N RANDOM sources of the stage; 9999 = every one
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; N=$2; R=$L/r/$K; O=$R/shaseq.out; : > $O
mkdir -p $R/vt6; for f in $L/w_$K/$K/_work/vt/h_*.txt; do cp $f $R/vt6/head_$(basename $f | sed 's/^h_//'); done; for f in $L/w_$K/$K/_work/vt/n_*.txt; do cp $f $R/vt6/now_$(basename $f | sed 's/^n_//'); done
python3 $L/tools/newnames.py $K >> $O 2>&1   # 2026-12-27: slotself and desccheck read new_names.tsv; without it they hold a renamed home against its old name
timeout 900 bash $L/tools/${FIN:-fin.sh} $K > $R/fin.out 2>&1; tail -2 $R/fin.out >> $O
bash $L/tools/glock.sh bash $L/tools/post.sh $K > $R/post.log 2>&1
(cd $S; S=$S nice -n 8 bash $S/research/stagecheck.sh $K 9999 > $R/stagechk.out 2>&1); grep "used and different\|COPIES DIFF\|NONAME lines" $R/stagechk.out >> $O
. $L/e_g.sh; export FABLE_EXE L S; cd $S/wt_cb2_g
for t in handmiss slotself unwind selchange twoname ucline; do echo "== $t" >> $O; python3 $L/tools/$t.py $K 2>&1 | tail -7 | cut -c1-300 >> $O; done
O2=$R/o_final; rm -rf $O2; mkdir -p $O2; for f in $L/w_$K/$K/_work/obj/*.new.obj; do ln -s $f $O2/$(basename $f .new.obj).obj; done; python3 $S/research/access_def.py $S/codex_review/kits/$K/rows.txt $O2 > $R/accdef_kit.txt 2>&1; echo "ACCDEF rc $? $(head -5 $R/accdef_kit.txt | cut -c1-250)" >> $O   # main, 2026-12-27: the access letter of every name an object defines
bash $L/tools/xrcopies.sh $K 2>&1 | tail -3 | cut -c1-300 >> $O
grep -v "^NOREC" $R/post.out | cut -c1-200 >> $O
grep "^RAW\|^callkit\|^sigchk\|^MISSING\|open marks\|NOT OK" $R/fin.out | cut -c1-230 >> $O
python3 $L/tools/rowschk.py $K | cut -c1-600 >> $O   # main, 2026-12-26: rows.txt equals the claimed list
python3 $L/tools/leafkeep.py $K >> $O   # main, 2026-12-26
echo SHASEQ_DONE >> $O
