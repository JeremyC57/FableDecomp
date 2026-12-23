"""copies.py: every copy of a landed row's function in another object against the row's own code: equal bytes outside the address fields, and the same names behind them"""
import os,struct,collections as C,hashlib,sys
from multiprocessing import Pool
S=os.environ['S'];D=S+'/lanes/LK2/lp4/obj/'
need=C.defaultdict(set); home={}
for i,l in enumerate(open(S+'/lanes/LK2/out4/cut/cut.tsv',errors='replace')):
    w=l.rstrip('\n').split('\t')
    if i and w[2]=='function' and len(w[3].split())==1: need[w[0]].add(w[1]); home[w[1]]=w[3]; need[w[3]].add(w[1])
def one(ob):
    p=D+ob+'.obj'
    if not os.path.exists(p): return []
    b=open(p,'rb').read(); ns,_,ps,n=struct.unpack_from('<HIII',b,2); st=ps+18*n
    nm=lambda x: b[st+struct.unpack('<I',x[4:])[0]:].split(b'\0',1)[0] if x[:4]==b'\0\0\0\0' else x.rstrip(b'\0')
    N={};syms=[];i=0
    while i<n:
        o=ps+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8); m=nm(b[o:o+8]); N[i]=(m,s,v,c)
        if s>0 and c==2: syms.append((s,v,m.decode('latin1')))
        i+=1+a
    R=[]; per=C.defaultdict(list)
    for s,v,m in syms: per[s].append(v)
    for s,v,m in syms:
        if m not in need[ob]: continue
        h=20+40*(s-1); sz,po,rl,_,nr=struct.unpack_from('<IIIIH',b,h+16); fl=struct.unpack_from('<I',b,h+36)[0]
        end=min([x for x in per[s] if x>v] or [sz]); d=bytearray(b[po+v:po+end]); T=[]
        for k in range(nr):
            a,si,ty=struct.unpack_from('<IIH',b,rl+10*k)
            if v<=a<end:
                q=N[si]; ad=struct.unpack_from('<I',b,po+a)[0] if a+4<=sz else 0; d[a-v:a-v+4]=b'\0\0\0\0'
                T.append((a-v,ty,q[0] if q[3]==2 else b'<%d'%(q[3]),0 if q[3]==3 else ad))
        while d and d[-1] in(0x90,0xcc): d.pop()
        R.append((m,ob,hashlib.md5(d).hexdigest()[:12],hashlib.md5(repr(T).encode()).hexdigest()[:12],len(d),bool(fl&0x1000)))
    return R
if __name__=='__main__':
    A=C.defaultdict(dict)
    with Pool(3) as P:
        for R in P.imap_unordered(one,list(need),chunksize=200):
            for m,ob,h,t,l,c in R: A[m][ob]=(h,t,l,c)
    k=C.Counter(); names=C.defaultdict(set); g=open(S+'/names/copies.tsv','w'); g.write('name\thome\tobject\tverdict\tsize_home\tsize_copy\n')
    for m,o in A.items():
        H=o.get(home[m])
        for ob,x in o.items():
            if ob==home[m]: continue
            v='no home' if not H else 'equal' if x[:2]==H[:2] else 'same bytes, other names' if x[0]==H[0] else 'other bytes'
            k[v]+=1; names[v].add(m); g.write('%s\t%s\t%s\t%s\t%s\t%s\n'%(m,home[m],ob,v,H[2] if H else '',x[2]))
    for v in k: print(k[v],'copies',len(names[v]),'functions',v)
