# for each row: HEAD's object against the new one, section by section (raw code + reloc offsets/types), symbols by name
import sys,struct,re,glob
R=sys.argv[1]
def rd(p):
    b=open(p,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; N={}; i=0; sec={}
    while i<ny:
        q=b[sp+18*i:sp+18*i+18]; n=b[st+struct.unpack('<I',q[4:8])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q[:8].rstrip(b'\0')
        N[i]=n.decode('latin1'); s=struct.unpack('<h',q[12:14])[0]
        if s>0 and not N[i].startswith('.'): sec.setdefault(s,[]).append(N[i])
        i+=1+q[17]
    out=[]
    for k in range(ns):
        h=20+40*k; nm=b[h:h+8].rstrip(b'\0').decode(); sz,ptr,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]
        if nm in('.drectve','.debug$S','.debug$T','.debug$F'): continue
        out.append((nm,b[ptr:ptr+sz],tuple((struct.unpack_from('<I',b,rp+10*j)[0],struct.unpack_from('<H',b,rp+10*j+8)[0],N[struct.unpack_from('<I',b,rp+10*j+4)[0]]) for j in range(nr)),tuple(sorted(sec.get(k+1,[])))))
    return out
only=[];other=[]
for a in open(R+'/in.txt').read().split():
    h,n=rd(R+'/cc/head/%s.obj'%a),rd(R+'/cc/new/%s.obj'%a)
    key=lambda x:[(s[0],s[1],tuple(r[:2] for r in s[2])) for s in x]
    if key(h)==key(n):
        ch=[(x,y) for s,t in zip(h,n) for x,y in list(zip((r[2] for r in s[2]),(r[2] for r in t[2])))+list(zip(s[3],t[3])) if x!=y]
        only.append(a); print(a,'NAME-ONLY',len(ch),ch[0][0][:40] if ch else 'NO CHANGE','->',ch[0][1][:60] if ch else '')
    else: other.append(a); print(a,'OTHER sections',len(h),len(n))
print('name-only',len(only),'other',len(other),other)
