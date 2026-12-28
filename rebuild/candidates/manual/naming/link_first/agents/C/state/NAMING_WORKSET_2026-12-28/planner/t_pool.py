import sys,os,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'
if not os.environ.get('CP_ENV'):os.execvp('bash',['bash','-c','. %s/tmp1/cps/env.sh; export CP_ENV=1; exec nice -n 15 python3 "$@"'%S,'x',os.path.abspath(__file__)])
CP=S+'/tmp1/cp/';W=os.environ['W'];D=S+'/tmp1/ord/t_pool/'
sys.argv=['x','/dev/null',D+'m'];sys.path.insert(0,CP)
import mech
e=dict(os.environ,C32X_CC_TIMEOUT='50',C32X_TOOLSET='rtm-vs2003',FABLE_HDR_OVERLAY=W+'/rebuild/include')
p=S+'/tmp1/ord/decided/00c28870.cpp';o=D+'o/h.obj'
r=subprocess.run(['python3','-I',W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,o,'/EHsc','/Gr','/MD'],capture_output=True,text=True,env=e);print(r.returncode,(r.stdout+r.stderr)[-600:])
for a in '00c28870 00c27ef0 00c28050 00c28080 00c286f0'.split():
    x=re.search(r'// Leaf: (\S+)',open(S+'/tmp1/ord/decided/%s.cpp'%a).read())[1];print(a,x,mech.ev((a,o,x)))
