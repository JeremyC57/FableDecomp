"""slots.py [OBJDIR] : own reading of the class tables of C_CTCTAB_4 in Fable.exe (independent of vtgate2.py). Length = words that are manifest function starts, up to the first
that is not, or the next table's locator (RTTI: word before a table). With OBJDIR: every ??_7 of each object, slot by slot, through self_symbols / reloc_bindings / HAND."""
import os,sys,struct,re,glob,collections
S='SDIR'; H=S+'/wt_gen/'; I=S+'/lanes/CB3/in/C_CTCTAB_4/'
E=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
sec=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(n)]
def w(va):
    for vs,v,rs,rp in sec:
        if v+0x400000<=va<v+0x400000+rs: return struct.unpack_from('<I',E,rp+va-0x400000-v)[0]
FS=set()
for f in ('functions.tsv','boundary-starts.tsv'):
    for l in open(H+'rebuild/manifest/'+f,errors='replace'):
        q=l.split('\t')[0]
        if re.fullmatch('[0-9a-f]{8}',q): FS.add(int(q,16))
ALLT={}
rf=H+'rebuild/manifest/rtti-vtables-full.tsv'; hdr=open(rf,errors='replace').readline().rstrip().split('\t')
for l in open(rf,errors='replace'):
    q=l.rstrip('\n').split('\t'); m=[x for x in q if re.fullmatch('(0x)?[0-9a-fA-F]{8}',x)]
    if m: ALLT.setdefault(int(m[0],16),[]).append(q)
def length(t):
    k=0
    while w(t+4*k) in FS and (k==0 or t+4*k not in ALLT): k+=1
    return k
names=collections.defaultdict(set); homes=collections.defaultdict(set)
for l in open(H+'rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t')
    if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0]): names[int(q[0],16)].add(q[1]); homes[q[1]].add(int(q[0],16))
for l in open(H+'rebuild/oracles/reloc_bindings.tsv'):
    q=l.split('\t')
    if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[1]): homes[q[0]].add(int(q[1],16)); names[int(q[1],16)].add(q[0])
for f in glob.glob(H+'rebuild/src/compiled/*/*/*.cpp')+glob.glob(I+'src/*.cpp'):
    m=re.search(r'^// Leaf: *(\?\S+)',open(f,errors='replace').read(5000),re.M); a=re.search(r'([0-9a-f]{8})\.cpp$',f)
    if m and a: homes[m[1]].add(int(a[1],16)); names[int(a[1],16)].add(m[1])
new={}
for l in open(I+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)==4: homes[q[2]].add(int(q[3],16)); names[int(q[3],16)].add(q[2])
if len(sys.argv)<2:
    print('header of rtti-vtables-full:',hdr)
    T=[(int(l.split('\t')[2 if l.startswith('CTC') else 3],16),l.split('\t')[4]) for l in open(S+'/lanes/CB3/LEFT_TABLES.tsv') if l.startswith('C_CTCTAB_4')]+[(0x1265bb0,'CMessageOnMorphChanged'),(0x12398f8,'CMessageBase')]
    vl=dict((l.split('\t')[0],l) for l in open(S+'/research/VT_LENGTHS.tsv'))
    for t,nm in T: print('%08x %-60s own length %d, next word %08x, full.tsv %s %s'%(t,nm[:60],length(t),w(t+4*length(t)) or 0,[r[1:5] for r in ALLT.get(t,[])][:1],vl.get('%08x'%t,'').strip()))
    sys.exit()
def obj(f):
    b=open(f,'rb').read(); ns,_,ps,nsym,os_=struct.unpack_from('<HIIIH',b,2); st=ps+18*nsym; sy=[];i=0
    def s(x): 
        if x[:4]==b'\0\0\0\0': o=struct.unpack_from('<I',x,4)[0]; return b[st+o:b.index(b'\0',st+o)].decode('latin1')
        return x.rstrip(b'\0').decode('latin1')
    while i<nsym:
        r=b[ps+18*i:ps+18*i+18]; v,sn,ty,sc,na=struct.unpack_from('<IhHBB',r,8); sy.append((s(r[:8]),v,sn,sc,b[ps+18*i+18:ps+18*i+36] if na else b'')); sy+= [None]*na; i+=1+na
    for nm,v,sn,sc,_ in filter(None,sy):
        if nm.startswith('??_7') and sn>0:
            h=20+os_+40*(sn-1); sz,rp,rl=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]
            R={}
            for k in range(nr):
                va,si,ty=struct.unpack_from('<IIH',b,rl+10*k); a=sy[si]; tgt=a[0]
                if a[3]==105: tgt=sy[struct.unpack_from('<I',a[4],0)[0]][0]
                R[va]=(a[0],tgt)
            yield nm,[R.get(v+4*k) for k in range((sz-v)//4)]
bad=0; tot=0; ten=0
for f in sorted(glob.glob(sys.argv[1]+'/*.obj')):
    r=os.path.basename(f)[:8]
    for nm,sl in obj(f):
        cls=[x for x in homes.get(nm,()) ]
        c=[t for t in ([x for x in cls] or [int(l.split('\t')[3],16) for l in open(S+'/lanes/CB3/LEFT_TABLES.tsv') if l.split('\t')[4:5]==[nm]])]
        if len(set(c))!=1: print(r,nm,'TABLE ADDRESS',['%08x'%x for x in c],'slots',len(sl)); continue
        t=c[0]; k=length(t); ten+=1; e=[]
        for i,x in enumerate(sl):
            a=w(t+4*i); tot+=1
            if x is None: e.append('%d no reloc'%i); continue
            if a not in set(homes.get(x[0],()))|set(homes.get(x[1],())): e.append('%d %08x %s named %s'%(i,a,x[1],sorted(names[a])[:3]))
        print(r,nm,'%08x'%t,'slots',len(sl),'of',k,'OK' if not e and len(sl)==k else 'LOOK'); [print('     ',x) for x in e]; bad+=bool(e or len(sl)!=k)
print('tables',ten,'slots',tot,'to look at',bad)
