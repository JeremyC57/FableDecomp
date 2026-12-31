# od.py STAGE ROW : own function of the stage's text against HEAD's object as disassembly (own helper)
import sys,re,subprocess,glob,os,difflib
S='${SCRATCH:?}/'; W=S+'wt_coord/'; st,a=sys.argv[1:3]; ps=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if kv.get('Address','').lower()==a: break
fl=kv.get('CompilerFlags','').split(); V=S+'tmp1/od13'; os.makedirs(V,exist_ok=True)
subprocess.run(['rm','-rf',V+'/inc']); subprocess.run(['cp','-r',W+'rebuild/include',V+'/inc']); subprocess.run('cp -r %s/rebuild/include/. %s/inc/'%(st,V),shell=True)
def go(src,o,inc):
    if not os.path.exists(src): return []
    r=subprocess.run(['nice','-n','19','python3','-I',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',src,o]+[f for f in fl if f not in('/O2','/Oy','/W3')]+inc,capture_output=True,text=True,env=dict(os.environ,FABLE_ROOT=W,W=W))
    if not os.path.exists(o): print(r.stdout[-800:],r.stderr[-800:])
    t=subprocess.run(['objdump','-dr','-Mintel','--no-show-raw-insn',o],capture_output=True,text=True).stdout; return re.split(r'\n(?=[0-9a-f]{8} <)',t)
os.chdir(W); n=os.path.abspath(sys.argv[0]); base=S+'lanes/CB2/names14/'
for f in(V+'/n.obj',V+'/h.obj'):
    if os.path.exists(f): os.remove(f)
p='rebuild/src/compiled/'+kv['Source']; A=go(p,V+'/h.obj',[]); B=go(base+st+'/'+p,V+'/n.obj',['-I'+V+'/inc'])
k=sys.argv[3]
g=lambda X:[re.sub(r'<.*>|^\s+[0-9a-f]+:\s*','',l).strip() for b in X if k in b.split('\n')[0] for l in b.split('\n')[1:]]
print('\n'.join(difflib.unified_diff(g(A),g(B),lineterm='',n=3)))
