"""orcat.py kNN : for every self line of HAND.tsv: name in auto-re-candidates.tsv, catalog Module, new self"""
import sys,re
P='LANEROOT/p9_b6/'; k=sys.argv[1]; W=P+'wt3/rebuild/'
A={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(W+'oracles/auto-re-candidates.tsv',encoding='utf-8') if '\t' in l}
C=open(W+'build_candidates.ps1',encoding='utf-8-sig').read()
for l in open(P+k+'/HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)<4 or q[0]!=q[3]: continue
    a=q[0]; m=re.search(r"Module = '([^']*)'",C[C.index("Address = '%s'"%a):]); print(a,'|',A.get(a,'-'),'|',m[1] if m else '-','|',q[2][:70])
