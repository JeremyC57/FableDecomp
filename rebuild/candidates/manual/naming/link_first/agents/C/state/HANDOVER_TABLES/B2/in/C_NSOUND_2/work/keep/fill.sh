# fill.sh: in/C_NSOUND_2 from lt
S=SCRATCH; L=$S/lanes/CD2; (source $L/ht.sh; cd $L/n2; python3 fill.py) 2>&1 | cut -c1-330; I=$L/in/C_NSOUND_2
[ -s $I/CATALOG_EDITS.tsv ] || printf 'address\tfield\told\tnew\n' > $I/CATALOG_EDITS.tsv; printf 'address\tfrom\tto\trule\n' > $I/HOME_CHANGE.tsv
cat $L/n2/keep/HOME_CHANGE.lines >> $I/HOME_CHANGE.tsv
cp $L/n2/expected.tsv $I/EXPECTED_ADD.tsv 2>/dev/null || true   # n2/expect.py
printf '00c38a20\tPassPattern\tAddTrigger_PASS\t00c38a20_TEST PASS\n' >> $I/CATALOG_EDITS.tsv
printf '00c4b300\t??1?$PKCStaticQueue@USReadRequest@@@@QAE@XZ\t??1?$PKCStaticQueue@K@@QAE@XZ\t00c4bb00\n' >> $I/HAND.tsv   # in the unwind piece of the constructor, 0x01215DD8 (call read in Fable.exe)
[ -d $L/n2/joinobj ] && (source $L/ht.sh >/dev/null; python3 SCRATCH/lanes/CD2/n2/unwhand.py) && cat SCRATCH/lanes/CD2/n2/hand_join.tsv >> $I/HAND.tsv   # the rows that join unedited: names in them, targets read in Fable.exe
