import sys,os,re,subprocess,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'
if not os.environ.get('CP_ENV'):os.execvp('bash',['bash','-c','. %s/tmp1/cps/env.sh; export CP_ENV=1; exec nice -n 15 python3 "$@"'%S,'x',os.path.abspath(__file__)])
CP=S+'/tmp1/cp/';W=os.environ['W'];D=S+'/tmp1/ord/t_pool/'
sys.argv=['x','/dev/null',D+'m'];sys.path.insert(0,CP)
import mech
for v in 'ab':
    shutil.rmtree(D+v,ignore_errors=True);os.system('cp -rs %s/rebuild/include %s'%(W,D+v))
    for r,_,fs in os.walk(S+'/tmp1/ord/hdr'):
        for f in fs:
            p=r+'/'+f;q=D+v+'/'+os.path.relpath(p,S+'/tmp1/ord/hdr');os.makedirs(os.path.dirname(q),exist_ok=True)
            if os.path.lexists(q):os.remove(q)
            shutil.copy(p,q)
p=D+'b/stlport/fable_map.h';t=open(p,errors='surrogateescape',newline='').read();a='__forceinline _Rb_tree_node<CUIAliasEntry>* allocator<';print(t.count(a));open(p,'w',errors='surrogateescape',newline='').write(t.replace(a,'inline _Rb_tree_node<CUIAliasEntry>* allocator<'))
R={}
for r,d,fl in(('00ae3920','out',None),('00550dc0','out',None),('009cda70','out',None),('00bec680','out',None)):
    fl=(fl if fl is not None else mech.c[r].get('CompilerFlags','')).split()
    for v in 'ab':
        e=dict(os.environ,C32X_CC_TIMEOUT='50',C32X_TOOLSET=mech.c[r].get('Compiler',''),FABLE_HDR_OVERLAY=D+v);src=CP+('out/drafts/' if d=='out' else 'b2/drafts/')+r+'.cpp';o=D+'o/x.obj'
        x=subprocess.run(['python3','-I',W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',src,o]+[f for f in fl if f not in mech.DROP],capture_output=True,text=True,env=e)
        m=re.search(r'// Leaf: (\S+)',open(src,errors='replace').read())
        if x.returncode:print(r,v,'RC',x.returncode,(x.stdout+x.stderr)[-300:]);continue
        z=mech.ev((r,o,m and m[1]));R[r,v]=z;print(r,v,z[0] and z[0][:2],len(z[1]),len(z[2]),R.get((r,'a'))==z,flush=True)
