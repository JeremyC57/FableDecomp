"""red.py : drops each #define / #include of e/00438570.cpp whose removal leaves every section of the object the same (cmpcopies sect); result in red/00438570.cpp"""
import sys,os,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_h'; R=S+'/lanes/CB2/r/C_PGUI_T'
os.environ.update(W=G,HT=G); sys.argv=[sys.argv[0],R+'/cmp']; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
env=dict(os.environ,FABLE_ROOT=G,W=G,FABLE_REPO=G); os.makedirs(R+'/red',exist_ok=True); fl=C.fl('00438570')
def go(t):
    p=R+'/red/t.cpp'; o=R+'/red/t.obj'; open(p,'w').write(t)
    if os.path.exists(o): os.remove(o)
    try: subprocess.run(['python3','-I',C.CC,p,o]+fl+['-IZ:'+R+'/inc'],capture_output=True,cwd=G,env=env,timeout=25)
    except subprocess.TimeoutExpired: return None
    return {k:v for k,v in C.sect(o).items() if k[1]!='.debug$S' and k[1]!='.drectve'} if os.path.exists(o) else None
t=open(R+'/e/00438570.cpp').read(); ref=go(t); assert ref; print('sections',len(ref),flush=True)
for l in re.findall(r'^#(?:define|include) .*$',t,re.M):
    u=t.replace(l+'\n','',1); r=go(u)
    if r==ref: t=u; print('drop',l,flush=True); open(R+'/red/00438570.cpp','w').write(t)
print('DONE',flush=True)
