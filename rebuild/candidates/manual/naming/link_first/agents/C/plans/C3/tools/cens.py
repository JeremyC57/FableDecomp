import os,hashlib,json,collections
S=os.environ['S']; C=S+'/census/cache'; W=os.environ['FABLE_ROOT']
IDX=collections.defaultdict(set)
for f in os.listdir(C):
    q=f.split('.'); 
    if len(q)>=3: IDX[q[0]].add(q[1])
def pairs(a,src):
    """(self name, {symbol: target}) of the row's own function, or None when the census has not reached it"""
    if a not in IDX: return None
    h=hashlib.sha1(open(W+'/'+src,'rb').read()).hexdigest()
    if h not in IDX[a]: return None
    L=open('%s/%s.%s.tsv'%(C,a,h)).read().splitlines()
    return L[0].split('\t')[-1] if L else '',dict(l.split('\t')[:2] for l in L[1:] if l and l[0]!='#'),(L[0] if L else '')
