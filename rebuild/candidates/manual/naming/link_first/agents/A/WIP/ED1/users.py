"""users.py ADDR... | -f FILE : for each home address, every landed row whose HEAD object refers to a name that reaches it (census cache; the row's own source hash is not checked: newest file per row), with the spelling used; plus retail callers (xr) without a landed user"""
import sys,os,glob,re,collections,pickle
C=os.environ['L']+'/censusroot/census/cache'; P=os.environ['L']+'/users.pkl'
def index():
    if os.path.exists(P) and os.path.getmtime(P)>=os.path.getmtime(C): return pickle.load(open(P,'rb'))
    new={}
    for e in os.scandir(C):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in new or new[a][0]<m: new[a]=(m,e.path)
    U=collections.defaultdict(set)
    for a,(m,p) in new.items():
        for l in open(p,errors='replace'):
            q=l.rstrip('\n').split('\t')
            for x in q[1:]:
                if re.fullmatch(r'[0-9a-f]{8}',x): U[x].add((a,tuple(q)))
    pickle.dump(U,open(P,'wb')); return U
if __name__=='__main__':
    A=[l.split()[0] for l in open(sys.argv[2])] if sys.argv[1]=='-f' else sys.argv[1:]; U=index()
    for t in A:
        for a,q in sorted(U.get(t,())):
            if a!=t: print(t,a,'\t'.join(q)[:200])
