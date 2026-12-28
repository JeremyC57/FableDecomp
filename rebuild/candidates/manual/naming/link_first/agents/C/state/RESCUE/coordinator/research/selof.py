"""selof.py OBJDIR OUTFILE: for every 'USED by' line of an uc_count output, the COMDAT selection of that symbol in the row's object: NONE (no COMDAT) NODUP ANY OTHER<n>"""
import struct,sys,os
D,F=sys.argv[1:3]; N={1:'NODUP',2:'ANY'}
def sel(o):
    b=open(o,'rb').read(); _,ns,_,ps,nsy,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nsy; r={}; s={}; i=0
    nm=lambda x:x.rstrip(b'\0').decode('latin-1') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0].decode('latin-1')
    fl=[struct.unpack_from('<I',b,20+oh+40*k+36)[0] for k in range(ns)]
    while i<nsy:
        x=b[ps+18*i:ps+18*i+18]; v,sc,ty,cl,na=struct.unpack_from('<IhHBB',x,8)
        if cl==3 and na and v==0 and sc>0 and sc not in s: s[sc]=b[ps+18*(i+1)+14]
        if sc>0 and cl==2: r[nm(x[:8])]=sc
        i+=1+na
    return {n:(N.get(s.get(c,0),'OTHER%d'%s.get(c,0)) if fl[c-1]&0x1000 else 'NONE') for n,c in r.items()}
C={}
for l in open(F,errors='replace'):
    q=l.rstrip('\n').split('\t')
    if 'USED by' in l and len(q)>=6:
        if q[0] not in C: C[q[0]]=sel(D+'/%s.obj'%q[0])
        m=[v for k,v in C[q[0]].items() if k==q[-1] or k.startswith(q[-1])]
        print('SEL',q[0],q[1],m[0] if m else '?',q[-1],sep='\t')
