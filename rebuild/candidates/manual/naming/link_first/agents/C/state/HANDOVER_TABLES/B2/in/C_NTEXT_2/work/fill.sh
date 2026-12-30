# fill.sh: in/C_NTEXT_2 from lt
S=SCRATCH; L=$S/lanes/CD2; (source $L/ht.sh; cd $L/nt2; python3 fill.py) 2>&1 | cut -c1-330; I=$L/in/C_NTEXT_2
rmdir $I/hdr 2>/dev/null || true   # the kit changes no header
[ -s $I/CATALOG_EDITS.tsv ] || printf 'address\tfield\told\tnew\n' > $I/CATALOG_EDITS.tsv; printf 'address\tfrom\tto\trule\n' > $I/HOME_CHANGE.tsv
cp $L/nt2/expected.tsv $I/EXPECTED_ADD.tsv 2>/dev/null || true   # nt2/expect.py
cat $L/nt2/HOME_CHANGE.add >> $I/HOME_CHANGE.tsv
cp $L/nt2/RESIDUAL_ADD.txt $I/RESIDUAL_ADD.txt   # yes of 29 Dec, 17:29
