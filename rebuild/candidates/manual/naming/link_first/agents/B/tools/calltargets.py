#!/usr/bin/env python3
"""calltargets.py KIT_DIR OBJ_DIR [--root CHECKOUT] [--exe Fable.exe]

For every row of KIT_DIR/rows.txt: take the row's own function in its object, read every relocation, take the address that retail
holds at that place, and compare it with the home(s) of the symbol the object names (self_symbols.tsv + NAMES.tsv, the kit's
SELF_SYMBOLS.tsv on top) and with reloc_bindings.tsv (the kit's TABLE_CHANGES.tsv on top). RELOCATION_MATCH does not judge a name without a binding; this does.
BAD = the symbol stands for another address (exit 1). BAD VALUE = a __real@ constant whose bytes differ from the ones retail holds at that
address (exit 1): the row check masks the address and never compares the value. no binding = nothing says what the name stands for: read it by hand.
stand-in = the address has a home with another self (information).
KIT_DIR/CALLTARGET_OK.tsv (address symbol reason, reviewed): a BAD line that HEAD has too and the kit does not mend; printed, not counted.
EH funclet rows (0x0120F000 and on) carry their parent's self and are left out.
OBJ_DIR: the gate's working folder (objects in lv/<xx>/<xx>/<addr>/<addr>.obj) or any folder with <addr>/**/*.obj or <addr>*.obj.
Run from a current checkout, or give --root; --exe defaults to $FABLE_EXE.
"""
import argparse,csv,glob,os,re,struct,sys
ap=argparse.ArgumentParser(); ap.add_argument('kit'); ap.add_argument('objs'); ap.add_argument('--root',default='.'); ap.add_argument('--exe',default=os.environ.get('FABLE_EXE','Fable.exe'))
A=ap.parse_args(); W=A.root.rstrip('/')+'/'; K=A.kit.rstrip('/')+'/'; kit=os.path.basename(K[:-1]); od=A.objs.rstrip('/')
selfs={}; home={}
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)   # an anonymous namespace carries a hash of the build folder: not compared
def load(p,over=False):
    for r in csv.reader(open(p,errors='replace'),delimiter='\t'):
        if len(r)<2 or r[0]=='address': continue
        a,s=r[0].lower(),NA(r[1])
        if a>='0120f000': continue   # exception funclets carry their owner's callee
        if not a or not s: continue
        if over and a in selfs: home.get(selfs[a],set()).discard(a)
        selfs[a]=s; home.setdefault(s,set()).add(a)
load(W+'rebuild/oracles/self_symbols.tsv')
for r in csv.DictReader(open(W+'rebuild/candidates/manual/naming/status/NAMES.tsv',errors='replace'),delimiter='\t'):
    a=r['address'].lower()
    if '00401000'<=a<'0120f000' and a not in selfs and r['symbol']: selfs[a]=NA(r['symbol']); home.setdefault(NA(r['symbol']),set()).add(a)
if os.path.exists(K+'SELF_SYMBOLS.tsv'): load(K+'SELF_SYMBOLS.tsv',True)
bind={}      # what the tables let a name stand for besides its home: reloc_bindings.tsv with the kit's own changes
for r in csv.DictReader(open(W+'rebuild/oracles/reloc_bindings.tsv',errors='replace'),delimiter='\t'): bind.setdefault(NA(r['symbol']),set()).add(r['target'].lower())
if os.path.exists(K+'TABLE_CHANGES.tsv'):
    for r in csv.DictReader(open(K+'TABLE_CHANGES.tsv',errors='replace'),delimiter='\t'):
        if r['action']=='add': bind.setdefault(NA(r['symbol']),set()).add(r['target'].lower())
d=open(A.exe,'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; op=struct.unpack_from('<H',d,pe+20)[0]
SE=[struct.unpack_from('<IIII',d,pe+24+op+40*i+8) for i in range(n)]
def real(nm,t):   # bytes a __real@ name stands for, and the bytes retail holds at t (zero-filled past the raw data); None = no such constant
    x=nm[7:]
    if not nm.startswith('__real@') or len(x) not in(8,16) or any(c not in '0123456789abcdef' for c in x): return None
    n=len(x)//2; r=t-0x400000
    for vs,v,rs,rp in SE:
        if v<=r and r+n<=v+max(vs,rs): return bytes.fromhex(x)[::-1],(d[rp+r-v:rp+min(r-v+n,rs)] if r-v<rs else b'').ljust(n,b'\0')
    return bytes.fromhex(x)[::-1],b''
def num(b): return repr(struct.unpack('<f' if len(b)==4 else '<d',b)[0]) if len(b) in(4,8) else 'outside the image'
def rd(va):
    r=va-0x400000
    for vs,v,rs,rp in SE:
        if v<=r<v+rs: return struct.unpack_from('<I',d,rp+r-v)[0]
def obj(p):
    b=open(p,'rb').read(); m,ns,_,ps,nsy=struct.unpack_from('<HHIII',b,0); st=ps+18*nsy; sy={}; i=0
    while i<nsy:
        e=b[ps+18*i:ps+18*i+18]; nm=e[:8]
        if nm[:4]==b'\0\0\0\0': o=st+struct.unpack('<I',nm[4:])[0]; nm=b[o:b.index(b'\0',o)]
        else: nm=nm.rstrip(b'\0')
        v,sec,ty,cl,ax=struct.unpack('<IhHBB',e[8:18]); sy[i]=(NA(nm.decode('latin1')),v,sec,cl); i+=1+ax
    return b,sy
OK={tuple(NA(x) for x in l.split('\t')[:2]) for l in open(K+'CALLTARGET_OK.tsv').read().splitlines()[1:]} if os.path.exists(K+'CALLTARGET_OK.tsv') else set()
bad=val=tot=unk=stand=nob=okd=fun=0
for a in sorted(open(K+'rows.txt').read().split()):
    a=a.lower()
    if a>='0120f000': fun+=1; continue
    os_=[p for p in glob.glob(od+'/'+a+'/**/*.obj',recursive=True)]+glob.glob(od+'/'+a+'*.obj')+glob.glob(od+'/lv/*/*/'+a+'/'+a+'.obj'); me=selfs.get(a); done=False
    for p in os_:
        b,sy=obj(p); m=[(v,sec) for nm,v,sec,cl in sy.values() if nm==me and sec>0]
        if not m and me and re.match(r'\?\?_G.*@@[G-X]\d*[A-P]*@?AEPAXI@Z$',me):   # an adjustor thunk of a deleting destructor: VC7.1 emits it as ??_E
            m=[(v,sec) for nm,v,sec,cl in sy.values() if nm=='??_E'+me[4:] and sec>0]
        if not m: continue
        v,sec=m[0]; h=20+struct.unpack_from('<H',b,16)[0]+40*(sec-1); sz,_,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]; done=True
        ends=[x[1] for x in sy.values() if x[2]==sec and x[1]>v and x[3]==2]; end=min(ends) if ends else sz
        raw=struct.unpack_from('<I',b,h+20)[0]
        for i in range(nr):
            off,si,ty=struct.unpack_from('<IIH',b,rp+10*i)
            if not v<=off<end or ty not in(6,20): continue
            va=int(a,16)+off-v; x=rd(va); add=struct.unpack_from('<I',b,raw+off)[0]; t=(x+va+4 if ty==20 else x-add)&0xffffffff; nm=sy[si][0]; ta='%08x'%t; tot+=1
            rv=real(nm,t)
            if rv and rv[0]==rv[1]: continue   # the value is right; which of two equal constants the linker kept does not matter
            if rv:
                r=(a,nm) in OK; okd+=r; val+=not r; print('BAD VALUE at HEAD, reviewed' if r else 'BAD VALUE',a,'+%x'%(off-v),nm,'=',num(rv[0]),'retail',ta,'=',num(rv[1])); continue
            ok=home.get(nm,set())|bind.get(nm,set())
            if ok and ta not in ok:
                r=(a,nm) in OK; okd+=r; bad+=not r; print('BAD at HEAD, reviewed' if r else 'BAD',a,'+%x'%(off-v),'names',nm[:90],'which is',sorted(ok)[:3],'retail',ta,'self',(selfs.get(ta) or '-')[:90])
            elif not ok and not nm.startswith(('??_C@','__real@','$','__ehhandler$')) and nm!=me: nob+=1; print('no binding',a,'+%x'%(off-v),nm[:90],'retail',ta,'self',(selfs.get(ta) or '-')[:90])
            elif ta in selfs and selfs[ta]!=nm: stand+=1; print('stand-in',a,'->',ta,nm[:70],'| home self',selfs[ta][:70])
        break
    if not done: unk+=1; print('no object / self not found',a,(me or '-')[:80])
print(f'CALLTARGETS {kit}: {tot} references, {bad} BAD, {val} BAD VALUE, {stand} stand-in, {nob} names without home or binding, {unk} rows not read, {okd} reviewed, {fun} funclet rows left out')
sys.exit(1 if bad or val else 0)
