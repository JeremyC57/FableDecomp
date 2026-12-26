"""findtab.py KIT OBJDIR: the class tables of a libpk kit that no landed row and no kit line binds: NAME<tab>ADDRESS, for xtables.py. The table of class X is the one address in Fable.exe's data whose slot 4 is the home of
??_GX in the kit; more or no such address is reported on stderr. The names come from the symbol tables of the kit's row objects (OBJDIR/**/ADDR.obj)."""
import os,sys,struct,subprocess,re,glob
sys.path.insert(0,os.environ['L']+'/t'); from neqx import *
K=os.environ['KITS']+'/'+sys.argv[1]; R=set(open(K+'/rows.txt').read().split()); T=os.environ['W']+'/rebuild/oracles/'; S={}; B=set(); D=set()
for l in list(open(K+'/SELF_SYMBOLS.tsv'))+list(open(T+'self_symbols.tsv')):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: S.setdefault(q[1],q[0])
for l in open(K+'/TABLE_CHANGES.tsv'):
    q=l.split('\t'); (D if q[0]=='delete' else B).add(q[1])
for l in open(T+'reloc_bindings.tsv'):
    q=l.split('\t')
    if q[0].startswith('??_7'): B.add(q[0])
N=set()
for p in glob.glob(sys.argv[2]+'/**/*.obj',recursive=True):
    if os.path.basename(p) in {r+s for r in (os.path.basename(p)[:8],) for s in ('.obj','.new.obj')} and os.path.basename(p)[:8] in R:
        for l in subprocess.run(['llvm-nm','--defined-only',p],capture_output=True,text=True).stdout.splitlines():
            m=re.search(r'(\?\?_7\S+@@6B@)$',l)
            if m: N.add(m[1])
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; SEC=[]
for i in range(ns):
    nm,vs,va,rs,ro=struct.unpack_from('<8sIIII',E,so+40*i)
    if nm.startswith(b'.rdata') or nm.startswith(b'.data'): SEC.append((0x400000+va,ro,rs))
def find(v):
    b=struct.pack('<I',v); o=[]
    for va,ro,rs in SEC:
        i=E.find(b,ro,ro+rs)
        while i>=0:
            if (i-ro)%4==0: o.append(va+i-ro)
            i=E.find(b,i+1,ro+rs)
    return o
for n in sorted(N-B):
    g=S.get('??_G%sUAEPAXI@Z'%n[4:-len('6B@')])
    if not g and n.startswith('??_7?$PKCTRList@'):   # the abstract list base: slots 0 to 3 pure, slot 4 may have no row; slot 5 is PKCTRList<T>::MorphToArray
        m=S.get('?MorphToArray@'+n[4:-len('6B@')]+'UAEXXZ'); a=[x-20 for x in find(int(m,16))] if m else []
        rd=lambda v:next((struct.unpack_from('<I',E,ro+v-va)[0] for va,ro,rs in SEC if va<=v<va+rs),0)
        a=[x for x in a if len({rd(x+4*i) for i in range(4)})==1]
        if len(a)==1: print('%s\t%08x'%(n,a[0])); continue
        print('NOT ONE LIST BASE',n,m,['%08x'%x for x in a],file=sys.stderr); continue
    if not g: print('NO ??_G HOME',n,file=sys.stderr); continue
    a=[x-16 for x in find(int(g,16))]
    if len(a)==1: print('%s\t%08x'%(n,a[0]))
    else: print('NOT ONE TABLE',n,g,['%08x'%x for x in a],file=sys.stderr)
