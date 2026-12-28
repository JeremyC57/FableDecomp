import sys,re,subprocess,os,glob
R=os.path.dirname(os.path.abspath(__file__))+'/'; S='/tmp/claude-0/s/912842151751/scratchpad/'
src=open(R+'reduce.py').read(); ns={}; exec('import sys,re,subprocess,struct,os\n'+src[src.index('def obj'):src.index('def cc')],ns); obj=ns['obj']
def cc(p,o):
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','-c','. %slanes/CB2/e.sh; cd %swt_cb2_h; timeout 100 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py %s %s -I%sinc -I$PWD/rebuild/include </dev/null 2>&1'%(S,S,p,o,R)],capture_output=True,text=True)
    if not os.path.exists(o): print(r.stdout[-400:])
    return obj(o)
for f in sorted(glob.glob(R+'x/*.cpp')):
    a=os.path.basename(f)[:8]; h=subprocess.run('ls %swt_cb2_h/rebuild/src/compiled/*/*/*_%s.cpp'%(S,a),shell=True,capture_output=True,text=True).stdout.strip()
    A=cc(h,R+'x/%s.h.obj'%a); B=cc(f,R+'x/%s.n.obj'%a); nm=lambda q:[n.decode()[:90] for n,_ in q[3]]
    print(a,'gone',[nm(q) for q in A-B],'new',[nm(q) for q in B-A])
