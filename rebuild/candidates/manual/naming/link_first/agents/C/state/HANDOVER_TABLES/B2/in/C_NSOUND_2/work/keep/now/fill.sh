# fill.sh: in/C_NSOUND_2 from lt
S=SCRATCH; L=$S/lanes/CD2; (source $L/ht.sh; cd $L/n2; python3 fill.py) 2>&1 | cut -c1-330; I=$L/in/C_NSOUND_2
[ -s $I/CATALOG_EDITS.tsv ] || printf 'address\tfield\told\tnew\n' > $I/CATALOG_EDITS.tsv; printf 'address\tfrom\tto\trule\n' > $I/HOME_CHANGE.tsv
cat $L/n2/keep/HOME_CHANGE.lines >> $I/HOME_CHANGE.tsv
cp $L/n2/expected.tsv $I/EXPECTED_ADD.tsv 2>/dev/null || true   # n2/expect.py
printf '00c38a20\tPassPattern\tAddTrigger_PASS\t00c38a20_TEST PASS\n' >> $I/CATALOG_EDITS.tsv
printf '00c4b300\t??1?$PKCStaticQueue@USReadRequest@@@@QAE@XZ\t??1?$PKCStaticQueue@K@@QAE@XZ\t00c4bb00\n' >> $I/HAND.tsv   # in the unwind piece of the constructor, 0x01215DD8 (call read in Fable.exe)
[ -d $L/n2/joinobj ] && (source $L/ht.sh >/dev/null; python3 SCRATCH/lanes/CD2/n2/unwhand.py) && cat SCRATCH/lanes/CD2/n2/hand_join.tsv >> $I/HAND.tsv   # the rows that join unedited: names in them, targets read in Fable.exe
cp $L/n2/tests_only/0*.cpp $I/tests/   # rows whose source stays and whose landed test (C_NHEAD_3) uses names that this kit takes away
python3 - <<'P'   # after the measurement ahead (lanes/ahead, 29 December): `-` as the target of the compiler's handler names; five descriptive lines (wording accepted 17:29); measured moves
S='SCRATCH/lanes/'; I=S+'CD2/in/C_NSOUND_2/'; L=open(I+'HAND.tsv').read().splitlines(); n=0
for i,l in enumerate(L):
    q=l.split('\t')
    if len(q)==4 and q[1].startswith('__ehhandler$') and q[3]!='-': q[3]='-'; L[i]='\t'.join(q); n+=1
open(I+'HAND.tsv','w').write('\n'.join(L)+'\n'); D=open(I+'DESCRIPTIVE.tsv').read().splitlines(); have={l.split('\t')[1] for l in D}; A=('00c167b0','00c16970','00c2d520','00c48db0','00c48f80')
add=[l for l in open(S+'CD2/n2/keep/desc5.tsv').read().splitlines() if l.split('\t')[1] in A and l.split('\t')[1] not in have]; open(I+'DESCRIPTIVE.tsv','w').write('\n'.join([D[0]]+sorted(D[1:]+add,key=lambda l:l.split('\t')[1]))+'\n'); print('handler lines',n,'descriptive lines added',len(add))
P
