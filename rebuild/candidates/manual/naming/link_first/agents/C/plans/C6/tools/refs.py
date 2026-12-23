"""refs.py: who uses each copy inside the holder's object: 'own' (the row's function), 'strong' other strong function, 'copy' another pick-any function, 'table' class table / data, 'none'. -> tmp/refs.tsv"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from rig import *
from names import SELF
import collections
def allrefs(p):
    b=open(p,'rb').read(); ns,_,ps,n=struct.unpack_from('<HIII',b,2);st=ps+18*n
    nm=lambda x:b[st+struct.unpack('<I',x[4:])[0]:].split(b'\0',1)[0] if x[:4]==b'\0\0\0\0' else x.rstrip(b'\0')
    N={};i=0;own={}
    while i<n:
        o=ps+18*i;v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8);m=nm(b[o:o+8]).decode('latin1');N[i]=m
        if s>0 and c==2: own.setdefault(s,[]).append((v,m))
        i+=1+a
    R=collections.defaultdict(set)
    for s in range(1,ns+1):
        h=20+40*(s-1);rl,_,nr=struct.unpack_from('<IIH',b,h+24);sn=b[h:h+8].rstrip(b'\0').decode();fl=struct.unpack_from('<I',b,h+36)[0]
        if sn.startswith('.debug'): continue
        for k in range(nr):
            a,si,ty=struct.unpack_from('<IIH',b,rl+10*k)
            w=[m for v,m in sorted(own.get(s,[])) if v<=a]
            R[N[si]].add((w[-1] if w else sn, 'code' if fl&0x20 else 'data'))
    return R
def ownname(a,F):
    s=SELF.get(a,'')
    if s in F: return s
    m=re.search(r'^//\s*Leaf:\s*(\S+)',source(a),re.M)
    return m[1] if m and m[1] in F else None
if __name__=='__main__':
    g=open(ME+'/tmp/refs.tsv','w');K=collections.Counter();by=collections.defaultdict(list)
    for l in open(ME+'/tmp/copies.tsv').read().splitlines()[1:]:
        q=l.split('\t')
        if q[3]!='EQ': by[q[2]].append(q)
    for a,Q in by.items():
        F=funcs(opath(a));R=allrefs(opath(a));o=ownname(a,F)
        for q in Q:
            r=(R.get(q[0],set())|(R.get('??_E'+q[0][4:],set()) if q[0].startswith('??_G') else set()))-{(q[0],'code')}; k=set()
            for m,t in r:
                k.add('own' if m==o else 'table' if t=='data' else 'strong' if m in F and F[m].sel in('strong',1) else 'copy')
            k=' '.join(sorted(k)) or 'none'; K[q[3],k]+=1
            g.write('\t'.join([q[0],q[1],a,q[3],k,' '.join(sorted(m for m,t in r))[:300]])+'\n')
    for k,v in K.most_common(): print(v,k)
