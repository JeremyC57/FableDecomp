"""forms.py SYM : over lp5 (or OBJ) every form of SYM: size, rows, relocations, disassembly"""
import os,sys,collections,re,capstone
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
L=[os.path.join(d,f) for d,_,fs in os.walk(os.environ.get('OBJ') or S+'/lanes/LK2/lp5/obj') for f in fs if f.endswith('.obj')]; C=collections.defaultdict(list); c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for p in L:
    b=open(p,'rb').read()
    if A[1].encode() not in b: continue
    F=funcs(p)
    if A[1] in F:
        s,d,R=F[A[1]]; u=any(any(x==A[1] for _,x in v[2]) for v in F.values()); C[bytes(d),tuple(x for _,x in R)].append(p[-12:-4]+('*' if u else ''))
for (d,R),v in C.items():
    print('==',len(d),len(v),' '.join(v[:12]),'|',[r[:60] for r in R])
    if len(A)>2: print('   ',' ; '.join('%s %s'%(i.mnemonic,i.op_str) for i in c.disasm(d,0)))
