import gzip,re,os
D='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/name_risk/research/RS4/'
L=[l.split('\t') for l in gzip.open(D+'COPIES_CAUSES.tsv.gz','rt').read().splitlines()]
BEH={(q[0],q[3]):q for q in L[1:]}
CAND={}
for l in open(D+'lists/C_00980000_00bfffff.tsv').read().splitlines():
    q=l.split('\t'); CAND.setdefault((q[2],q[1]),[]).append(q[0])
