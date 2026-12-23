"""htest.py: the emitters of the header group against the overlay: errors, tables right before / after, own code changed"""
import os,pickle,collections,sys,ct
from diag import T,tr,real,R
import virt
E=lambda n:n and n.replace('??_E','??_G')
def want(t): return [E(p or l) for a,l,p,s in tr[t]['slots']]
def judge(t,em):
    w=want(t)
    if len(em)!=len(w): return 'length %d/%d'%(len(em),len(w))
    b=[k for k in range(len(w)) if E(em[k])!=w[k] ]
    return 'right' if not b else 'slot %d: %s want %s (%d)'%(b[0],em[b[0]],w[b[0]],len(b))
if __name__=='__main__':
    ov=[R+'ov']; hs=pickle.load(open(R+'hsites.pkl','rb')); rows=sorted({o for z in hs.values() for o in z[1]}); em=collections.defaultdict(set)
    for t,x in T.items():
        for o in x['emit']: em[o].add(t)
    c=collections.Counter(); er=collections.Counter()
    for o in rows:
        e,tb,fn=ct.row(o,inc=ov,opt=['-femit-all-decls'] if False else [])
        if e: c['error']+=1; er[e[0].split(' error: ')[1][:150]+' @ '+e[0].split(' error:')[0].split('/')[-1]]+=1; continue
        if any(t not in tb for t in em[o]):
            e2,tb2,_=ct.row(o,inc=ov,opt=['-femit-all-decls']); tb={**tb2,**tb}
        for t in em[o]:
            j=judge(t,tb[t]) if t in tb else 'not emitted'
            c[j.split(' ')[0]]+=1
            if j!='right' and len(sys.argv)>1: print(o,t,j[:260])
    print(len(rows),c); [print(v,k) for k,v in er.most_common(40)]
