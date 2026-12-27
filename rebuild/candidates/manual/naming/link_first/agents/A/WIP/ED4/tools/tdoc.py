"""tdoc.py OBJDIR ADDR... : per row: retail class tables the own function stores, slot 0, what the ??_G of HEAD's object and of the new one calls, ??_G / ??1 bytes against retail. TSV: row table slot0 headcall newcall retailcallee verdict"""
import sys,os,struct
sys.path.insert(0,os.environ['L']+'/tools'); sys.argv0=sys.argv; import gdt
from gdt import fn,rd
O=sys.argv[1]
def callee(F,s):
    b,R=F[s]; c=[nm for ra,nm,t in R if t==20]; return c[0] if c else '-'
for a in sys.argv[2:]:
    N=fn(O+'/%s.new.obj'%a); H=fn(O+'/%s.head.obj'%a) if os.path.exists(O+'/%s.head.obj'%a) else {}
    leaf=next(l.split()[2] for l in open(__import__('subprocess').run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0],errors='replace') if l.startswith('// Leaf:'))
    if leaf not in N: print(a,'leaf not found',leaf[:60]); continue
    b,R=N[leaf]; va=int(a,16); r=rd(va,len(b)); T=[(nm,struct.unpack_from('<I',r,ra)[0]) for ra,nm,t in R if nm.startswith('??_7')]
    if not T: print(a,'no table stored'); continue
    for nm,t in dict.fromkeys(T):
        c=nm[4:-4]; g='??_G'+c+('@@' if not c.endswith('@@') else '')+'UAEPAXI@Z'; g=next((x for x in N if x.startswith('??_G'+c)),None); s0=struct.unpack('<I',rd(t,4))[0]
        if not g: print('\t'.join((a,nm,'%08x'%t,'%08x'%s0,'-','-','-','no ??_G in the object'))); continue
        gb,gr=N[g]; q=rd(s0,len(gb)); m={x for ra,_,_ in gr for x in range(ra,ra+4)}; eq=all(gb[i]==q[i] for i in range(len(gb)) if i not in m)
        rc=next(('%08x'%((s0+ra+4+struct.unpack_from('<i',q,ra)[0])&0xffffffff) for ra,x,ty in gr if ty==20),'-')
        print('\t'.join((a,nm,'%08x'%t,'%08x'%s0,callee(H,g) if g in H else '-',callee(N,g),rc,'EQUAL' if eq else 'DIFFERS %d'%len(gb))))
