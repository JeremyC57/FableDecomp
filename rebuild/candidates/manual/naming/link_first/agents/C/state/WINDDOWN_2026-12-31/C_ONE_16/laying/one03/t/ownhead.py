"""ownhead.py KIT OUTDIR: HEAD's object of every row of the kit (rows.txt), as the gate makes them on the clean tree: HEAD's sources, HEAD's included sources, HEAD's headers and HEAD's CompilerFlags, although the tree
$W has the kit applied. Works in $L/oh_<KIT> (removed at the end)."""
import os,sys,re,subprocess,shutil
W=os.environ['W']; L=os.environ['L']; k,out=sys.argv[1:3]; T=L+'/oh_'+k; shutil.rmtree(T,ignore_errors=True); os.makedirs(T+'/rebuild/src/compiled'); os.makedirs(out,exist_ok=True)
for p in os.listdir(W):
    if p not in ('rebuild','.git'): os.symlink(W+'/'+p,T+'/'+p)
for p in os.listdir(W+'/rebuild'):
    if p not in ('include','src','build_candidates.ps1'): os.symlink(W+'/rebuild/'+p,T+'/rebuild/'+p)
subprocess.run('git -C %s archive HEAD rebuild/include rebuild/build_candidates.ps1 | tar -x -C %s'%(W,T),shell=True,check=True)
C={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",open(T+'/rebuild/build_candidates.ps1',encoding='utf-8-sig',errors='replace').read(),re.S):
    d=dict(re.findall(r"(\w+) = '([^']*)'",b)); 
    if 'Address' in d: C[d['Address'].lower()]=d
def put(p):
    q=T+'/'+p
    if os.path.exists(q): return
    b=subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True)
    if b.returncode: return
    os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(b.stdout)
    for m in re.findall(rb'#include\s+"(?:\.\./)+(?:rebuild/)?(src/compiled/[^"]+)"',b.stdout): put('rebuild/'+m.decode())
    for m in re.findall(rb'#include\s+"(?!\.\./)([^"/]+\.cpp|\w\w/\w\w/[^"]+\.cpp)"',b.stdout): put(os.path.dirname(p)+'/'+m.decode() if b'/' not in m else 'rebuild/src/compiled/'+m.decode())
E=dict(os.environ,FABLE_ROOT=T,W=T,FABLE_REPO=T); n=0; bad=[]
for a in open(os.environ['KITS']+'/'+k+'/rows.txt').read().split():
    if a not in C: bad.append(a+' no catalog row at HEAD'); continue
    s='rebuild/src/compiled/'+C[a]['Source']; put(s); o=out+'/%s.obj'%a
    if os.path.exists(o): os.remove(o)
    subprocess.run(['python3','-I',T+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',T+'/'+s,o]+[f for f in C[a].get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3','none','(none)')],capture_output=True,text=True,cwd=T,env=E,timeout=300)
    n+=os.path.exists(o); os.path.exists(o) or bad.append(a+' does not compile')
shutil.rmtree(T,ignore_errors=True); print('ownhead',k,n,'objects',' '.join(bad))
