"""exe.py KIT SRC OBJ ROWS|FILE [NAMES.tsv ..] : owner, 2026-12-28: "ensure we are comparing our code to retail, not code we wrote". The function of every row in OBJ/ROW.obj against the bytes of Fable.exe, and the
target of every relocation. SRC: folder with ROW.cpp, or a kit's stage. NAMES.tsv: address name (the kit's SELF_SYMBOLS.tsv), its TABLE_CHANGES.tsv, or lines `symbol address` for a datum the kit names anew (with the PDB as reason in the README). Made from lanes/CB2/tools/thincheck.py. Any row that is not EQUAL (bytes or a target) = exit code 1."""
import struct,sys,re,subprocess,collections
S='SCRATCH/'; K,SRC,OBJ=sys.argv[1:4]; rows=open(sys.argv[4]).read().split() if __import__('os').path.exists(sys.argv[4]) else sys.argv[4].split(','); O=S+'wt_census/rebuild/oracles/'
import glob
def src(a):
    g=glob.glob(SRC+'/%s.cpp'%a) or glob.glob(SRC+'/rebuild/src/**/*_%s.cpp'%a,recursive=True) or glob.glob(S+'wt_census/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))
    return open(g[0],encoding='latin-1').read()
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
H={}
for f in sys.argv[5:]:
    for l in open(f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.match('[0-9a-f]{8}$',q[0]): H[q[0]]=q[1]
        elif len(q)>2 and q[0] in('add','replace') and re.match('(0x)?[0-9a-fA-F]{8}$',q[2]): A[q[1]].add(q[2].lower().replace('0x',''))   # TABLE_CHANGES.tsv: action symbol address
        elif len(q)>1 and re.match('[0-9a-f]{8}$',q[1]): A[q[0]].add(q[1]); own.setdefault(q[1],q[0])   # symbol address (a datum, SELF_MULTI_OK.tsv)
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
UNW=set()
for l in open(O+'self_symbols.tsv',errors='replace'):
    if '\tUnwind@' in l: UNW.add(l[:8])
for f in sys.argv[5:]:   # 2026-12-29: the marks the kit itself brings (column 4 = Unwind@ADDRESS); a mark only says HOW the row is compared
    for l in open(f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[3]=='Unwind@'+q[0]: UNW.add(q[0])
def unwind(p,a):   # 2026-12-29: an unwind row (cleanup code of a function): the block in the object ends at `__ehhandler$name`; in Fable.exe the block ends at the same helper, the first one behind the row. Compared: from the row's address to the helper, bytes and targets.
    b=open(p,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; i=0; N={}; A0=int(a,16); w=rd(A0,0x600) or b''
    e=next((j for j in range(len(w)-10) if w[j]==0xb8 and w[j+5]==0xe9 and (A0+j+10+struct.unpack_from('<i',w,j+6)[0])&0xffffffff==0xbfeb34),None)
    if e is None: return None
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; q=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); N[i]=(q.decode('latin-1'),struct.unpack_from('<I',b,o+8)[0],struct.unpack_from('<h',b,o+12)[0]); i+=1+b[o+17]
    par=set(x[0] for x in (l.split('\t')[1:2] for l in open(O+'self_symbols.tsv',errors='replace') if l.startswith(a)))|({H[a]} if a in H else set())|{m[1] for m in re.finditer(r'(?m)^// Leaf:\s*(\?\S+@@\S+)',src(a))}
    for q,v,s in N.values():
        if q.startswith('__ehhandler$') and q[12:] in par and s>0 and v-e>=0:
            h=20+40*(s-1); ptr,rp=struct.unpack_from('<II',b,h+20); nr=struct.unpack_from('<H',b,h+32)[0]; v0=v-e
            return b[ptr+v0:ptr+v],[(struct.unpack_from('<I',b,rp+10*j)[0]-v0,N[struct.unpack_from('<I',b,rp+10*j+4)[0]],struct.unpack_from('<H',b,rp+10*j+8)[0]) for j in range(nr) if v0<=struct.unpack_from('<I',b,rp+10*j)[0]<v],v0
for a in rows:   # the kit's own names, from the // Leaf: line of its texts
    m=re.search(r'(?m)^// Leaf:\s*(\?\S+@@\S+)',src(a))
    if m: A[m[1]].add(a)
ok=bad=nam=0
for a in rows:
    t=src(a); m=re.search(r'(?m)^// Leaf:\s*(\?\S+@@\S+|_\$E\d+)',t); n=H.get(a) or own.get(a) or (m and m[1]); thin='thin' if re.search(r'(?m)^#include "\.\./src/compiled/',t) else 'own '
    f=unwind(OBJ+'/%s.obj'%a,a) if a in UNW else fn(OBJ+'/%s.obj'%a,n) if n else None
    if a in UNW: m=None
    if not f and m: n=m[1]; f=fn(OBJ+'/%s.obj'%a,n)
    if not f: print('BAD',a,thin,'NOT IN THE OBJECT',str(n)[:110]); bad+=1; continue
    x,rel,v=f; y=bytearray(rd(int(a,16),len(x))); x0=bytearray(x); note=[]
    for o,(q,sv,ss),ty in rel:
        val=struct.unpack_from('<I',y,o)[0]; ad=struct.unpack_from('<I',x0,o)[0]; x0[o:o+4]=y[o:o+4]
        if q.startswith('$L') or not q: 
            if val!=(int(a,16)+sv-v+ad)&0xffffffff: note.append('%x label'%o)
            continue
        tgt=(int(a,16)+o+4+val-ad if ty==0x14 else val-ad)&0xffffffff
        if q.startswith('__ehhandler$') and '%08x'%tgt not in A.get(q,()):   # 2026-12-29: the function's own exception helper: `mov eax, its table; jmp __CxxFrameHandler 00bfeb34`; the table's content is compared by retail.sh
            h=rd(tgt,10) or b''; mg=struct.unpack_from('<I',h,1)[0] if len(h)==10 else 0; m0=rd(mg,4) or b''
            if q[12:]==n and len(h)==10 and h[0]==0xb8 and h[5]==0xe9 and (tgt+10+struct.unpack_from('<i',h,6)[0])&0xffffffff==0xbfeb34 and m0==b'\x20\x05\x93\x19': continue
        if '%08x'%tgt not in A.get(q,()) and not q.startswith(('__real@','??_C@')): note.append('%x %s is %08x here'%(o,q[:60],tgt))
    df=[i for i in range(len(x0)) if x0[i]!=y[i]]
    if df or note: print('BAD' if df else 'NAME',a,thin,len(x),'bytes, differing',len(df),[hex(i) for i in df[:4]],' | '.join(note)[:300])
    else: print('EQUAL',a,thin,len(x),'bytes',len(rel),'relocations',n[:80])
    bad+=bool(df); nam+=bool(note and not df); ok+=not df and not note
print('EXE',K,'rows',len(rows),'equal to Fable.exe',ok,'other bytes',bad,'other target',nam); sys.exit(ok!=len(rows))
