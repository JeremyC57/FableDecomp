"""tabcheck.py KIT ROW.. : compiles kit rows (stage over HEAD) and compares EVERY slot of every class table in the object with Fable.exe.
own reading of the object; no gate tool is used. names -> address: kit SELF_SYMBOLS over HEAD self_symbols + reloc_bindings"""
import os,sys,struct,subprocess,re,glob
S=os.environ['S']; W=S+'/wt_coord'; K=W+'/rebuild/candidates/manual/naming/link_first/agents/C/kits/'+sys.argv[1]
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]
def rd(v,l=4):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs: return d[rp+v-va-0x400000:][:l]
    return b''
def names(f,m,over):
    for l in open(f,errors='replace'):
        p=l.rstrip('\n').split('\t')
        if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[0].lower()) and not any(x.startswith('Unwind@') for x in p[2:]):   # an unwind row carries its parent's name, it is no home (2026-12-26)
            m.setdefault(p[1],set()).add(int(p[0],16))
home={}; names(K+'/SELF_SYMBOLS.tsv',home,1); kitrows={x for v in home.values() for x in v}
h2={}; names(W+'/rebuild/oracles/self_symbols.tsv',h2,1)
for k,v in h2.items():
    v=v-kitrows
    if v: home.setdefault(k,set()).update(v)
bind={}; BB={}
for f in (W+'/rebuild/oracles/reloc_bindings.tsv',K+'/stage/rebuild/oracles/reloc_bindings.tsv'):
    if os.path.exists(f):
        for l in open(f,errors='replace'):
            p=l.rstrip('\n').split('\t')
            if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[1].lower()): bind[p[0]]=int(p[1],16); BB.setdefault(p[0],set()).add(int(p[1],16))
for l in open(K+'/VT_ACCEPT.tsv'):
    for m in re.finditer(r'(\?\?_7\S+?@@6B@) 0x([0-9A-F]{8})',l): bind.setdefault(m[1],int(m[2],16))
if os.path.exists(K+'/TABLE_CHANGES.tsv'):   # (2026-12-26) the kit's own new table addresses, for a table name without another binding
    for l in open(K+'/TABLE_CHANGES.tsv',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if q[0]=='add' and q[1].startswith('??_7'): bind.setdefault(q[1],int(q[2],16)); BB.setdefault(q[1],set()).add(int(q[2],16))
for x in os.environ.get('TAB','').split(): bind[x.split('=')[0]]=int(x.split('=')[1],16)
# (2026-12-24) a table name without a binding: the class records of Fable.exe (RTTI manifest) give the address when the class has exactly one table
RT={}
for l in open(W+'/rebuild/manifest/rtti-vtables-full.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>5 and p[5].startswith('.?A') and re.fullmatch('0[01][0-9a-f]{6}',p[1]): RT.setdefault('??_7'+p[5][4:]+'6B@',set()).add(int(p[1],16))
for k,v in RT.items():
    if len(v)==1: bind.setdefault(k,next(iter(v)))
def leaf(a,w):
    for f in glob.glob(W+'/rebuild/src/compiled/%s/%s/*_%08x*.cpp'%(('%08x'%a)[:2],('%08x'%a)[2:4],a)):
        m=re.search(r'Leaf: (\S+)',open(f,errors='replace').read())
        if m and norm(m[1])==norm(w): return True   # a slot names ??_E, the landed row ??_G
    return False
norm=lambda x:x.replace('??_E','??_G',1) if x.startswith('??_E') else x
cl=S+'/wine/vc71rtm/bin/cl.exe'; tot=bad=0
for r in sys.argv[2:]:
    src=(glob.glob(K+'/stage/rebuild/src/compiled/*/*/*%s.cpp'%r)+glob.glob(W+'/rebuild/src/compiled/*/*/*%s.cpp'%r))[0]
    obj=S+'/oc/%s.obj'%r
    if os.path.exists(obj): os.remove(obj)
    fl=os.environ.get('FL','/O2 /Oy /W3 /EHsc').split()
    t=S+'/oc/tree'
    for k in range(4):
        with open(obj+'.log','w') as lf:
            q=subprocess.Popen(['wine',cl,'/nologo','/c',*fl,'/I','Z:'+t+'/include','/I','Z:'+S+'/wine/vc71/include','/FoZ:'+obj,'Z:'+t+'/'+src.split('/rebuild/')[-1]],stdout=lf,stderr=lf,stdin=subprocess.DEVNULL,start_new_session=True)
            try: q.wait(12); break
            except subprocess.TimeoutExpired: os.killpg(q.pid,9); q.wait()
    p=open(obj+'.log',errors='replace').read()
    if not os.path.exists(obj): print(r,'NO OBJECT',p[-600:]); bad+=1; continue
    b=open(obj,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,nsy=struct.unpack_from('<II',b,8); st=sp+18*nsy
    def nm(i):
        q=b[sp+18*i:sp+18*i+8]
        if q[:4]==b'\0\0\0\0': x=st+struct.unpack('<I',q[4:])[0]; return b[x:b.index(b'\0',x)].decode()
        return q.rstrip(b'\0').decode()
    i=0
    while i<nsy:
        name=nm(i); val,sec,ty,sc,aux=struct.unpack_from('<IhHBB',b,sp+18*i+8)
        if name.startswith('??_7') and sec>0:
            hd=20+40*(sec-1); size,raw,rel=struct.unpack_from('<III',b,hd+16); nr=struct.unpack_from('<H',b,hd+32)[0]
            R={struct.unpack_from('<I',b,rel+10*j)[0]:struct.unpack_from('<I',b,rel+10*j+4)[0] for j in range(nr)}
            A=bind.get(name)
            if A is None: print(r,name[:90],'NO TABLE ADDRESS'); bad+=1
            else:
                okc=0; B=[]
                for s in range((size-val)//4):
                    w=nm(R[val+4*s]) if val+4*s in R else None; got=struct.unpack('<I',rd(A+4*s))[0]
                    a=home.get(norm(w)) if w else None
                    if a is None: a=home.get(w) if w else None
                    tot+=1
                    if (a and got in a) or (a is None and w and (got in BB.get(w,()) or leaf(got,w))) or (w=='__purecall' and got==0xbfea08) : okc+=1
                    else: B.append((s,w and w[:110],hex(got),a and [hex(x) for x in a]))
                print(r,name[:95],hex(A),'slots',(size-val)//4,'right',okc)
                for x in B: print('    ',*x); bad+=1
        i+=1+aux
print('slots',tot,'not right',bad)
