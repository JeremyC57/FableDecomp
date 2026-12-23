"""every landed row that references one of the input's landed addresses, read from Fable.exe (rel32 call/jmp/jcc and absolute dwords inside the row's retail bytes).
-> tmp/callers.tsv: address  caller  kinds  listed(y/n: the caller stands in the input as a user of a differing name)"""
import bisect
from common import *
D=inp();T={int(d['addr'],16):d['addr'] for d in D};listed=collections.defaultdict(set)
for d in D:
    if int(d['n'])!=len(d['rows'].split()):print('cut list',d['addr'],d['used'][:60],d['n'],len(d['rows'].split()))
    listed[d['addr']]|=set(d['rows'].split())
rowbytes('x');import common
R=[]
E=catalog()
for a,q in common._sz.items():
    if a not in E:continue
    try:R.append((int(a,16),len(bytes.fromhex(q[3])),a))
    except ValueError:pass
print('landed rows',len(E),'with bytes',len(R));out=[]
for va,n,a in sorted(R):
    b=rd(va,n)
    if len(b)<n:continue
    k=collections.defaultdict(set)
    for i in range(n-3):
        v=int.from_bytes(b[i:i+4],'little')
        if v in T:k[v].add('abs')
        t=(va+i+4+v)&0xffffffff
        if t in T and i:
            if b[i-1] in(0xe8,0xe9):k[t].add('call' if b[i-1]==0xe8 else 'jmp')
            elif i>1 and b[i-2]==0x0f and 0x80<=b[i-1]<=0x8f:k[t].add('jcc')
    for t,s in k.items():out.append((T[t],a,','.join(sorted(s)),'y' if a in listed[T[t]] else 'n'))
with open(ME+'/tmp/callers.tsv','w') as f:
    for o in sorted(out):f.write('\t'.join(o)+'\n')
print(len(out),collections.Counter(o[3] for o in out))
