# leaf.py ADDR head.obj new.obj: find the function of each object that has the exe's bytes at ADDR outside its relocations; print the relocations that differ, with the exe's target and the addresses the new name is bound to
import sys,os,struct
a,h,n=sys.argv[1:4]; sys.argv=['x']; W=os.environ['W']; sys.path[:0]=[os.environ['L']]
import pe
def code(o):
    d=open(o,'rb').read(); ns,=struct.unpack_from('<H',d,2); so,nsym=struct.unpack_from('<II',d,8); st=so+18*nsym
    def nm(b): return b.rstrip(b'\0').decode('latin1') if b[:4]!=b'\0\0\0\0' else d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode('latin1')
    S=[]; i=0
    while i<nsym:
        e=d[so+18*i:so+18*i+18]; v,sec,ty,cl,ax=struct.unpack('<IhHBB',e[8:]); S+=[(nm(e[:8]),v,sec,ty,cl)]+[None]*ax; i+=1+ax
    out={}
    for k in range(ns):
        q=d[20+40*k:60+40*k]; sz,pt,pr=struct.unpack_from('<III',q,16); nr,=struct.unpack_from('<H',q,32); ch,=struct.unpack_from('<I',q,36)
        if not ch&0x20: continue
        R=[]
        for r in range(nr):
            f,s,t=struct.unpack_from('<IIH',d,pr+10*r); R.append((f,t,S[s][0],struct.unpack_from('<I',d,pt+f)[0]))
        for s in S:
            if s and s[2]==k+1 and s[3]==0x20 and s[1]==0: out[s[0]]=(d[pt:pt+sz],R)
    return out
H,N=code(h),code(n); v=int(a,16)
def ret(b,R):
    m=set(i for f,_,_,_ in R for i in range(f,f+4)); e=pe.rd(v,len(b)); return all(x==y or i in m for i,(x,y) in enumerate(zip(b,e)))
def pick(O):
    c=[s for s,(b,R) in O.items() if ret(b,R)]; return max(c,key=lambda s:len(O[s][0])) if c else None
x,y=pick(H),pick(N)
print(a,'HEAD',x,len(H[x][0]) if x else 'NO MATCH'); print('         NEW ',y,len(N[y][0]) if y else 'NO MATCH %s'%sorted(((len(b),s) for s,(b,R) in N.items()),reverse=True)[:4])
if x and y:
    B={}
    for f in ('reloc_bindings.tsv',):
        for l in open(W+'/rebuild/oracles/'+f):
            p=l.rstrip('\n').split('\t'); B.setdefault(p[0],set()).add(p[1])
    if len(H[x][1])!=len(N[y][1]): print('   relocation counts',len(H[x][1]),len(N[y][1]))
    for (o,t,s,ad),(o2,t2,s2,ad2) in zip(H[x][1],N[y][1]):
        if (o,t)!=(o2,t2): print('   OFFSET',hex(o),hex(o2)); break
        w=pe.u32(v+o); tgt=(w-ad2)&0xffffffff if t in(6,7) else (v+o+4+w)&0xffffffff
        if s!=s2 or ad!=ad2: print('   ',hex(o),s,'+%x'%ad,'->',s2,'+%x'%ad2,'| exe %08x'%tgt,'bound',','.join(sorted(B.get(s2,['-']))))
        elif B.get(s2) and '%08x'%tgt not in B[s2]: print('   WRONG TARGET',s2,'%08x'%tgt,B[s2])
