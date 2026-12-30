# last.sh: everything once more on the final texts
S=SCRATCH; L=$S/lanes/CD2; cd $L/n3; Q="flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19"; rm -f last.log
flock $S/lanes/hdrcmp.lock flock -s $S/lanes/head4.lock nice -n 19 bash readers.sh > readers.log 2>&1 &
bash full.sh; wait; bash fill.sh > fill.log 2>&1; bash co.sh > co.log 2>&1; bash join.sh > join.log 2>&1; bash exe286.sh > exe286.log 2>&1
flock -s $S/lanes/head4.lock nice -n 19 bash $L/tools/vt6.sh C_NSOUND_3 n3 > vt6.log 2>&1; bash chk.sh > chk6b.log 2>&1
$Q bash -c "bash hc/go.sh > hc/go.log 2>&1; cd $L/n3; (tr ' ' '\n' < out/unwkeep; cat joined.txt) > out/jt.txt; source $L/ht.sh >/dev/null; cd $S/lanes/CD2/n3; python3 unwt.py out/jt.txt > unwt.log 2>&1; bash noobj.sh > noobj.log 2>&1"
bash k1.sh 00c4b270 00c4b300 00c11330 00c1ac40 00c16c10; (source $L/ht.sh >/dev/null; export FABLE_EXE; cd $S/lanes/CD2/n3; python3 rdm.py > rdm.log 2>&1); echo LASTDONE > $S/lanes/CD2/n3/last.log
