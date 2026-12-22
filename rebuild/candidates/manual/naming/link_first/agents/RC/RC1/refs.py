"""every rel32 operand (call, jmp, jcc) at any byte offset and every absolute dword that names a target"""
import numpy as np, collections, pickle, sys
from lib1 import *
def refs(T):
    T=np.array(sorted(T),dtype=np.uint32); R=collections.defaultdict(list)
    for b,d,_ in secs:
        a=np.frombuffer(d,dtype=np.uint8); n=len(a)-4
        if n<=0: continue
        v=a[:n].astype(np.uint32)|a[1:n+1].astype(np.uint32)<<8|a[2:n+2].astype(np.uint32)<<16|a[3:n+3].astype(np.uint32)<<24
        pos=np.arange(n,dtype=np.uint32)+np.uint32(b)
        for i in np.nonzero(np.isin(v,T))[0]: R[int(v[i])].append(('abs',b+int(i)))
        w=v+pos+np.uint32(4)
        for i in np.nonzero(np.isin(w,T))[0]:
            o=a[i-1] if i else 0; o2=a[i-2] if i>1 else 0
            k='call' if o==0xe8 else 'jmp' if o==0xe9 else 'jcc' if o2==0x0f and 0x80<=o<0x90 else 'rel?'
            if k!='rel?': R[int(w[i])].append((k,b+int(i)-1))
    return R
if __name__=='__main__':
    print([(hex(b),hex(len(d)),x) for b,d,x in secs])
    import csv
    P=[r for r in csv.DictReader(open('PROPOSALS.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['proposed'].startswith('??1') or 'Destroy' in r['proposed']]
    L=[0x4b8940,0x4b96f0,0x7193a0,0x7196b0,0x75f6c0,0x75f7a0]
    # controls: pairs whose callers are known
    C=[0x6c2d20,0x6c2ce0]
    T=[int(r['address'],16) for r in P]+L+C
    R=refs(T); print(len(T),'targets, referenced',len(R))
    for t in T:
        for k,a in R.get(t,()): print('%08x'%t,k,'%08x'%a,nm(own(a),90))
