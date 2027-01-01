"""own.py DIR [ADDR=SYM ..] [-v]: every function of the objects of DIR that has a home (self_symbols, the row's own file name for its leaf, or ADDR=SYM): bytes outside relocations and the target of every relocation by name.
Prints strong functions always, copies only when something is off."""
import os,sys,struct,re
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
E=open(os.environ.get('FABLE_EXE') or next(p for p in (S+'/Fable.exe',S+'/wine/Fable.exe') if os.path.exists(p)),'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(n)]
def rd(va,n):
    r=va-0x400000
    for vs,v,rs,rp in SEC:
        if v<=r<v+rs: return E[rp+r-v:rp+r-v+n]
T={}; HOME={}
for f in ('self_symbols','reloc_bindings'):
    for l in open(S+'/wt_ed2/rebuild/oracles/%s.tsv'%f,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1:
            a,s=(q[0],q[1]) if f=='self_symbols' else (q[1],q[0]); T.setdefault(s,set()).add(a.lower().replace('0x','').zfill(8))
            if f=='self_symbols' and (s not in HOME or q[0]<HOME[s]): HOME[s]=q[0]
for s,a in T.items():          # a symbol without a self line: its one bound address
    if s not in HOME and len(a)==1 and s[:1]=='?': HOME[s]=min(a)
v='-v' in A; 
for x in A[2:]:
    if '=' in x: a,s=x.split('=',1); T.setdefault(s,set()).add(a); HOME[s]=a
D=A[1]; rows=open(D+'/rows').read().split(); nb={}
import glob
LEAF={}   # virtual functions that no table names: the row's own Leaf line
for a in rows:
    for q in glob.glob(D+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[:1] or glob.glob(S+'/lanes/ED2/snap/rebuild/src/compiled/*/*/*_%s.cpp'%a)[:1]:
        m=re.search(r'^// Leaf: (\S+)',open(q,encoding='latin1').read(),re.M)
        if m: LEAF[a]=m[1]
LEAFH={s:a for a,s in LEAF.items()}
for a in rows:
    p=D+'/on/obj/%s.obj'%a
    if not os.path.exists(p): print(a,'NO OBJECT'); continue
    F=funcs(p); st=[k for k in F if F[k][0]==1]
    for k,(sel,b,R) in F.items():
        ad=HOME.get(k) or (a if sel==1 and (len(st)==1 or k==LEAF.get(a)) else LEAFH.get(k) if sel==1 else None)
        if not ad:
            if sel==1: print(a,'STRONG without home',len(b),k[:140])
            continue
        r=rd(int(ad,16),len(b)); m=set(); bad=[]
        for o,name in R:
            m|=set(range(o,o+4)); w=struct.unpack_from('<I',r,o)[0]; rel='%08x'%((int(ad,16)+o+4+w)&0xffffffff); ab='%08x'%w; t=T.get(name,set()); add=struct.unpack_from('<I',b,o)[0]; ab2='%08x'%((w-add)&0xffffffff)
            if rel not in t and ab not in t and ab2 not in t and not name.startswith(('$','__real@','??_C@')): bad.append('%x %s retail %s/%s'%(o,name[:90],rel,ab))
        df=[i for i in range(len(b)) if i not in m and b[i]!=r[i]]
        if sel==1 or df or bad or v:
            used=sum(any(x==k for _,x in t[2]) for t in F.values())
            print(a,'strong' if sel==1 else 'copy  ','used%d'%used,len(b),ad,'EQUAL' if not df else 'DIFFERS at %x'%df[0],'targets ok' if not bad else 'TARGETS '+' ; '.join(bad),k)
