#!/usr/bin/env python3
"""calltgt.py KIT [NEWDIR HEADDIR [HOMES.tsv ROWS.txt]] (run in the repo root with FABLE_EXE set; HOMES = files with lines "address<TAB>name", comma between them, the first that has an address counts: the kit's new names, then research/gs/selfnames.tsv, then research/gs/leafhomes.tsv, which alone lacks many homes (main, 2026-12-27); without the last two: r/KIT/cc/kit.tsv with these lists, r/KIT/in.txt = row addresses) : the gap of copychk.sh (2026-12-27, 0x008FE616). uc_count.py calls a copy EQUAL when its bytes agree and every callee WITH a home points to it; a callee
without a home is not looked at. The build binds such a callee to the address Fable.exe calls there, and stops when that address has another name with other bytes (??_GCAIStateGroup_ServeFood
called its own object's ??1CAIStateGroup_ServeFood, 5 bytes, where Fable.exe calls 0x008FD288, ??1CAIStateGroupBase).
Reads r/KIT/cc/new and cc/head (copychk.sh fills them). For every function COMDAT with a home whose bytes agree with Fable.exe there: each code reference by name to a function that this object defines,
that has no home, and whose target in Fable.exe has a home under another name = CALLTGT; the defined body is compared with the bytes at the target. NEW = not in the row's HEAD object. Exit 1 when NEW != 0. BYTES DIFFER is always cured; 'bytes equal' can be an older spelling of the home: compare the copy's references with Fable.exe too, and name the case in the README (main)."""
import struct,sys,os,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; R=S+'lanes/CB2/r/%s/'%K; ND,HD=(sys.argv[2:4] if len(sys.argv)>3 else (R+'cc/new',R+'cc/head'))
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; k=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
SS=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(k)]
def rd(v,c):
    r=v-0x400000
    for vs,va,rs,rp in SS:
        if va<=r and r+c<=va+rs: return x[rp+r-va:rp+r-va+c]
home={}; at={}
norm=lambda n:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)
HF,RF=sys.argv[4:6] if len(sys.argv)>5 else (R+'cc/kit.tsv,'+S+'lanes/CB2/tmp/selfnames.tsv,'+S+'research/gs/leafhomes.tsv',R+'in.txt')
for h in HF.split(','):   # several files: an address of an earlier file is not read again (the kit's own names first)
    done=set(at)
    for l in open(h):
        q=l.rstrip('\n').split('\t')
        if len(q)<2 or not re.fullmatch('[0-9a-fA-F]{8}',q[0]) or int(q[0],16) in done: continue
        home.setdefault(norm(q[1]),set()).add(int(q[0],16)); at.setdefault(int(q[0],16),set()).add(norm(q[1]))
def pick(d,a,k):   # ROW.obj, or ROW.new.obj / ROW.head.obj of a build's _work/obj
    return next((f for f in (d+'/%s.obj'%a,d+'/%s.%s.obj'%(a,k)) if os.path.exists(f)),d+'/%s.obj'%a)
def obj(f):
    d=open(f,'rb').read(); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns; nsec,=struct.unpack_from('<H',d,2)
    def nm(o):
        if d[o:o+4]==b'\0\0\0\0': p=stb+struct.unpack_from('<I',d,o+4)[0]; return d[p:d.index(b'\0',p)].decode('latin1')
        return d[o:o+8].rstrip(b'\0').decode('latin1')
    names={}; de={}; i=0
    while i<ns:
        s=nm(st+18*i); v,sec,ty,cl,aux=struct.unpack_from('<IhHBB',d,st+18*i+8); names[i]=s
        if cl==2 and sec>0 and ty==0x20: de[s]=(sec,v)
        i+=1+aux
    def body(s):
        sec,v=de[s]; h=20+40*(sec-1); sz,rp,rr=struct.unpack_from('<III',d,h+16); nr,=struct.unpack_from('<H',d,h+32)
        nx=min([w for a,(b,w) in de.items() if b==sec and w>v] or [sz])   # several functions in one section
        L=[(q[0]-v,names[q[1]],q[2]) for q in (struct.unpack_from('<IIH',d,rr+10*j) for j in range(nr)) if v<=q[0]<nx]
        return bytearray(d[rp+v:rp+nx]),L
    return de,body
def same(b,L,A):
    r=rd(A,len(b))
    if r is None: return False
    r=bytearray(r); b=bytearray(b)
    for off,_,_ in L: b[off:off+4]=r[off:off+4]=b'\0'*4
    return b==r
def scan(f):
    out=set(); de,body=obj(f); n=0
    for s in de:
        b,L=body(s)
        for A in home.get(norm(s),()):
            if not same(b,L,A): continue
            n+=1
            for off,t,ty in L:
                if t not in de or norm(t) in home or ty not in (6,0x14): continue
                v,=struct.unpack('<i',rd(A+off,4)); v=A+off+4+v if ty==0x14 else v&0xffffffff
                if v not in at: continue
                b2,L2=body(t); out.add((s,t,'%08x'%v,'/'.join(sorted(at[v]))[:120],'bytes equal' if same(b2,L2,v) else 'BYTES DIFFER'))
    return out,n
# 2026-12-27, main: r/KIT/CALLTGT_OK.txt holds whole CALLTGT lines that main has accepted; only the exact line counts, and a line there that is not found stops too
OK={l.rstrip('\n') for l in open(R+'CALLTGT_OK.txt') if l.strip() and l[0]!='#'} if os.path.exists(R+'CALLTGT_OK.txt') else set(); seen=set(); okd=0
rows=open(RF).read().split(); new=0; old=0; nf=0; miss=[]
for a in rows:
    f=pick(ND,a,'new')
    if not os.path.exists(f): miss.append(a); continue
    N,n=scan(f); nf+=n; g=pick(HD,a,'head'); H=scan(g)[0] if os.path.exists(g) else set()
    for l in sorted(N):
        o_=l in H; line=' '.join(('CALLTGT','as at HEAD' if o_ else 'NEW',a)+l); ok_=not o_ and line in OK
        old+=o_; new+=not o_ and not ok_; okd+=ok_; seen.add(line); print(line+('   (in CALLTGT_OK.txt)' if ok_ else ''))
stale=sorted(OK-seen)
for l in stale: print('CALLTGT_OK.txt line not found:',l)
print('CALLTGT %s rows %d without object %d functions compared %d as at HEAD %d accepted %d NEW %d'%(K,len(rows),len(miss),nf,old,okd,new)); sys.exit(1 if new or miss or stale else 0)
