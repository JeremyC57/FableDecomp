import sys,struct,glob,os,difflib
def fns(p):
    d=open(p,'rb').read(); n=struct.unpack_from('<H',d,2)[0]; sp,ns=struct.unpack_from('<II',d,8); st=d[sp+18*ns:]
    secs=[struct.unpack_from('<IIIIII',d,20+40*i+16-8) for i in range(n)]; sz=[struct.unpack_from('<I',d,20+40*i+16)[0] for i in range(n)]
    out={}; i=0
    while i<ns:
        e=d[sp+18*i:sp+18*i+18]; nm=e[:8]; 
        if nm[:4]==b'\0'*4: o=struct.unpack('<I',nm[4:])[0]; nm=st[o:st.index(b'\0',o)]
        else: nm=nm.rstrip(b'\0')
        v,s,t,c,a=struct.unpack('<IhHBB',e[8:]); 
        if s>0 and t==0x20: out[nm.decode()]=sz[s-1]
        i+=1+a
    return out
W=('?InitialiseFromMeshFileData@C3DPrimitive2@@','?resize@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXIABV','?_M_fill_insert@?$vector@VC3DVector@@','?erase@?$vector@VC3DVector@@')
R=sys.argv[1]; F=[l.rstrip() for l in open(R+'/e/00a91640.cpp',encoding='latin-1')]
for o in sorted(glob.glob(R+'/v/00a91640_*.obj')):
    f=fns(o); print(os.path.basename(o)[9:-4],[next((v for k,v in f.items() if k.startswith(w)),'-') for w in W])
    if len(sys.argv)>2:
        T=[l.rstrip() for l in open(o[:-3]+'cpp',encoding='latin-1')]
        for l in difflib.unified_diff(F,T,lineterm='',n=0):
            if l[:3] not in('---','+++') and l[0] in '+-' and l[1:].strip() : print('      ',l[:170])
