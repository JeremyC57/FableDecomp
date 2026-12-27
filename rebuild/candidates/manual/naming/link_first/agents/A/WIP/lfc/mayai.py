"""mayai.py EXE S LIST: LIST lines `addr class C|D [alloc]`: PDB flags of the class's default constructor / destructor, and which class table Fable.exe ties the address to
(constructor: the last store of an AI state table in its body; destructor: its caller is slot 0 of a table), with the name reloc_bindings.tsv gives that table."""
import sys,struct,re,collections
from capstone import *
exe,S,lst=sys.argv[1:4]; d=open(exe,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def off(v):
    for vs,va,rs,rp in sec:
        if va<=v-0x400000<va+rs: return v-0x400000-va+rp
md=Cs(CS_ARCH_X86,CS_MODE_32); tx=[(va+0x400000,rs,rp) for vs,va,rs,rp in sec][0]
def body(v):
    r=[]
    for i in md.disasm(d[off(v):off(v)+0x300],v):
        r.append(i)
        if i.mnemonic in('ret','int3') or i.mnemonic=='jmp': break
    return r
F=collections.defaultdict(dict)
for k in 'rf':
    c=None
    for l in open(S+'/tpi_%s.txt'%k,errors='replace'):
        m=re.match(r'== (\S+)',l)
        if m: c=m[1]; continue
        m=re.match(r'\s+(~?\w+) void \(\) \[(\w+)\]',l)
        if m and c: F[c,m[1]][k]=m[2]
T=collections.defaultdict(set); 
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.split('\t')
    if q[0].startswith('??_7'): T[int(q[1],16)].add(q[0][4:].split('@@6B')[0])
W=[l.split() for l in open(lst) if l.strip()]; want={int(w[0],16) for w in W}; C=collections.defaultdict(list); b,rs,rp=tx
for i in range(rs-5):
    if d[rp+i] in(0xe8,0xe9):
        t=(b+i+5+struct.unpack_from('<i',d,rp+i+1)[0])&0xffffffff
        if t in want: C[t].append(b+i)
words=collections.defaultdict(list)
for vs,va,r_,p in sec[1:]:
    for i in range(0,r_-3,4): words[struct.unpack_from('<I',d,p+i)[0]].append(va+0x400000+i)
bad=0
for w in W:
    a=int(w[0],16); c='CAIStateGroup_'+w[1]; f=F.get((c,('~' if w[2]=='D' else '')+c),{}); ok=f.get('r')==f.get('f')=='COMPGEN'
    if w[2]=='C':
        st=[int(m[1],16) for i in body(a) for m in [re.match(r'dword ptr \[\w+\], (0x[0-9a-f]+)$',i.op_str)] if i.mnemonic=='mov' and m and off(int(m[1],16)) and int(m[1],16)>0x122c000]; t=([x for x in st if any(y.startswith('CAIStateGroup_') for y in T[x])] or st)[-1:]; al=int(w[3],16); inal=any(al<=x<al+0x80 for x in C[a])
    else:
        t=[z for x in C[a] for y in range(x-0x20,x+1) for z in words.get(y,[])]; inal=None
    nm=sorted(set().union(*[T[x] for x in t])) if t else []; ok=ok and c in nm; bad+=not ok
    print('ok   ' if ok else 'CHECK',w[0],w[1],w[2],f,'table',[hex(x) for x in t],nm,'calls',[hex(x) for x in C[a]],'' if inal is None else 'in Alloc' if inal else 'not in its Alloc')
print(len(W),'checked',bad,'to look at')
