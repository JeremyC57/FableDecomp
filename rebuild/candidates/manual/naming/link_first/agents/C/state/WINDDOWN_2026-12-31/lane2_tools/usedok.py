"""usedok.py KIT USEDCOPIES.txt OUT : the used copies that differ (usedcopies.py on the built objects), against r/KIT/USED_OK.txt (row TAB home TAB byte count; only lines main has approved for this kit; '#' = comment).
A line passes only when row, home and byte count stand in the list AND the copy in the new object (OUT/lv) has the same bytes and the same relocations (offset, type, name) as the copy in HEAD's object of that row
(OUT/own_head), where it is used too. Every other used differing copy stops, and so does a listed line that did not come up. Last line USEDOK KIT used n accepted a stops s; exit 1 when s is not 0. (main, 2026-12-30)"""
import sys,os,re,struct
S='/tmp/claude-0/s/912842151751/scratchpad/'; K,U,O=sys.argv[1:4]; P=S+'lanes/CB2/r/%s/USED_OK.txt'%K; stops=0; acc=0
ok=[tuple(l.split('#')[0].split()) for l in open(P)] if os.path.exists(P) else []; ok=[x for x in ok if x]
N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
def obj(p):   # name -> (bytes, relocations) of each defined function, and all names that a relocation outside its own section asks for
    b=open(p,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,ny=struct.unpack_from('<II',b,8); oh=struct.unpack_from('<H',b,16)[0]; st=sp+18*ny; i=0; Y={}
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; q=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); v,s,t,c,x=struct.unpack_from('<IhHBB',b,o+8); Y[i]=(N(q.decode('latin-1')),v,s,t); i+=1+x
    F={}; used={}
    for k in range(ns):
        h=20+oh+40*k; sz,ptr,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]; r=[]
        for j in range(nr):
            a,y,ty=struct.unpack_from('<IIH',b,rp+10*j); q,v,s,t=Y[y]; q='$L+%x'%v if q.startswith('$L') else q; r.append((a,ty,q)); s!=k+1 and used.setdefault(q,[]).append(k)
        for q,v,s,t in Y.values():
            if s==k+1 and q.startswith('?') and v==0: F[q]=(b[ptr:ptr+sz],tuple(r))
    return F,used
seen=set()
L=[l.rstrip('\n').split('\t') for l in open(U,errors='replace')]; L=[q for q in L if len(q)>5 and q[4].startswith('USED')]
for q in L:
    r,h,n=q[0],q[1],q[2]; k=(r,h,n)
    if k not in ok: print('USEDOK STOP',r,h,n,'not in the list'); stops+=1; continue
    seen.add(k); new='%s/lv/%s/%s/%s/%s.obj'%(O,r[:2],r[2:4],r,r); old='%s/own_head/%s.obj'%(O,r); s=N(q[-1])
    if not (os.path.exists(new) and os.path.exists(old)): print('USEDOK STOP',r,h,'an object is missing'); stops+=1; continue
    (a,ua),(b,ub)=obj(new),obj(old); m=[x for x in a if x.startswith(s)]
    if len(m)!=1 or m[0] not in b: print('USEDOK STOP',r,h,'the copy is not in both objects',len(m)); stops+=1; continue
    x,y=a[m[0]],b[m[0]]
    if x!=y or m[0] not in ub: print('USEDOK STOP',r,h,'not as at HEAD: bytes',x[0]==y[0],'relocations',x[1]==y[1],'used at HEAD',m[0] in ub); stops+=1; continue
    acc+=1; print('USEDOK as at HEAD',r,h,len(x[0]),'bytes',len(x[1]),'relocations, both equal, used there too:',m[0][:120])
for k in ok:
    if k not in seen: print('USEDOK STOP the list has a line that did not come up:',*k); stops+=1
print('USEDOK %s used %d accepted %d stops %d'%(K,len(L),acc,stops)); sys.exit(1 if stops else 0)
