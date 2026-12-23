import sys; sys.path.insert(0,sys.argv[0].rsplit('/',1)[0])
from pe import *
# list tables: slot 4 is a deleting destructor whose dtor stores 012b1ab0 or the table is in 012b1a00..012b8200 with slots 5..15 shaped like forwarders
PURE=None
tabs=[]
refs=[v for nm,v in absrefs(0x12b1ab0) if nm=='.text']
print('sites storing 012b1ab0:',len(refs))
owners=sorted({fn(v) for v in refs})
own={}
import collections
# every dword in .rdata pointing to a deleting dtor -> table start = addr-0x10
C=calls()
PC=u32(0x12b1ab0)
print('purecall %08x'%PC)
rd_=[s for s in secs if s[0]=='.rdata'][0]
out=[]
for v in range(0x12b1a00,0x12b8400,4):
    # table start: some code stores it
    rs=[x for nm,x in absrefs(v) if nm=='.text']
    if not rs: continue
    sl=[u32(v+4*i) for i in range(18)]
    if not all(T0<=x<T1 for x in sl[:16] if x): continue
    if not all(sl[:16]): continue
    # slot 15 GetCount forwarder: 8b 49 04 8b 01 ff 60 28
    if rd(sl[15],8)!=bytes.fromhex('8b49048b01ff6028'): continue
    out.append((v,sl,rs))
print(len(out))
f=open(L+'/lists.tsv','w')
for v,sl,rs in out:
    if '-v' in sys.argv: print('%08x'%v,'abs' if sl[0]==PC else 'con',' '.join('%08x'%x if x and T0<=x<T1 else '-' for x in sl),'st:',' '.join(fn(x) for x in rs))
    f.write('\t'.join(['%08x'%v,'abs' if sl[0]==PC else 'con']+['%08x'%x if x else '-' for x in sl]+[' '.join(fn(x) for x in rs)])+'\n')
