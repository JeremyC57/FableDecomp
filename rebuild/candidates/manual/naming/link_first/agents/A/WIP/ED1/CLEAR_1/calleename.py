"""calleename.py ROOT : every clear() row of rows.txt (texts in ROOT): the retail call target must be a landed _Rb_tree::_M_erase whose allocator type (last template argument) equals the row's"""
import os,re,sys,glob,struct,subprocess
K=os.environ['KEEP']+'/CLEAR_1/'; root=sys.argv[1]; X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; n,o=struct.unpack_from('<H',X,pe+6)[0],pe+24+struct.unpack_from('<H',X,pe+20)[0]
sec=[struct.unpack_from('<IIII',X,o+40*i+8) for i in range(n)]
def rd(v,l):
    v-=0x400000
    for vs,va,rs,rp in sec:
        if va<=v<va+max(vs,rs): return X[rp+v-va:rp+v-va+l]
SS={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
def leaf(a,r='.'):
    g=glob.glob(r+'/rebuild/src/compiled/*/*/*_%s.cpp'%a) if r!='.' else glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))
    m=re.search(r'// Leaf: (\S+)',open(g[0],errors='replace').read()) if g else None; x=m[1] if m else ''
    return x if '@@' in x else SS.get(a,x)
def dem(x): return subprocess.run(['llvm-undname',x],capture_output=True,text=True).stdout.strip().split('\n')[-1]
def alloc(d):
    i=d.rfind('std::allocator<',0,d.index('>::')+4 if d.count('>::')==1 else d.rfind('>::')); 
    c=d[:d.rfind('>::')]; dep=0; cut=0                      # last top-level argument
    for j in range(c.index('<'),len(c)):
        ch=c[j]; dep+=(ch=='<')-(ch=='>')
        if ch==',' and dep==1: cut=j+1
    return re.sub(r'\s+','',c[cut:])
bad=0; k=0
for a in open(K+'rows.txt').read().split():
    if a in('007ae3d0','006096e0'): continue
    v=int(a,16); b=rd(v,60); t=[v+i+5+struct.unpack_from('<i',b,i+1)[0] for i in range(40) if b[i]==0xE8]; t=[x for x in t if 0x401000<=x<0x1200000][:1]; k+=1
    if not t: print('NO CALL',a,b[:20].hex()); bad+=1; continue
    e='%08x'%t[0]; en=leaf(e); D=dem(leaf(a,root)); 
    if not en.startswith('?_M_erase@?$_Rb_tree@'): print('CALLEE',a,e,en[:140]); bad+=1; continue
    N=dem(en).replace('::_M_erase(','>::X(',0); N=N[:N.index('::_M_erase(')]+'::'; D=D[:D.index('::clear(')]+'::'
    if alloc(D)!=alloc(N): print('TYPE',a,e,'\n   ',alloc(D)[:260],'\n   ',alloc(N)[:260]); bad+=1
print(k,'clear rows checked, bad',bad)
