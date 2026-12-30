S=SCRATCH; cd $S/lanes/CD2/n3; bash go.sh > run1.log 2>&1; bash hobj.sh >> run1.log 2>&1; bash run7.sh $(ls tests | sed s/.cpp//) > tests.log 2>&1; echo R1DONE >> tests.log
