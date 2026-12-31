"""outcopies.py KIT ROWS NEWOBJ HEADOBJ OUTDIR [run] : outside copies of the homes that a kit makes pick-any, ALL definers, no limit (main, 30 Dec, from C_ONE_15: 40 read of a name missed 12 of 90).
Names: the own name (first Leaf line of NEWOBJ/../src) of each row whose section is pick-any in the new object and that was ordinary, or had another name, at HEAD (section selection of HEAD's object under HEAD's name).
Definers: every `D` entry of the symbol cache of orphan_check.py (one per landed row and text, $S/orphan_cache and names1/orph/cache), plus every row whose file includes the file of a definer. Rows without an entry are counted.
With `run`: each definer outside the kit is compiled at HEAD and its copy compared with Fable.exe at the home, bytes and every target. Prints SAME counts, DIFF and OTHER lines; ends "OUTCOPIES .. differ N"; exit 1 when N > 0 or a definer could not be read."""
import os,re,sys,glob,struct,collections,subprocess,json
K,RF,NO,HO,OUT=sys.argv[1:6]; S=os.environ['S'].rstrip('/')+'/'; W=os.environ['W'].rstrip('/')+'/'; os.makedirs(OUT,exist_ok=True)
L=S+'lanes/CB1'; os.environ['L']=L; os.environ.setdefault('CENSUS_CACHE',S+'census/cache'); sys.path.insert(0,L+'/t'); import cmpx; from lib import rd,bind,selfs
rows=open(RF).read().split(); kit=set(rows)
def sel(o,name):
    """selection of the section that holds name: 1 ordinary COMDAT, 2 pick-any, 0 plain section, None not defined"""
    d=open(o,'rb').read(); ns,_,sp,n=struct.unpack_from('<HIII',d,2); st=sp+18*n; J=0; SL={}; r=None
    while J<n:
        q=d[sp+18*J:sp+18*J+18]; nm=(d[st+struct.unpack_from('<I',q,4)[0]:].split(b'\0',1)[0] if q[:4]==b'\0'*4 else q[:8].rstrip(b'\0')).decode('latin1'); v,s,ty,c,x=struct.unpack_from('<IhHBB',q,8)
        if c==3 and x==1 and v==0 and s>0: SL.setdefault(s,d[sp+18*J+32])
        if nm==name and s>0 and c==2: r=s
        J+=1+x
    return None if r is None else SL.get(r,0)
own=selfs(); homes={}
for a in rows:
    m=re.search(r'^// Leaf: *(\S+)',open(NO+'/../src/%s.cpp'%a,encoding='latin1').read(6000),re.M)
    if not m: continue
    n=m[1]; s=sel(NO+'/%s.obj'%a,n)
    if s!=2: continue
    o=own.get(a,'');   # a home without a line in HEAD's self_symbols.tsv counts as new: gate step 6b reads the copies of every SELF_SYMBOLS line that HEAD lacks
    h=sel(HO+'/%s.obj'%a,o) if o else None
    if o!=n or h!=2: homes[n]=a
print('homes pick-any now, with a new name or ordinary at HEAD:',len(homes))
D=collections.defaultdict(set); have=set()
for d in (S+'orphan_cache',S+'swarm/names1/orph/cache'):
    if not os.path.isdir(d): continue
    for f in os.listdir(d):
        have.add(f[:8])
        try: t=open(d+'/'+f,encoding='latin1').read()
        except OSError: continue
        if not any(n in t for n in homes): continue
        for l in t.split('\n'):
            if l[:2]=='D\t' and l[2:] in homes: D[l[2:]].add(f[:8])
src={re.search(r'_([0-9a-f]{8})\.cpp$',f)[1]:f for f in glob.glob(W+'rebuild/src/compiled/*/*/*.cpp') if re.search(r'_([0-9a-f]{8})\.cpp$',f)}
inc=collections.defaultdict(set)
for a,f in src.items():
    for x in re.findall(r'^\s*#\s*include\s*"[^"]*_([0-9a-f]{8})\.cpp"',open(f,encoding='latin1').read(),re.M): inc[x].add(a)
par={a:p for p,v in inc.items() for a in v}; none=[a for a in src if a not in have and par.get(a) not in have]
for n in D:
    q=list(D[n])
    while q:
        for b in inc.get(q.pop(),()):
            if b not in D[n]: D[n].add(b); q.append(b)
pairs=sorted((n,a) for n in D for a in D[n] if a not in kit and a in src); R=sorted({a for _,a in pairs}); open(OUT+'/rows','w').write('\n'.join(R)+'\n')
print('landed rows',len(src),'without a symbol list (own or of their unit)',len(none),none[:5],'| pairs to read',len(pairs),'in',len(R),'rows')
bad0=[]
if len(sys.argv)<7: sys.exit()
if none:   # no symbol list: compile them all, their names are read from the object
    open(OUT+'/none','w').write('\n'.join(none)+'\n'); subprocess.run([sys.executable,'-B','sample.py',OUT+'/none',W.rstrip('/'),OUT],capture_output=True,text=True); k=0
    for a in none:
        o=OUT+'/obj/%s.obj'%a
        if not os.path.exists(o): bad0.append(a); continue
        d=open(o,'rb').read()
        for n in homes:
            if n.encode() in d and sel(o,n) is not None and a not in kit: pairs.append((n,a)); k+=1
    print('rows without a list, compiled',len(none)-len(bad0),'no object',bad0[:5],'pairs more',k)
if R: print(subprocess.run([sys.executable,'-B','sample.py',OUT+'/rows',W.rstrip('/'),OUT],capture_output=True,text=True).stdout[-300:])
t,_=bind(); own2=collections.defaultdict(set)
for a,n in own.items(): own2[n].add(a)
for n,a in homes.items(): own2[n].add(a)
KI=S+'swarm/names1/p11/in/%s/'%K
if not os.path.isdir(KI): KI=S+'swarm/names1/in/%s/'%K
for f,i,j in (('KIT.tsv',5,0),('HAND.tsv',2,3)):   # the kit's own table lines
    if os.path.exists(KI+f):
        for l in open(KI+f,encoding='latin1'):
            q=l.rstrip('\n').split('\t')
            if len(q)>max(i,j) and re.fullmatch('[0-9a-f]{8}',q[j]): own2[q[i]].add(q[j])
c=collections.Counter(); bad=len(bad0)
NEWO=os.environ.get('OUTNEW','')   # objects of outside rows whose file includes a text of the kit, compiled with the kit's texts (out11.sh)
for n,a in pairs:
    o=OUT+'/obj/%s.obj'%a; h=homes[n]
    if NEWO and os.path.exists(NEWO+'/%s.obj'%a): o=NEWO+'/%s.obj'%a
    if not os.path.exists(o): print('NO OBJECT',a); bad+=1; continue
    x=cmpx.sec(o,n)
    if not x: c['not in the object at HEAD (an older text had it)']+=1; continue
    r=cmpx.cmpr(h,o,n); b,Rl=x; w=''
    if r[0]!='EQUAL': w='bytes %s, copy %d bytes'%(r[0],r[1])
    else:
        for off,s in Rl:
            if s.startswith(('$L','__real@','??_C@','__ehhandler$')): continue
            e=struct.unpack('<I',rd(int(h,16)+off,4))[0]; H=set(t.get(s,()))|own2.get(s,set())
            if not H: w='target without an address: '+s[:90]; break
            if not {'%08x'%((e+int(h,16)+off+4)&0xffffffff),'%08x'%((e-struct.unpack_from('<I',b,off)[0])&0xffffffff)}&H: w='target +%x %s'%(off,s[:90]); break
    if not w:   # the same address under another name: gate step 6b compares the names too
        hn=cmpx.sec(NO+'/%s.obj'%h,n); z=[(x_[1],y_[1]) for x_,y_ in zip(Rl,hn[1]) if x_[1]!=y_[1] and not x_[1].startswith(('$L','__ehhandler$'))] if hn and len(hn[1])==len(Rl) else [('other relocations','')]
        if z: w='same address, other name than the home: %s / %s'%(z[0][0][:90],z[0][1][:90])
    k=sel(o,n); used=any(y in(n,n.replace('??_G','??_E',1)) for s_ in __import__('neqx').read(o)[0].values() if not s_[0].startswith('.debug') for _,y,_ in s_[2])
    if not w and k==2: c['same as Fable.exe, pick-any']+=1; continue
    ref=open(o,'rb').read(); bad+=1; print('DIFF' if w else 'ORDINARY','home',h,'copy in',a,n[:140],'selection',k,'USED' if used else 'unused',w)
print('OUTCOPIES',K,dict(c),'differ',bad); sys.exit(1 if bad else 0)
