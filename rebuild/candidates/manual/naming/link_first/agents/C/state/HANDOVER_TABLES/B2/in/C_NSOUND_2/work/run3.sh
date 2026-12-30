S=SCRATCH;L=$S/lanes/CD2; source $L/ht.sh >/dev/null; S=SCRATCH;L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n2; : > k1.log
split -l 14 rows.txt rk_; for f in rk_*; do NPL=6 flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 python3 objmut.py $(cat $f) >> k1.log 2>&1; rm $f; done; echo RUN3DONE >> k1.log
