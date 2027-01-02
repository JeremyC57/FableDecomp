"""doubles.py : which functions have strong bodies in more than one of the 51 files at the landed head, and whether each body is equal to Fable.exe at the function's own address. Run: . e.sh; PYTHONPATH=$KEEP python3 doubles.py"""
import os,re,sys,subprocess,collections; W=os.environ['W'].rstrip('/')+'/'; L=os.environ['L']; sys.argv=['x','x','x']; import copies7 as Z7; from lib7 import funcs
O='origin/FullDecomp'; D=L+'/kit_C_TRADE_1/db/'; os.makedirs(D,exist_ok=True); git=lambda *a: subprocess.run(['git','-C',W]+list(a),capture_output=True,text=True).stdout
ALL={p[-12:-4]:p for p in git('ls-tree','-r','--name-only',O,'rebuild/src/compiled').split() if p.endswith('.cpp')}; R=open(L+'/kit_C_TRADE_1/rows').read().split(); home={}; B=collections.defaultdict(list)
for l in git('show',O+':rebuild/oracles/self_symbols.tsv').splitlines():
    q=l.split('\t')
    if q[0] in R: home[q[1]]=q[0]
assert not git('status','--porcelain','--','rebuild').strip(),'the tree must be clean: the files include each other'
for a in R:
    t=git('show',O+':'+ALL[a]); m=re.search(r'(?m)^// Leaf: (\S+)',t); m and home.setdefault(m[1],a); c=D+'t.cpp'; o=D+'t.obj'; open(c,'w').write(t); os.path.exists(o) and os.remove(o)
    subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',c,o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True)
    if not os.path.exists(o): print(a,'did not compile'); continue
    for k,v in funcs(o).items():
        if v[0]==1: B[k].append((a,v))
print('head',git('rev-parse',O)[:10],len(R),'files')
for k,l in B.items():
    if len(l)>1: print(k,'own row 0x'+home.get(k,'?').upper()); [print('   in 0x%s: %d bytes, %s'%(a.upper(),len(v[1]),'-' if k not in home else Z7.eq(v[1],v[2],int(home[k],16)) or 'equal')) for a,v in l]
