"""all.py HEADDIR NEWDIR : every function of the rows' objects, HEAD's against the new one (bytes outside relocations, names of the calls); address and verdict from own.txt of the new one"""
import os,sys,hashlib
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
ver={}
for d in A[1:3]:
    for l in open(d+'/own.txt'):
        q=l.split()
        if len(q)>5 and q[1] in('strong','copy'): ver[d,q[0],q[-1][:110]]=(q[4],'equal' if 'EQUAL targets ok' in l else 'DIFFERS')
def key(t):
    x=bytearray(t[1])
    for o,_ in t[2]: x[o:o+4]=b'\0'*4
    return bytes(x),tuple(n if n[:1]!='$' else '$' for _,n in t[2])
print('row\tchange\tsize HEAD\tsize now\thome\tat HEAD\tnow\tused now\tfunction')
for a in open(A[2]+'/rows').read().split():
    h,n=[funcs(d+'/on/obj/%s.obj'%a) for d in A[1:3]]; same=0
    for k in sorted(set(h)|set(n)):
        if k in h and k in n and key(h[k])==key(n[k]):
            same+=1; continue
        c='gone' if k not in n else 'new' if k not in h else 'changed'; v=ver.get((A[1],a,k[:110]),('-','-')); w=ver.get((A[2],a,k[:110]),('-','-'))
        print(a,c,len(h[k][1]) if k in h else '-',len(n[k][1]) if k in n else '-',w[0] if w[0]!='-' else v[0],v[1] if k in h else '-',w[1] if k in n else '-',sum(any(x==k for _,x in t[2]) for t in n.values()),k,sep='\t')
    noh=[k for k in n if (A[2],a,k[:110]) not in ver]; print('# %s: %d functions now, %d at HEAD, %d as at HEAD; %d without a known address, all of them as at HEAD: %s'%(a,len(n),len(h),same,len(noh),all(k in h and key(h[k])==key(n[k]) for k in noh)))
