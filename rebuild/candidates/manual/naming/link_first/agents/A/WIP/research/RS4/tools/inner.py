"""inner.py: what the copy calls that the landed row expands, and the other way round: work/inner.tsv (group key, direction, copies, functions, objects)"""
import pickle,collections as C,re,os
H=os.environ['S']+'/research/RS4/'
D,home,_,_=pickle.load(open(H+'work/all.pkl','rb')); L=pickle.load(open(H+'work/cause.pkl','rb'))
def calls(x): return C.Counter(re.sub(r'\+[0-9a-f]+$','',t[2]) for t in x[1] if t[1]==0x14 and t[2][:1]!='<')
def refs(x): return {re.sub(r'\+[0-9a-f]+$','',t[2]) for t in x[1] if t[2][:1]!='<'}
def diff(n,ob):
    a,b=D[n][home[n]],D[n][ob]; ra,rb=refs(a),refs(b)
    return tuple(sorted(k for k in calls(a) if k not in rb)),tuple(sorted(k for k in calls(b) if k not in ra))
if __name__=='__main__':
    G=C.defaultdict(list)
    for d in L:
        x,y=diff(d['n'],d['ob']); d['home_calls'],d['copy_calls']=x,y
        if x or y: G[(x,y)].append(d)
    pickle.dump(L,open(H+'work/cause2.pkl','wb'))
    print('copies whose calls differ',sum(map(len,G.values())),'of',len(L),'in',len(G),'patterns')
    with open(H+'work/inner.tsv','w') as f:
        for k,v in sorted(G.items(),key=lambda t:-len(t[1])): f.write('%d\trow calls: %s\tcopy calls: %s\t%s\t%s\t%s\n'%(len(v),' '.join(k[0]),' '.join(k[1]),dict(C.Counter(d['n'] for d in v).most_common(3)),dict(C.Counter(d['cs'] for d in v)),dict(C.Counter(d['em'] for d in v))))
