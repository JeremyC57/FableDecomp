S=SCRATCH; export S L=$S/lanes/CD2; cd $L/x24; source $L/ht.sh; export S=SCRATCH L=SCRATCH/lanes/CD2; export FABLE_EXE
cd $L; bash tools/ovsrc.sh $L/x24; cd x24
H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"
$H $K python3 all.py > all.log 2>&1; $H $K bash hobj.sh > hobj.log 2>&1
bash mkst.sh; bash try.sh > try2.log 2>&1
