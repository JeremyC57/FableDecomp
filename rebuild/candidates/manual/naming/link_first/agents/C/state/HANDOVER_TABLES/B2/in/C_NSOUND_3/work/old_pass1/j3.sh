# j3.sh: the tests changed at 10:11 and the joined rows that run the same tests
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh >/dev/null; cd $S/lanes/CD2/n3; R="00c16c10 00c17740 00c1a510 00c1ac40 00c1b470 00c20950 00c26480 00c312c0 00c35510 00c355e0 00c35770 00c4b270 00c4b300 00c885c0"
cp tests.log x15/tests1.log; bash run7.sh $R > x15/tests2.log 2>&1; echo R3DONE >> x15/tests2.log; for r in $R; do cp rt/$r.exe rt/p/; done; echo > rt/p/done3
python3 unwt.py x15/jt3.txt > x15/unwt3.log 2>&1; OBJD=$S/lanes/CD2/n3/mut/e bash run7.sh $R 2>&1 | grep '^00......' | awk '{print $2}' | sort | uniq -c > x15/noobj3.log; echo J3DONE >> x15/noobj3.log
