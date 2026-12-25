"""inl.py CTOR_ADDR.. : every store in .text of the class tables that the constructor stores, with the object both PDBs give for the function around it"""
import struct,os,glob,bisect,re,sys
S=os.environ['S'];d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
vs,va,rs,ro=struct.unpack_from('<IIII',d,o+8); T=d[ro:ro+rs]; base=0x400000+va
fs={}
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if m: fs[int(m[1],16)]=f
A=sorted(fs); sym={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
def name(f):
    s=sym.get('%08x'%f)
    if not s:
        m=re.search(r'Leaf: (\S+)',open(fs[f],errors='replace').read()); s=m[1] if m else '?'
    return s
objs={}
for t in('egor','fablewin'):
    for l in open('ghidra_out/%s_obj_functions.tsv'%t,errors='replace'):
        p=l.rstrip('\n').split('\t')
        if len(p)>6: objs.setdefault(p[6],set()).add(t[0]+':'+p[0].split('\\')[-1])
for x in sys.argv[1:]:
    c=int(x,16); b=T[c-base:c-base+0x120]; e=b.find(b'\xcc\xcc'); b=b[:e if e>0 else 0x120]
    print('==',x,name(c)[:120],sorted(objs.get(name(c),[])))
    tabs=[struct.unpack_from('<I',b,m.start()+2)[0] for m in re.finditer(rb'\xc7[\x06\x07\x03]',b,re.S) if m.start()+6<=len(b)]
    for t in [t for t in tabs if 0x1220000<=t<0x1380000]:
        k=struct.pack('<I',t); i=T.find(k); print(' table %x'%t)
        while i>=0:
            a=base+i; f=A[bisect.bisect_right(A,a)-1]; s=name(f); print('  %08x in %08x %s %s'%(a,f,s[:85],sorted(objs.get(s,[])))); i=T.find(k,i+1)
