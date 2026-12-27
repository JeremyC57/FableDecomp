"""selchg.py CAND OBJDIR : COMDAT selection of each row's function in the HEAD object (by its bytes: the self name) and the new object: rows that change"""
import os,struct,sys
sys.path.insert(0,os.environ['L']+'/tools')
N={1:'NODUPLICATES',2:'ANY',None:'none'}
def syms(p):
    D=open(p,'rb').read(); so,n=struct.unpack_from('<II',D,8); st=so+18*n; i=0; S={}; y={}
    while i<n:
        nm=D[so+18*i:so+18*i+8]; v,s,t,c,a=struct.unpack_from('<IhHBB',D,so+18*i+8)
        if nm[:4]==b'\0'*4: o=struct.unpack_from('<I',nm,4)[0]; nm=D[st+o:D.index(b'\0',st+o)]
        else: nm=nm.rstrip(b'\0')
        if c==3 and a and v==0: S[s]=D[so+18*(i+1)+14]
        if c==2 and s>0: y[nm.decode('latin1')]=s
        i+=1+a
    return {k:S.get(s) for k,s in y.items()}
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
for l in open(sys.argv[1]):
    a,s=l.split()[:2]; h=syms('%s/%s.head.obj'%(sys.argv[2],a)); n=syms('%s/%s.new.obj'%(sys.argv[2],a)); f=N.get(h.get(SS.get(a)),'?') if SS.get(a) in h else '? '+str([(k[:40],v) for k,v in h.items() if v==1][:2])
    if f!=N.get(n.get(s)): print(a,s[:90],f,'->',N.get(n.get(s)))
