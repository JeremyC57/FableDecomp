#!/usr/bin/env python3
"""openfacts.py <open.tsv: address first> <probe folder> <uses_all.tsv> <Fable.exe> <out.tsv>: what the link data knows about each open address."""
import sys,struct,collections,os
op,LP,US,EXE,OUT=sys.argv[1:6]
A=[l.split('\t')[0] for l in open(op).read().split('\n')[1:] if l]; AS=set(A)
f=open(EXE,'rb').read(); pe=struct.unpack_from('<I',f,0x3c)[0]; n=struct.unpack_from('<H',f,pe+6)[0]; so=pe+24+struct.unpack_from('<H',f,pe+20)[0]
secs=[struct.unpack_from('<IIII',f,so+40*i+8) for i in range(n)]
def rd(va,l):
    for vs,rva,rs,po in secs:
        if rva<=va-0x400000<rva+rs: return f[po+va-0x400000-rva:][:l]
    return b''
self={}
for l in open(LP+'/self.tsv'):
    a,s=l.rstrip('\n').split('\t')[:2]; self[a]=s
uses=collections.defaultdict(lambda:collections.defaultdict(list)); other=collections.defaultdict(collections.Counter)
for i,l in enumerate(open(US)):
    q=l.rstrip('\n').split('\t')
    if i and q[6] in AS: uses[q[6]][q[0]].append((q[2] or q[1],q[4],q[3]))
names={a:set(uses[a])|({self[a]} if a in self else set()) for a in A}
want=collections.defaultdict(set)
for a in A:
    for s in names[a]: want[s].add(a)
for i,l in enumerate(open(US)):
    q=l.rstrip('\n').split('\t')
    if i and q[0] in want and q[6] not in want[q[0]]: other[q[0]][q[6]]+=1
defs=collections.defaultdict(list)
for l in open(LP+'/coff.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[1]=='D' and q[2] in want: defs[q[2]].append((q[0],q[4]))
def func(o,sym):
    b=open(f'{LP}/obj/{o}.obj','rb').read(); ns,_,ps,nsy=struct.unpack_from('<HIII',b,2); st=ps+18*nsy; i=0
    while i<nsy:
        r=b[ps+18*i:ps+18*i+18]
        nm=r[:8].rstrip(b'\0') if r[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',r[4:8])[0]:].split(b'\0',1)[0]
        v,sc,ty,cl,aux=struct.unpack('<IhHBB',r[8:])
        if nm==sym.encode() and sc>0 and cl==2:
            h=b[20+40*(sc-1):60+40*(sc-1)]; sz,po,pr,_,nr=struct.unpack_from('<IIIIH',h,16)
            return b[po+v:po+sz],{struct.unpack_from('<I',b,pr+10*k)[0]-v for k in range(nr)}
        i+=1+aux
    return None
def cmpr(o,sym,a):
    r=func(o,sym)
    if not r: return 'no code'
    d,rel=r; w=rd(int(a,16),len(d)); m=set()
    for x in rel: m|={x,x+1,x+2,x+3}
    # padding behind the last instruction may differ: only bytes up to the end of the copy count
    df=[i for i in range(min(len(d),len(w))) if i not in m and d[i]!=w[i]]
    return f'equal({len(d)})' if not df and len(w)==len(d) else f'differs({len(d)},+{df[0]:x})'
rows=0; ct=collections.Counter()
with open(OUT,'w') as g:
    g.write('address\tname\tname_is\tstrong_in\tpick_any_equal_in\tpick_any_differs_in\tused_at(row@place)\tother_targets_of_the_name\n')
    for a in A:
        ct['addresses with no name in use and no self' if not names[a] else 'addresses']+=1
        for s in sorted(names[a]):
            st,eq,di=[],[],[]
            for o,sel in sorted(defs[s]):
                c=cmpr(o,s,a)
                (st if sel=='1' else eq if c.startswith('equal') else di).append(f'{o}:{c}')
            k='self+used' if self.get(a)==s and uses[a].get(s) else 'self' if self.get(a)==s else 'used'
            ct[k]+=1; ct['strong copy differs']+=sum('differs' in x for x in st); ct['pick-any equal']+=len(eq); ct['pick-any differs']+=len(di)
            u=sorted({f'{r}@{p}' for r,p,_ in uses[a].get(s,[])})
            g.write('\t'.join([a,s,k,' '.join(st),' '.join(eq),' '.join(di),' '.join(u),' '.join(f'{t if len(t)==8 and t.isalnum() else "unread"}:{c}' for t,c in other[s].most_common(12))])+'\n'); rows+=1
print(rows,dict(ct))
