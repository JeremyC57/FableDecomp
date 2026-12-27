"""hfill.py KIT : fills the old name of r/KIT/HAND0.tsv from HEAD's self_symbols.tsv (wt_cb2_g); prints rows that change and rows with no line"""
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; p=S+'lanes/CB2/r/%s/HAND0.tsv'%K
D={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv') if '\t' in l}
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
A={l.split('\t')[0] for l in open(p)}; CPR,mm=CP.pairs('.',os.environ['CENSUS_CACHE'],addrs=A,ent=CP.catalog('.'))
o=[];c=w=n=0
for l in open(p):
    q=l.rstrip('\n').split('\t')
    if len(q)<3: continue
    h=D.get(q[0]) or CPR.get(q[0]+'#self')
    if h is None: n+=1; q[1]=q[2]; print('NOLINE',q[0],q[1][:80],'->',q[2][:80])
    elif q[1]!=h:
        if q[1]: w+=1; print('OLD WAS',q[0],q[1][:90],'HEAD',h[:90])
        q[1]=h
    c+=q[1]!=q[2]; o.append('\t'.join(q))
open(p,'w').write('\n'.join(o)+'\n'); print(K,'rows',len(o),'change',c,'corrected',w,'no line',n)
