# fill.sh: in/C_NSOUND_3 from n3
S=SCRATCH; L=$S/lanes/CD2; (source $L/ht.sh; cd $L/n3; python3 fill.py) 2>&1 | cut -c1-330; I=$L/in/C_NSOUND_3
[ -s $I/CATALOG_EDITS.tsv ] || printf 'address\tfield\told\tnew\n' > $I/CATALOG_EDITS.tsv; for r in 00c0a6b0 00c1b720 00c88870; do printf '%s\tCompilerFlags\t-\t/O2 /Oy /W3 /EHsc\n' $r; done >> $I/CATALOG_EDITS.tsv
awk -F'\t' '{print $1"\tPassPattern\t"$2"\t"$3}' $L/n3/pat.tsv >> $I/CATALOG_EDITS.tsv
printf 'address\tfrom\tto\trule\n' > $I/HOME_CHANGE.tsv; [ -f $L/n3/keep/HOME_CHANGE.lines ] && cat $L/n3/keep/HOME_CHANGE.lines >> $I/HOME_CHANGE.tsv
cp $L/n3/expected.tsv $I/EXPECTED_ADD.tsv 2>/dev/null || true   # n3/expect.py
cp $L/n3/keep/SELF_ADD.tsv $I/SELF_ADD.tsv   # Unwind@ marks that HEAD has no line for (order of main 08:42)
[ -d $L/n3/joinobj ] && (source $L/ht.sh >/dev/null; python3 SCRATCH/lanes/CD2/n3/unwhand.py) && cat $S/lanes/CD2/n3/hand_join.tsv >> $S/lanes/CD2/in/C_NSOUND_3/HAND.tsv   # the rows that join unedited: names in them, targets read in Fable.exe
python3 $S/lanes/CD2/n3/joined.py > $S/lanes/CD2/n3/joined.log; cp $S/lanes/CD2/n3/jsrc/*.cpp $S/lanes/CD2/in/C_NSOUND_3/src/; cp $S/lanes/CD2/n3/jtests/*.cpp $S/lanes/CD2/in/C_NSOUND_3/tests/; tail -1 $S/lanes/CD2/n3/joined.log   # joined rows with a new comment line or test; not in rows.txt: the builder adds them, it sees the changed files
ls $S/lanes/CD2/n3/jsrc $S/lanes/CD2/n3/jtests | grep cpp | cut -c1-8 | sort -u | grep -v -x -f $S/lanes/CD2/in/C_NSOUND_3/MODEL.tsv >> $S/lanes/CD2/in/C_NSOUND_3/MODEL.tsv
