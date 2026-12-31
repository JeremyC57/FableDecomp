"""align_leaf.py STAGE ROWSFILE : as align.py, but the own function is the symbol of the text's `// Leaf:` line, for every row; also its COMDAT selection at HEAD and now"""
import sys,os,struct,glob; d=sys.argv[1]; n=bad=0
def coff(p):
    b=open(p,'rb').read(); m,ns_,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; Y={}; SEL={}; i=0; S=[(struct.unpack_from('<I',b,20+oh+40*k+16)[0],struct.unpack_from('<I',b,20+oh+40*k+36)[0]) for k in range(ns_)]
    while i<ns:
        o=ps+18*i; q=b[o:o+8]; nm=(q.rstrip(b'\0') if q[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',q,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if c==3 and a and s>0 and s not in SEL: SEL[s]=b[o+18+14]
        if s>0 and c==2: Y[nm]=s
        i+=1+a
    return {k:(S[s-1][0],hex((S[s-1][1]>>20)&15),SEL.get(s)) for k,s in Y.items()}
import re
z=lambda s:re.sub('A0x[0-9a-f]{8}','A0x0',s)
def pick(F,l):
    l=[x for k,x in F.items() if l and z(k)==z(l[0])]; s=[x for x in F.values() if x[2]==1]
    return l[0] if l else s[0] if len(s)==1 else None      # else the one strong function of the object
for a in open(sys.argv[2]).read().split():
    g='rebuild/src/compiled/%s/%s/*%s.cpp'%(a[:2],a[2:4],a); lf=lambda r:[l.split()[2] for l in open(glob.glob(r+'/'+g)[0],encoding='latin1') if l.startswith('// Leaf: ')]
    H,N=coff('%s/oh/obj/%s.obj'%(d,a)),coff('%s/on/obj/%s.obj'%(d,a)); h,w=pick(H,lf(d+'/head')),pick(N,lf(d)); n+=h is not None and w is not None
    if h is None or w is None: print(a,'not found',h,w,lf(d+'/head'),lf(d))
    elif h!=w: print(a,'size, alignment, selection',h,'->',w); bad+=h[:2]!=w[:2]
print(n,'compared;',bad,'with another size or alignment')
