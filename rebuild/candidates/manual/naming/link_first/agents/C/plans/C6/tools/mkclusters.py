"""mkclusters.py -> tmp/clusters.tsv: cluster key, function, holder (flags-only and equal copies left out)"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import cause,re,collections
ME=cause.pp.D
FT={(x[0],x[2]):x[3] for x in (l.rstrip('\n').split('\t') for l in open(ME+'/tmp/flagtest.tsv'))}
g=open(ME+'/tmp/clusters.tsv','w');K=collections.Counter()
for l in open(ME+'/tmp/cause.tsv').read().splitlines()[1:]:
    k,n,h,a,v,nh,nc,ho,co,hl,cl,hf,cf=l.split('\t')
    if FT.get((n,a),'').startswith('FLAGS'): continue
    c,m,_=cause.T[n]; f=lambda x:re.sub(r':\d+$','',x)
    key='|'.join([(c[-1] if c else '')+'::'+m,'copy='+('row' if f(cl)=='ROW' or f(cl).startswith('row:') else f(cl)),'home='+('row' if f(hl)=='ROW' or f(hl).startswith('row:') else f(hl)),v,ho+'>'+co])
    K[key]+=1; g.write('\t'.join([key,n,a,h])+'\n')
print(sum(K.values()),len(K),[sum(1 for v in K.values() if v>=x) for x in(2,3,5,10)],[sum(v for v in K.values() if v>=x) for x in(2,3,5,10)])
