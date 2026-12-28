"""thincheck.py KIT [ROW..] : the function of every row, read in the object that holds it (r/KIT/cc/new/ROW.obj; for a thin row that is its parent's), against the bytes of Fable.exe. Main, 2026-12-27, after C_SUBCOMP_1:
a thin row was only counted, and its parent's object did not hold the function. The name is HAND0.tsv's, else the full // Leaf: of the text, else self_symbols.tsv's. Bytes without the four of a relocation; the target
of each relocation in Fable.exe must be an address that the name has in self_symbols.tsv, reloc_bindings.tsv, the kit's names or a leaf. Last line: THINCHECK KIT rows N equal E bad B"""
import struct,sys,re,subprocess,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; R=S+'lanes/CB2/r/%s/'%K; rows=sys.argv[2:] or open(R+'in.txt').read().split(); O=S+'wt_coord/rebuild/oracles/'
sys.path.insert(0,S+'lanes/CB2/tools'); import hand0
b=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]
SEC=[struct.unpack_from('<IIII',b,so+40*i+8) for i in range(struct.unpack_from('<H',b,pe+6)[0])]
def rd(a,n):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=a<va+0x400000+rs: return b[rp+a-0x400000-va:rp+a-0x400000-va+n]
A=collections.defaultdict(set); own={}
for l in open(O+'self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: A[q[1]].add(q[0]); own[q[0]]=q[1]
for l in open(O+'reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: A[q[0]].add(q[1])
for l in open(S+'research/gs/leafhomes.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: A[q[1]].add(q[0])
H={a:n for a,(o,n) in hand0.own(R).items()}
for a,n in H.items(): A[n].add(a)
import os
_x=S+'lanes/CB2/extra/%s/SELF_MULTI_OK.tsv'%K     # 2026-12-28: the compiler's names _$E1, _$E2 of an initializer stand in no table of the head, only in the kit's own list
for l in (open(_x) if os.path.exists(_x) else ()):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[0]!='symbol': A[q[0]].add(q[1]); own.setdefault(q[1],q[0])
def fn(p,name):
    b=open(p,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; i=0; N={}
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; q=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); N[i]=(q.decode('latin-1'),struct.unpack_from('<I',b,o+8)[0],struct.unpack_from('<h',b,o+12)[0]); i+=1+b[o+17]
    for q,v,s in N.values():
        if q==name and s>0:
            h=20+40*(s-1); sz,ptr,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]; in_s=sorted(x[1] for x in N.values() if x[2]==s and x[1]>v and not x[0].startswith('$')); e=in_s[0] if in_s else sz
            return b[ptr+v:ptr+e],[(struct.unpack_from('<I',b,rp+10*j)[0]-v,N[struct.unpack_from('<I',b,rp+10*j+4)[0]],struct.unpack_from('<H',b,rp+10*j+8)[0]) for j in range(nr) if v<=struct.unpack_from('<I',b,rp+10*j)[0]<e],v
ok=bad=0
for a in rows:
    t=open(R+'e/%s.cpp'%a,encoding='latin-1').read(); m=re.search(r'(?m)^// Leaf:\s*(\?\S+@@\S+|_\$E\d+)',t); n=H.get(a) or own.get(a) or (m and m[1]); thin='thin' if re.search(r'(?m)^#include "\.\./src/compiled/',t) else 'own '
    f=fn(R+'cc/new/%s.obj'%a,n) if n else None
    if not f and m: n=m[1]; f=fn(R+'cc/new/%s.obj'%a,n)
    if not f: print('BAD',a,thin,'NOT IN THE OBJECT',str(n)[:110]); bad+=1; continue
    x,rel,v=f; y=bytearray(rd(int(a,16),len(x))); x0=bytearray(x); note=[]
    for o,(q,sv,ss),ty in rel:
        val=struct.unpack_from('<I',y,o)[0]; ad=struct.unpack_from('<I',x0,o)[0]; x0[o:o+4]=y[o:o+4]
        if q.startswith('$L') or not q: 
            if val!=(int(a,16)+sv-v+ad)&0xffffffff: note.append('%x label'%o)
            continue
        tgt=(int(a,16)+o+4+val-ad if ty==0x14 else val-ad)&0xffffffff
        if '%08x'%tgt not in A.get(q,()) and not q.startswith(('__real@','??_C@')): note.append('%x %s is %08x here'%(o,q[:60],tgt))
    df=[i for i in range(len(x0)) if x0[i]!=y[i]]
    if df or note: print('BAD' if df else 'NAME',a,thin,len(x),'bytes, differing',len(df),[hex(i) for i in df[:4]],' | '.join(note)[:300])
    else: print('EQUAL',a,thin,len(x),'bytes',len(rel),'relocations',n[:80])
    bad+=bool(df); ok+=not df
print('THINCHECK',K,'rows',len(rows),'equal',ok,'bad',bad)
