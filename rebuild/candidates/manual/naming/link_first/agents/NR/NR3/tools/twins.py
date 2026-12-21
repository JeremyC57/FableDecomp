# masked (rel32 calls/jumps wild) and exact twins of the given rows, one regex pass each over .text
import sys,re,pickle,struct
ROWS=sys.argv[1:]; sys.argv=sys.argv[:1]
exec(open('idx.py').read().split("I=pickle")[0])
import capstone; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
T=pickle.load(open('trk.pkl','rb')); K=sorted(int(x,16) for x in T); import bisect
def body(a):
    n=K[bisect.bisect(K,a)]; c=R.text[a-R.tlo:min(n,a+600)-R.tlo]; ins=list(md.disasm(c,a))
    while ins and ins[-1].mnemonic in('int3','nop'): ins.pop()
    return ins
def sig(ins): return b''.join(re.escape(bytes(i.bytes[:1]))+b'.{4}' if i.bytes[0] in(0xe8,0xe9) and i.size==5 else re.escape(bytes(i.bytes)) for i in ins)
def tg(p,ins): return [ (p-ins[0].address+i.address+5+struct.unpack('<i',R.text[p-R.tlo+i.address-ins[0].address+1:][:4])[0]) for i in ins if i.bytes[0] in(0xe8,0xe9) and i.size==5]
for w in ROWS:
    a=int(w,16); ins=body(a); m=[x.start()+R.tlo for x in re.finditer(sig(ins),R.text,re.S)]; t0=tg(a,ins)
    ex=[x for x in m if tg(x,ins)==t0 and x!=a]
    print(w,'len',sum(i.size for i in ins),'masked',len(m)-1,'exact',['%08x'%x for x in ex][:8])
