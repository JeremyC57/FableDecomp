# recount.py : definers of operator< among landed rows at HEAD (newest orphan-cache entry whose row source exists), objects compiled in hw/HEAD texts where the text differs
import os,subprocess,re,sys
S='/opt/fable_lane/'; W=os.environ['W']; name='??MCCharString@@QBE_NABV0@@Z'
newest={}
for e in os.scandir(S+'orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in newest or m>newest[a][0]: newest[a]=(m,e.path)
D=set()
for a,(m,p) in newest.items():
    for l in open(p,encoding='utf-8',errors='replace'):
        kk,_,s=l.rstrip('\n').partition('\t')
        if kk!='U' and s==name: D.add(a); break
print(len(D)); open(S+'p9_b7/kch/definers.txt','w').write('\n'.join(sorted(D))+'\n')
