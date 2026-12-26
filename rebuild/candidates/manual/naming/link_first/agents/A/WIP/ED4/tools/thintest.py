"""thintest.py CAND [MAXPARENTS] : CAND lines = row symbol parent.. ; compiles each parent (its catalogue flags, cached in $L/thin) and compares the parent's copy of the symbol with Fable.exe at the row:
bytes, and every named target by address (self_symbols, reloc_bindings; float/data included). Prints OK / BAD per pair; writes CAND.ok (row symbol parent) with the first OK parent. The row's flags must be the parent's."""
import sys,os,struct,subprocess,collections
W=os.environ['W']; L=os.environ['L']; K=os.environ['KEEP']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); sys.path.insert(0,K); from objeq_rename import coff; from gdt import rd
os.chdir(W); os.makedirs(L+'/thin',exist_ok=True); mx=int(sys.argv[2]) if len(sys.argv)>2 else 3
F={x.rsplit('_',1)[1][:8]:x for x in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if x.endswith('.cpp')}
A=collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    for s in q[1:2]+q[3:4]:
        if s: A[s].add(q[0])
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.split('\t'); A[q[0]].add(q[1])
for l in subprocess.run(['grep','-roE','--include=*.cpp','^// Leaf: [?_@][^ ]+','rebuild/src/compiled'],capture_output=True,text=True,errors='replace').stdout.splitlines():
    f_,s_=l.split(':// Leaf: ',1); A[s_.strip()].add(f_[:-4].rsplit('_',1)[1])
fl=lambda a: subprocess.run(['python3',K+'/fl.py',a],capture_output=True,text=True).stdout.strip()
def obj(p):
    o=L+'/thin/%s.obj'%p; s=F[p]
    if not os.path.exists(o) or os.path.getmtime(o)<os.path.getmtime(s): subprocess.run(['timeout','90','nice','-n','10','python3','-I',W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',s,o]+fl(p).split(),capture_output=True)
    return o
def chk(o,sym,a):
    if not os.path.exists(o): return 'no object'
    D=open(o,'rb').read(); S,y=coff(o); v=[x for x in y.values() if x['name']==sym and x['sec']>0]
    if not v: return 'not defined'
    k=v[0]['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16); val=v[0].get('val',v[0].get('value',0)) or 0; b=D[pr+val:pr+sz]; r=rd(int(a,16),len(b)); R=[(ra-val,y[i]['name'],t) for ra,i,t in S[k]['rel']]
    m={x for ra,_,_ in R for x in range(ra,ra+4)}; d=[i for i in range(len(b)) if i not in m and b[i:i+1]!=r[i:i+1]]
    if d: return 'differs +%x of %d'%(d[0],len(b))
    bad=[]
    for ra,n,t in R:
        x=struct.unpack_from('<i',r,ra)[0]; ad=struct.unpack_from('<i',b,ra)[0]; c=(int(a,16)+ra+4+x if t==20 else x-ad)&0xffffffff
        if n==sym: ok=c==int(a,16)
        else: ok='%08x'%c in A.get(n,())
        if not ok and not n.startswith(('__real','$')): bad.append('%s wants %08x has %s'%(n[:90],c,' '.join(sorted(A.get(n,())))[:40] or '-'))
    return 'OK %d'%len(b) if not bad else 'NAMES '+'; '.join(bad)
if __name__=='__main__':
    out=open(sys.argv[1]+'.ok','w'); n=0
    for l in open(sys.argv[1]):
        a,s,*P=l.split(); got=0
        for p in P[:mx]:
            w=chk(obj(p),s,a); f='' if fl(a)==fl(p) else ' FLAGS row %s parent %s'%(fl(a),fl(p)); print(a,p,w+f,s[:70],flush=True)
            if w.startswith('OK') and not f: out.write('%s %s %s\n'%(a,s,p)); got=1; n+=1
            if got and 'ALL' not in os.environ: break
    print('ok',n)
