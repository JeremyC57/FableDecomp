# vtlist.py <vt hex> <n>: retail vftable dwords with self_symbols / reloc_bindings names
import sys,struct,os
W=os.environ['W']; E=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[]
for i in range(ns):
    q=so+40*i; vsz,va_,rs,rp=struct.unpack_from('<IIII',E,q+8); SEC.append((va_+0x400000,rs,rp))
def rd(va):
    for v,rs,rp in SEC:
        if v<=va<v+rs: return struct.unpack_from('<I',E,rp+va-v)[0]
ss={};rb={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t'); ss.setdefault(q[0].lower(),q[1] or (q[3] if len(q)>3 else ''))
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: rb.setdefault(q[1].lower(),set()).add(q[0])
vt=int(sys.argv[1],16); n=int(sys.argv[2])
for i in range(n):
    a=vt+4*i; d=rd(a); k='%08x'%d
    print(i,'%08x'%a,k,ss.get(k,'-')[:110],'|',' '.join(sorted(rb.get(k,[])))[:110], '| VT@' + ' '.join(rb.get('%08x'%a,[])) if '%08x'%a in rb else '')
