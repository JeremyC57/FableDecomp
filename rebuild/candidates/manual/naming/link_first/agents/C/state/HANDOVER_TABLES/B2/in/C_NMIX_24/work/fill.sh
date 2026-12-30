# fill.sh: in/C_NMIX_24 from lt
S=SCRATCH; L=$S/lanes/CD2; (source $L/ht.sh; cd $L/x24; python3 fill.py) 2>&1 | cut -c1-330; I=$L/in/C_NMIX_24
rmdir $I/hdr 2>/dev/null || true   # the kit changes no header
[ -s $I/CATALOG_EDITS.tsv ] || printf 'address\tfield\told\tnew\n' > $I/CATALOG_EDITS.tsv; printf 'address\tfrom\tto\trule\n' > $I/HOME_CHANGE.tsv; cat $L/x24/HOME_CHANGE.add >> $I/HOME_CHANGE.tsv
cp $L/x24/expected.tsv $I/EXPECTED_ADD.tsv 2>/dev/null || true   # x24/expect.py
python3 - <<'P'   # flags of the order's list and the module lines of fill.py in one table
L='SCRATCH/lanes/CD2/'; I=L+'in/C_NMIX_24/CATALOG_EDITS.tsv'; a=open(I).read().split('\n'); b=open(L+'x24/st.orig/CATALOG_EDITS.tsv').read().split('\n')[1:]
open(I,'w').write('\n'.join([a[0]]+sorted(x for x in a[1:]+b if x))+'\n')
P
