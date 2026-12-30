# runall.sh: objects and tests of all rows, HEAD objects, error controls in parts (lock given back between them), all copy checks; ends with ALLDONE
S=SCRATCH;L=$S/lanes/CD2; source $L/ht.sh >/dev/null; S=SCRATCH;L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n2; Q="flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19"
$Q bash run1.sh > run1.log 2>&1; : > k1.log
split -l 14 rows.txt rk_; for f in rk_*; do NPL=6 $Q python3 objmut.py $(cat $f) >> k1.log 2>&1; rm $f; done; echo K1DONE >> k1.log
$Q bash noobj.sh > noobj.log 2>&1; flock -s $S/lanes/head4.lock nice -n 19 bash vt6b.sh > vt6.log 2>&1; $Q bash chkall.sh > chkall.log 2>&1; flock -s $S/lanes/head4.lock nice -n 19 bash lists.sh > lists.log 2>&1; echo ALLDONE
