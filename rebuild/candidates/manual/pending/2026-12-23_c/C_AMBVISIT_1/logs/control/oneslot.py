"""oneslot.py: Fable.exe: (1) every class-table address stored by the visitor's functions; (2) every address in .rdata whose word is __purecall 0x00BFEA08
and whose next word is no code address (a one-slot abstract table), with the code places that hold that address as an immediate."""
import os,re,struct
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
S=[(b[o+40*i:o+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',b,o+40*i+8) for i in range(ns)]
def sec(a):
    for n,vs,va,rs,ro in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return n,va+0x400000,rs,ro
def rd(a):
    s=sec(a); k=a-s[1] if s else 0
    return struct.unpack_from('<I',b,s[3]+k)[0] if s and k+4<=s[2] else None
code=lambda v: v is not None and (sec(v) or ('',))[0]=='.text'
print('sections',[(s[0],hex(s[2]+0x400000),hex(s[3])) for s in S])
for a,n in ((0xC44BC0,16),(0xC44D80,18),(0xC44DC0,103),(0xC45070,7),(0xC45080,30)):
    t=[]
    for i in range(n-3):
        v=rd(a+i); s=sec(v)
        if s and s[0]=='.rdata': t.append('%08X slots %s'%(v,['%08X'%rd(v+4*k) for k in range(3)]))
    print('%08X'%a,'tables stored:',t or 'none')
T=next(s for s in S if s[0]=='.text'); tx=b[T[4]:T[4]+T[3]]; one=[]; two=0
for n,vs,va,rs,ro in S:
    if n!='.rdata': continue
    for k in range(0,rs-8,4):
        if struct.unpack_from('<I',b,ro+k)[0]==0xBFEA08 and not code(struct.unpack_from('<I',b,ro+k+4)[0]):
            a=va+0x400000+k; p=struct.pack('<I',a); w=[]; i=tx.find(p)
            while i>=0: w.append('%08X'%(T[2]+0x400000+i)); i=tx.find(p,i+1)
            one.append((a,w))
ref=[x for x in one if x[1]]
print('words __purecall followed by no code address:',len(one),'; held by code:',len(ref))
for a,w in ref: print('  %08X'%a,'held at',w, 'previous word %08X'%rd(a-4))
