# probe14.py : write a probe row per spec line at its row path, compile (cc14), compare the Reset COMDAT with retail; restore HEAD text after
import subprocess, os, sys, re
S='/tmp/claude-0/s/998039617953/scratchpad'; D=S+'/p4b/r14'; W=S+'/wt_p4b15'
sys.path.insert(0, W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat=CP.catalog(W)
res={l.split()[2]:l.split()[2] for l in open(D+'/resets.txt')}
def mang(t): return '?Reset@?$CIVCountedPointer@V%s@@@@QAEXPAV%s@@@Z' % ('@'.join(reversed(t.split('::'))), '@'.join(reversed(t.split('::'))))
BASE='FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR FABLE_RETAIL_CIVCOUNTEDPOINTER FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT'.split()
for l in open(D+'/'+(sys.argv[1] if len(sys.argv)>1 else 'spec.tsv')):
    a,t,mod,kind,mac,hdr=l.rstrip('\n').split('\t'); sym=mang(t)
    assert sym in res, (a, sym)
    sp=W+'/rebuild/src/compiled/'+cat[a]['Source']; head=open(sp).read()
    ms=BASE+([] if mac=='-' else mac.split())
    src='// probe\n// Leaf: %s\n%s\n#include "fable_string.h"\n#include "engine/CIVCountedPointer.h"\n%s\n\ntemplate void CIVCountedPointer<%s>::Reset(%s*);\n' % (sym, '\n'.join('#define '+m for m in ms), "\n".join("#include \"%s\"" % h for h in hdr.split()), t, t)
    open(sp,'w').write(src)
    r=subprocess.run(['python3',D+'/cc14.py',a],cwd=W,capture_output=True,text=True,env=dict(os.environ,KEEPHEAD='1'))
    ok=r.stdout.split()[2] if r.stdout else '?'
    b=subprocess.run(['python3',D+'/comdat.py',D+'/newobj/%s.obj'%a,sym],capture_output=True,text=True).stdout.split()
    ret=subprocess.run(['python3',D+'/rb.py','45',a],cwd=D,capture_output=True,text=True).stdout.split()[1]
    print(a, t, 'cc=%s'%ok, 'EQ' if b and b[0]==ret else 'NEQ/none', (open(D+'/newobj/%s.obj.log'%a).read().strip().splitlines()[-1][-150:] if ok=='0' and os.path.exists(D+'/newobj/%s.obj.log'%a) else ''))
    open(sp,'w').write(head)
