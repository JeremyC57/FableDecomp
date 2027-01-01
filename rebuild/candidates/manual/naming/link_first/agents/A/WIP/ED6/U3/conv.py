"""conv.py ROW.. : every free function of the row's object now and at HEAD: calling convention in the name (YI fastcall, YA cdecl), whether a function with equal bytes calls it, the address Fable.exe calls there, and how Fable.exe's caller passes the arguments (add esp behind the call = cdecl)."""
import os,sys,struct,re,capstone
S=os.environ['S']; ROWS=sys.argv[1:]; src=open(S+'/keep/ED6/UI/ownfull.py').read(); sys.argv=['x','w/U3A']; exec(src[:src.index('for a in rows:\n    p=D+')])
cs=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def free(p,a):
    F=funcs(p); o={}; st=[k for k in F if F[k][0]==1]
    nm={n for n in F}|{x for v in F.values() for _,x in v[2]}
    for n in nm:
        if re.search(r'@@Y[AIG]',n) and n[:2]!='??' or re.match(r'\?\?\$.*@@Y[AIG]',n): o[n]=[set(),None]
    for k,(sel,b,R) in F.items():
        ad=HOME.get(k) or (a if sel==1 and k==LEAF.get(a) else None)
        if not ad: continue
        r=rd(int(ad,16),len(b)); m={i for q,_ in R for i in range(q,q+4)}; eq=all(i in m or b[i]==r[i] for i in range(len(b)))
        for n in o:
            if n==k: o[n][1]='equal' if eq else 'differs'
        if eq:
            for q,n in R:
                if n in o and r[q-1]==0xE8:
                    t='%08x'%((int(ad,16)+q+4+struct.unpack_from('<i',r,q)[0])&0xffffffff); nx=next(cs.disasm(r[q+4:q+12],0),None); o[n][0].add((t,'callee' if not(nx and nx.mnemonic=='add' and nx.op_str.startswith('esp')) else 'add esp behind the call'))
    return o
t=lambda n:re.search(r'@@(Y[AIG])',n)[1]; key=lambda n:re.sub(r'@@Y[AIG]','@@Y#',n)
for a in ROWS:
    for w,d in(('now','w/U3A'),):
        N=free('w/U3A/on/obj/%s.obj'%a,a); H={key(n):(n,v) for n,v in free('w/U3H/on/obj/%s.obj'%a,a).items()}
    print('##',a)
    for n,(c,e) in sorted(N.items(),key=lambda x:(not x[1][0],x[0])):
        h=H.get(key(n)); print('  ',('called '+','.join(sorted(x[0]+(' CDECL IN FABLE.EXE' if 'add' in x[1] else '') for x in c))) if c else 'not called','|',t(n),e or 'not in the object or no home','| before','absent' if not h else t(h[0])+(' called' if h[1][0] else ' not called'),'|',n[:120])
