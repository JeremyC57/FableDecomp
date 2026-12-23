"""redef.py KIT|- : verify_and_land.shared_header_redefinitions on every staged source of the kit (or, with -, on every changed source of the worktree); a local class is allowed only when HEAD's text has it"""
import os,sys,glob,subprocess
W=os.environ['W']; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; a=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a
if a[1]=='-': F=[(p,open(p,errors='replace').read()) for p in subprocess.check_output(['git','diff','--name-only','--','rebuild'],text=True).split() if p.endswith('.cpp')]
else: B=os.environ['KITS']+'/'+a[1]+'/stage/'; F=[(p[len(B):],open(p,errors='replace').read()) for p in glob.glob(B+'rebuild/**/*.cpp',recursive=True)]
bad=0; old=0
for p,t in sorted(F):
    q=subprocess.run(['git','show','HEAD:'+p],capture_output=True,text=True,errors='replace'); h=V.shared_header_redefinitions(q.stdout) if q.returncode==0 else []
    for r in V.shared_header_redefinitions(t):
        if r in h: old+=1; print('  as HEAD',p,r)
        else: bad+=1; print('  NEW',p,r)
print(len(F),'sources read,',old,'local classes HEAD has too,',bad,'new')
