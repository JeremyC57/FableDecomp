# r15.sh: the test of 00c47f10 with the unknown type 9 (as read by the coordinator) and with 6: every planted error with both texts. End word R15DONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; K="flock $S/lanes/trial4.lock nice -n 19"; D="source $L/ht.sh >/dev/null 2>&1; S=$S; L=$L; export S L FABLE_EXE; cd $L/n2"; : > type6.log
for v in 9 6; do mkdir -p ta$v; if [ $v = 9 ]; then cp tests_only/00c47f10.landed ta9/00c47f10.cpp; else cp tri/00c47f10.cpp ta6/; fi
 for m in "NPL=999 python3 objmut.py" "STACK=1 NPL=999 python3 objmut.py" "STORES=1 NPL=999 python3 objmut2.py"; do echo "== type $v: $m"; $K bash -c "$D; TD=$L/n2/ta$v $m 00c47f10" 2>&1 </dev/null; done >> type6.log; done
echo R15DONE >> type6.log
