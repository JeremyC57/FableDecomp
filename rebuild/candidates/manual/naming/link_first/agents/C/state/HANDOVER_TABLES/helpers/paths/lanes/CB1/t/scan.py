# scan.py ROW... : each changed row (or given): HEAD v new object: grade of the leaf (relocs v retail), and pk_all copies gained/changed. -j n
from lib import *
from concurrent.futures import ThreadPoolExecutor
O=L+'/obj'; os.makedirs(O,exist_ok=True)
sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
CO=LT+'/coordinator'
def headtree():
    H=L+'/headtree'
    if not os.path.isdir(H): subprocess.run(['git','-C',W,'worktree','add','--detach',H,'HEAD'],check=True,capture_output=True)
    subprocess.run(['git','-C',H,'checkout','-q','--detach',subprocess.run(['git','-C',W,'rev-parse','HEAD'],capture_output=True,text=True).stdout.strip()],check=True)
    return H
def leafnew(a):
    t=open(W+'/'+src(a),errors='replace').read(); m=re.search(r'^// Leaf:[ \t]*(\S+)',t,re.M); return m[1] if m else ''
def ccx(root,a,o):
    e=dict(os.environ,FABLE_ROOT=root,FABLE_REPO=root,W=root); fl=[f for f in flags(a).split() if f not in('/O2','/Oy','/W3','none','(none)')]
    r=subprocess.run(['python3','-I',root+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',root+'/'+src(a),o]+fl,capture_output=True,text=True,cwd=root,env=e); return r.returncode==0,(r.stdout+r.stderr)
def pk(o,a,leaf):
    r=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',o,a,'--leaf='+leaf,'--tsv','--nohome='+W+'/rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=W)
    return [l.split('\t') for l in r.stdout.split('\n') if l],r.stderr
def one(a):
    out=[]; hs=(pairs(a) or ('','',[]))[1]; nl=leafnew(a)
    if not nl.startswith('?') or nl.count('@')<2: nl=hs
    ho=O+'/%s.head.obj'%a; no=O+'/%s.new.obj'%a
    if SWAP:   # one tree: HEAD's text stands at the row's path while its object is made
        q=W+'/'+src(a); cur=open(q,'rb').read(); open(q,'wb').write(subprocess.run(['git','-C',W,'show','HEAD:'+src(a)],capture_output=True).stdout)
        try: k,m=ccx(W,a,ho)
        finally: open(q,'wb').write(cur)
    else: k,m=ccx(H,a,ho)
    if not k: return a,['HEAD_CC '+m[-300:]]
    k,m=ccx(W,a,no)
    if not k: return a,['CC '+m[-900:]]
    hp,_=pk(ho,a,hs); np,er=pk(no,a,nl)
    lf=[x for x in np if x[0].startswith('# leaf')]
    f=lambda P:{(x[-1]):x for x in P if not x[0].startswith('#') and len(x)>8}
    h,n=f(hp),f(np)
    out.append('leaf %s'%(' '.join(lf[0]) if lf else 'NONE '+er[-200:]))
    for s,x in n.items():
        bad=x[0].startswith('NEQ') or x[0] in('NOHOME_NEQ',)
        nowh=x[0]=='NOADDR' and x[4]=='pickany' and x[8]=='y'
        if bad or nowh:
            o=h.get(s); st='SAME_AT_HEAD' if o and o[0]==x[0] else 'GAINED'
            out.append('  %s %s %s size %s leafref %s reach %s %s'%(st,x[0],x[2],x[5],x[7],x[8],s[:150]))
    return a,out
if __name__=='__main__':
    SWAP='--swap' in sys.argv; H=W if SWAP else headtree(); rows=[x for x in sys.argv[1:] if re.fullmatch('[0-9a-f]{8}',x)]
    if not rows: rows=[re.search(r'_([0-9a-f]{8})\.cpp',l)[1] for l in subprocess.run(['git','-C',W,'status','--porcelain','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') if l]
    with ThreadPoolExecutor(2) as ex:
        for a,o in ex.map(one,sorted(rows)): print(a); [print('   ',x) for x in o]; sys.stdout.flush()
