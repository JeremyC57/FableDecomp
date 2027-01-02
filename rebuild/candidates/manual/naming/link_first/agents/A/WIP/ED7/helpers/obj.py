"""obj.py ROW... : names of a row's object compiled at the worktree's head, with their kind"""
import os,re,sys,pickle,subprocess
W=os.environ['W'].rstrip('/')+'/'; O=os.environ['L']+'/helpers/'; sys.path.insert(0,W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
t=open(W+'rebuild/build_candidates.ps1',errors='replace').read()
for a in sys.argv[1:]:
    m=re.search(r"Address = '%s'(.*?)\n    }"%a,t,re.S); f=re.search(r"CompilerFlags = '([^']+)'",m[1]); f=[x for x in (f[1].split() if f else []) if x not in('/O2','/Oy','/W3')]; s=re.search(r"Source = '([^']+)'",m[1])[1]; o=O+'o/x.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',W+'rebuild/src/compiled/'+s,o]+f,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True,text=True)
    print('==',a,s,re.search(r"Status = '([^']*)'",m[1]) and re.search(r"Status = '([^']*)'",m[1])[1]); print('  Leaf',re.findall(r'// Leaf: (\S+)',open(W+'rebuild/src/compiled/'+s,errors='replace').read())[:2])
    if not os.path.exists(o): print('  no object',r.stdout[-200:]); continue
    for x in coff(o)[1].values():
        if x['name'][0] in '?_@' and not x['name'].startswith(('??_C','??_R','__real')): print('   ','static' if x['cls']==3 else 'weak' if x['cls']==105 else 'def' if x['sec']>0 else 'undef',x['name'][:130])
