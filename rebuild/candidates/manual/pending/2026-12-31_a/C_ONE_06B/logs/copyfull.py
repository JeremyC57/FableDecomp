"""copyfull.py PART FULLOBJ OUT : the copies of tab/COPY_NOHOME.tsv (new objects w/PART/on/obj) against every landed object of FULLOBJ (complete set, HEAD texts). Same = bytes, relocation offsets and target names equal.
Columns: row, symbol, size, refers (own object refers to the copy), n_same, n_other, forms (size x number), same_examples, other_examples; the kit's own rows are left out of the counts and named in the last column"""
import sys,os,struct,collections
from multiprocessing import Pool
part,D,out=sys.argv[1:4]; d='w/%s/'%part
C=[l.split('\t')[:2] for l in open(d+'tab/COPY_NOHOME.tsv') if '@?A0x' not in l][1:]; P={s for _,s in C}; kit=set(open(d+'rows').read().split()); H={s[:200] for s in P}
def read(p,want):
    b=open(p,'rb').read(); so,ns=struct.unpack_from('<II',b,8); st=so+18*ns
    i=0; N={}; R={}
    while i<ns:
        o=so+18*i; n=b[o:o+8].rstrip(b'\0').decode('latin1') if b[o:o+4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',b,o+4)[0]:].split(b'\0',1)[0].decode('latin1')
        N[i]=n; s=struct.unpack_from('<h',b,o+12)[0]
        if n in want and b[o+16]==2 and s>0: R[n]=(i,s)
        i+=1+b[o+17]
    if not R: return {}
    used=set(); rel={}
    for s in range(struct.unpack_from('<H',b,2)[0]):
        h=20+40*s; rp=struct.unpack_from('<I',b,h+24)[0]; nr=struct.unpack_from('<H',b,h+32)[0]
        if b[h:h+6]==b'.debug': continue
        q=[struct.unpack_from('<IIH',b,rp+10*k) for k in range(nr)]; used|={x[1] for x in q}; rel[s+1]=tuple((x[0],N.get(x[1],'?'),x[2]) for x in q)
    o={}
    for n,(i,s) in R.items():
        h=20+40*(s-1); sz,p0=struct.unpack_from('<II',b,h+16); o[n]=(sz,b[p0:p0+sz],rel.get(s,()),i in used)
    return o
CUR=[x for x in os.environ.get('CUR','').split(':') if x]; CH=set(open(os.environ['CHG']).read().split()) if os.environ.get('CHG') else set()   # rows changed since FULLOBJ: read their object of today's head (CUR folders), or leave them out when the cache shows that they do not define a copy
def go(f):
    try:
        if f[:8] in CH:
            for c in CUR:
                if os.path.exists(c+'/'+f): return f[:8],read(c+'/'+f,P)
            return f[:8],{}
        return f[:8],read(D+'/'+f,P)
    except Exception as e: return f[:8],{'ERR':str(e)}
if __name__=='__main__':
    F=collections.defaultdict(lambda:collections.defaultdict(list)); err=0; fs=sorted(os.listdir(D))
    with Pool(3) as p:
        for a,r in p.imap_unordered(go,fs,chunksize=300):
            if 'ERR' in r: err+=1; continue
            for n,v in r.items(): F[n][v[:3]].append(a)
    L=['row\tsymbol\tsize\trefers\tn_same\tn_other\tforms\tsame_examples\tother_examples\tkit_rows_at_HEAD\n']; k=collections.Counter(); new=[]
    for a,s in C:
        v=read(d+'on/obj/%s.obj'%a,{s}).get(s)
        if not v: k['function of the row itself (static)']+=1; continue
        X=F[s]; out_=lambda q:sorted(x for x in q if x not in kit)
        same=out_(X.get(v[:3],[])); oth=sorted((x,f[0]) for f,q in X.items() if f!=v[:3] for x in out_(q)); fm=collections.Counter(f[0] for f,q in X.items() for x in out_(q)); kr=sorted('%s:%d'%(x,f[0]) for f,q in X.items() for x in q if x in kit)
        c='no other landed object has it' if not same and not oth else 'all others equal' if not oth else 'form landed, others differ' if same else 'NEW FORM'; k[c]+=1
        if c=='NEW FORM': new.append((a,s[:90],v[0],dict(fm),oth[:3],v[3]))
        L.append('\t'.join((a,s,str(v[0]),'yes' if v[3] else 'no',str(len(same)),str(len(oth)),' '.join('%dx%d'%q for q in sorted(fm.items())),' '.join(same[:4]),' '.join('%s:%d'%q for q in oth[:4]),' '.join(kr[:4])))+'\n')
    open(out,'w').writelines(L); print(len(fs),'objects, unreadable',err,'|',len(C),'copies',dict(k)); [print(*x) for x in new]
