cd /opt/fable_lane/p9_b4; exec 8>w2.lock; flock 8; source ../p9_b4.env; export S W FABLE_ROOT=$PWD/w2 FABLE_HDR_OVERLAY=$PWD/hov; bash tools/throw.sh | tail -1
python3 x/hg.py 00c6ad70 00c6ad90 00c6abf0 00c6ac00 00c540f0 00c54090
( cd w2; python3 ../tools/apply.py ../k10/rows_sa.txt; python3 ../k_sa/edit.py ); python3 k10/fin1.py $(cat k10/rows_sa.txt); git -C w2 checkout -q -- rebuild
python3 tools/mkkit.py k_sa k10/rows_sa.txt k_sa/homes.txt B4SA; python3 k_sa/funclets.py; python3 k_sa/mk.py
python3 - <<'P'
p='/opt/fable_lane/p9_b4/k_sa/DESCRIPTIVE.tsv'; L=open(p).read().split('\n'); own={l.split('\t')[0]:l.split('\t')[1] for l in open('/opt/fable_lane/p9_b4/k_sa/own.tsv').read().splitlines()}
for i,l in enumerate(L):
    q=l.split('\t')
    if q[0]=='replace' and 'was:' not in l: q[4]+='; was:'+own[q[1]]; L[i]='\t'.join(q)
open(p,'w').write('\n'.join(L)); print(*[l[:150] for l in L],sep='\n')
P
