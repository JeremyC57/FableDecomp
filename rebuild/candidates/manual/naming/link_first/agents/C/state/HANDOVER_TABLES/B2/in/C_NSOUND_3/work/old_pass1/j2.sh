# j2.sh: tests of the rows (their programs stay in rt/ for mut2.py); tests of the joined rows and of the three rows that keep their landed test; every test without the object of its row
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh >/dev/null; cd $S/lanes/CD2/n3; bash run7.sh $(ls tests | sed s/.cpp//) > tests.log 2>&1; echo R1DONE >> tests.log; mkdir -p rt/p; for r in $(ls tests | sed s/.cpp//); do cp rt/$r.exe rt/p/; done; echo PDONE > rt/p/done
python3 unwt.py out/jt.txt > unwt.log 2>&1; bash noobj.sh > noobj.log 2>&1; echo J2DONE >> noobj.log
