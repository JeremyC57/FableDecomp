# stores.py ADDR.. : constructors: class table each stores, every place in Fable.exe that stores the table and every call of the constructor, with the landed function around the place and the object both PDBs give for it
import sys,os,struct,re,bisect,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2/'; x=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',x,60)[0]; k=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]; SS=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(k)]
va,rp,rs=[(0x400000+v,p,r) for vs,v,r,p in SS][0]; T=x[rp:rp+rs]
sf={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); sf[q[0]]=q[1]
src={}
for l in open(L+'r/files.txt'):
    m=re.search(r'/([^/]*)_([0-9a-f]{8})\.cpp',l)
    if m: src[int(m[2],16)]=m[1]
st=sorted(src); G=L+'tt/act2/vt/ghidra_out/'; ob={}
for n,f in (('E','egor_obj_functions.tsv'),('W','fablewin_obj_functions.tsv')):
    for l in open(G+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>6: ob.setdefault(q[-1],{}).setdefault(n,re.sub(r'.*[\\/]','',q[0]).replace('.obj',''))
CLS={int(l.split('\t')[1],16):l.split('\t')[0] for l in open(L+'tt/rttivt.tsv').read().splitlines()[1:]}
def leaf(a):
    n=sf.get('%08x'%a)
    if not n:
        import glob
        g=[l for l in open(L+'r/files.txt') if l.rstrip().endswith('%08x.cpp'%a)]
        m=re.search(r'^// Leaf:\s*(\S+)',open(g[0].strip(),encoding='latin-1').read(),re.M) if g else None; n=m[1] if m else ''
    return n
def around(p):
    i=bisect.bisect_right(st,p)-1; a=st[i]; n=leaf(a); d=ob.get(n,{}); return '%08x %s [%s]'%(a,(n or src[a])[:80],','.join('%s:%s'%z for z in d.items()) or '-')
for A in sys.argv[1:]:
    a=int(A,16); e=st[bisect.bisect_right(st,a)]; b=T[a-va:min(e,a+400)-va]; v=None; own=re.match(r'\?\?0(\w+)@',leaf(a) or ''); own=own[1] if own else ''; c2=[t for t in sorted(CLS) if CLS[t]==own and struct.pack('<I',t) in b]
    for m in re.finditer(rb'\xc7[\x00-\x07\x40-\x47\x80-\x87]',b):
        for d in (2,3,6):
            t=struct.unpack_from('<I',b,m.start()+d)[0]
            if 0x1230000<t<0x12e0000 and t%4==0: v=t; break
        if v and 0: break
    if c2: v=c2[0]
    # the last table stored within the first 'ret' is the class's own
    n=leaf(a); print('==',A,n[:140],'table %08x'%(v or 0),'in its PDB object',ob.get(n)); R=collections.OrderedDict()
    if v:
        pat=struct.pack('<I',v); i=T.find(pat)
        while i>=0: R.setdefault(around(va+i),[]).append('%08x'%(va+i)); i=T.find(pat,i+1)
        for f,ps in R.items(): print('   store',f,' '.join(ps[:4]))
    i=T.find(b'\xe8'); 
    while i>=0:
        if i+5<=len(T) and va+i+5+struct.unpack_from('<i',T,i+1)[0]==a: print('   call ',around(va+i),'%08x'%(va+i))
        i=T.find(b'\xe8',i+1)
