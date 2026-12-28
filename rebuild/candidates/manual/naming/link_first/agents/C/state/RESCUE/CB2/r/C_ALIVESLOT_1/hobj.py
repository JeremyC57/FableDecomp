# hobj.py ADDR.. : HEAD's text of each row compiled against HEAD's headers and against inc/ first; prints whether the two objects are the same
import sys,os,subprocess
R=os.path.dirname(os.path.abspath(__file__))+'/'; S='/tmp/claude-0/s/912842151751/scratchpad/'
src=open(R+'reduce.py').read(); ns={}; exec('import sys,re,subprocess,struct,os\n'+src[src.index('def obj'):src.index('def cc')],ns); obj=ns['obj']
def cc(p,o,i,fl):
    if os.path.exists(o): os.remove(o)
    subprocess.run(['bash','-c','. %slanes/CB2/e.sh; cd %swt_cb2_h; timeout 100 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py %s %s %s %s -I$PWD/rebuild/include </dev/null >/dev/null 2>&1'%(S,S,p,o,fl,i)]); return obj(o)
import re
ps=open(S+'wt_cb2_h/rebuild/build_candidates.ps1',encoding='latin-1').read()
for a in sys.argv[1:]:
    h=subprocess.run('ls %swt_cb2_h/rebuild/src/compiled/*/*/*_%s.cpp'%(S,a),shell=True,capture_output=True,text=True).stdout.strip(); i=ps.index("Address = '%s'"%a); m=re.search(r"CompilerFlags = '([^']*)'",ps[i:ps.index('\n    }',i)]); fl=m[1] if m else ''
    A=cc(h,R+'x/%s.h.obj'%a,'',fl); B=cc(h,R+'x/%s.n.obj'%a,'-I%sinc'%R,fl); print(a,'flags',fl or '-','sections, relocations and names same' if A==B else 'DIFFERENT', len(A))
