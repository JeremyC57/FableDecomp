# full.sh: the whole kit on its present texts: objects, HEAD objects, tests, lists, comparison with Fable.exe, all copy checks; the word FULLDONE in run1.log at the end
S=SCRATCH;L=$S/lanes/CD2; cd $L/n3; Q="flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19"
$Q bash -c 'bash go.sh > run1.log; bash hobj.sh >> run1.log; bash run7.sh $(ls tests | sed s/.cpp//) > tests.log; bash chkall.sh > chkall.log' > full.err 2>&1
(nice -n 19 bash fill.sh; nice -n 19 bash lists.sh) > lists.log 2>&1; grep -v '__ehhandler\$' $L/in/C_NSOUND_3/HAND.tsv > out/hand_noeh.tsv
nice -n 19 python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand out/hand_noeh.tsv --retail > out/retail.tsv 2>out/retail.err
nice -n 19 python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n $L/in/C_NSOUND_3/CATALOG_EDITS.tsv - --hand $L/in/C_NSOUND_3/HAND.tsv > out/copiesonly.tsv 2>out/co.err; echo FULLDONE >> run1.log
