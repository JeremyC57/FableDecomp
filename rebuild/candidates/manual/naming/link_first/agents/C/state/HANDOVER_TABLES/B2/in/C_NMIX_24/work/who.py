"""who.py SYMBOLPART..: objects of HEAD (homeobj) that define or call a symbol: r D/U name"""
import sys,os,struct,glob
O=sorted(glob.glob('SCRATCH/lanes/CD2/homeobj_4c8d6bf941/*.obj'))
P=[a.encode() for a in sys.argv[1:]]
for f in O:
    b=open(f,'rb').read()
    if not any(p in b for p in P): continue
    m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0; S={}
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8); S[i]=(nm,s,c); i+=1+a
    used={}
    for k in range(n):
        h=20+oh+40*k; rp,_,nr=struct.unpack_from('<IIH',b,h+24)
        for j in range(nr):
            si=struct.unpack_from('<I',b,rp+10*j+4)[0]
            if si in S and any(p in S[si][0] for p in P): used.setdefault(si,set()).add(k+1)
    sec={}
    for i,(nm,s,c) in S.items():
        if s>0 and c in(2,3) and not nm.startswith(b'.'): sec.setdefault(s,nm.decode('latin1'))
    for i,(nm,s,c) in S.items():
        if any(p in nm for p in P): print(os.path.basename(f)[:8],'DEF' if s>0 else 'EXT',nm.decode()[:120],'called from',[sec.get(k,'?')[:90] for k in used.get(i,())])
