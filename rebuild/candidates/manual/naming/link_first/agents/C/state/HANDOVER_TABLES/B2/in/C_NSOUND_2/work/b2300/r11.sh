# r11.sh: the last text of the test of 00c11d00: test, controls; tables again. End word R11DONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; D="source $L/ht.sh >/dev/null 2>&1; S=$S; L=$L; export S L FABLE_EXE; cd $L/n2"
until grep -q R10DONE r10.log; do sleep 5; done; python3 gent.py > gent.log 2>&1
$H $K bash -c "$D; bash run7.sh 00c11d00; NPL=60 python3 objmut.py 00c11d00; echo ==K1; NPL=6 python3 objmut.py 00c11d00" > r11.log 2>&1 </dev/null
bash fill.sh > fill.log 2>&1; bash $L/tools/unwpar.sh C_NSOUND_2 >> fill.log 2>&1; echo R11DONE >> r11.log
