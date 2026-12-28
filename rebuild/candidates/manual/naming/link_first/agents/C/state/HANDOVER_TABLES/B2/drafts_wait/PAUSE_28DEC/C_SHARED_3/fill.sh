# fill.sh: in/C_SHARED_3 from s3
S=$S; L=$S/lanes/CD2; (source $L/ht.sh; cd $L/s3; python3 fill.py) 2>&1 | cut -c1-330; I=$L/in/C_SHARED_3
[ -s $I/CATALOG_EDITS.tsv ] || printf 'address\tfield\told\tnew\n' > $I/CATALOG_EDITS.tsv; printf 'address\tfrom\tto\trule\n' > $I/HOME_CHANGE.tsv
cp $L/s3/expected.tsv $I/EXPECTED_ADD.tsv 2>/dev/null || true   # s3/expect.py
