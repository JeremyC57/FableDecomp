"""twin.py KITDIR: for every new own name (ren.txt) and new callee name (pairs.tsv): other addresses that carry it at HEAD (self_symbols, reloc_bindings, census self)"""
import sys,os,pickle,glob
KD=sys.argv[1]; T=os.environ['HT']; A={}
for f,i,j in (('self_symbols.tsv',1,0),('reloc_bindings.tsv',0,1)):
    for l in open(T+'/rebuild/oracles/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: A.setdefault(q[i],{}).setdefault(q[j].lower(),set()).add(f[:4])
P=pickle.load(open(sorted(glob.glob(os.environ['L']+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
for k,v in P.items():
    if k.endswith('#self') and v: A.setdefault(v,{}).setdefault(k[:8],set()).add('cens')
W=[(l.split('=',1)[0],l.rstrip('\n').split('=',1)[1],'SELF') for l in open(KD+'/ren.txt')]+[(q[3],q[2],'CALL '+q[0]) for q in (l.rstrip('\n').split('\t') for l in open(KD+'/pairs.tsv'))]
for a,n,w in W:
    o={k:v for k,v in A.get(n,{}).items() if k!=a}
    if o: print('TWIN',w,a,n[:200],{k:sorted(v) for k,v in o.items()})
print('names',len(W))
