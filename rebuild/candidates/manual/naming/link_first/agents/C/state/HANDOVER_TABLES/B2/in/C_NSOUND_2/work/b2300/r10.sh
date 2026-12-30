# r10.sh: all checks of C_NSOUND_2 on the final texts (r9.sh), then the error controls (k1.log all rows, k7.log more places for the rows changed after 12:40). End word R10DONE in r10.log
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; D="source $L/ht.sh >/dev/null 2>&1; S=$S; L=$L; export S L FABLE_EXE; cd $L/n2"; : > r10.log
bash r9.sh > r9.out 2>&1
$H $K bash -c "$D; NPL=60 python3 objmut.py 00c355e0 00c35510 00c25b10 00c11d00 00c48640 00c354a0 00c48290 00c25c20 00c47f10 00c38a40 00c38ac0" > k7.log 2>&1 </dev/null; echo K7DONE >> k7.log
$H $K bash -c "$D; NPL=6 python3 objmut.py" > k1.log 2>&1 </dev/null; echo K1DONE >> k1.log; tail -2 k7.log k1.log >> r10.log 2>&1; echo R10DONE >> r10.log
