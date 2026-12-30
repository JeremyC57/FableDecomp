import sys,os,pickle,re,collections
X=os.environ['X']+'/'; T=os.environ['T']; I=os.environ['I']+'/'; os.chdir(T); sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as C
ent=C.catalog(T); P,miss=C.pairs(T,os.environ['CENSUS'],None,ent)[:2]; B=dict(C.binders(P)); print('pairs',len(P),'miss',len(miss),miss[:8])
os.makedirs(X+'ahead/log',exist_ok=True); pickle.dump((P,miss),open(X+'ahead/P.pkl','wb')); own={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t'); own.setdefault(q[0],q[1] if len(q)>1 else '')
for a in ent:
    if not P.get(a+'#self') and own.get(a): P[a+'#self']=own[a]
pickle.dump((ent,P,miss,B),open(X+'k/pairs.pkl','wb'))
D={}
for l in open(I+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3]: D[q[0]]=dict(right=q[2],why='',conf='')
pickle.dump(D,open(X+'k/dec.pkl','wb')); open(X+'k/ADDR.tsv','w').write('address\tkind\tname\n'); print('own names that change',len(D))
