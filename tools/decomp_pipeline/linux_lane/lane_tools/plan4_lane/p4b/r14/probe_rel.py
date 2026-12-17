# probe_rel.py SPEC : Release partner probe (T forward-declared, BASE set); spec: addr T ; restore HEAD text after
import subprocess, os, sys
S='/tmp/claude-0/s/998039617953/scratchpad'; D=S+'/p4b/r14'; W=S+'/wt_p4b15'
sys.path.insert(0, W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat=CP.catalog(W)
BASE='FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR FABLE_RETAIL_CIVCOUNTEDPOINTER FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT'.split()
def fwd(t):
    ps=t.split('::'); d='class %s;' % ps[-1]
    for n in reversed(ps[:-1]): d='namespace %s { %s }' % (n, d)
    return d
for l in open(D+'/'+sys.argv[1]):
    a,t=l.split()[:2]; m='@'.join(reversed(t.split('::'))); sym='?Release@?$CIVCountedPointer@V%s@@@@QAEXXZ' % m
    sp=W+'/rebuild/src/compiled/'+cat[a]['Source']; head=open(sp).read()
    src='// probe\n// Leaf: %s\n%s\n#include "fable_string.h"\n#include "engine/CIVCountedPointer.h"\n\n%s\n\ntemplate void CIVCountedPointer<%s>::Release();\n' % (sym, '\n'.join('#define '+x for x in BASE), fwd(t), t)
    open(sp,'w').write(src)
    r=subprocess.run(['python3',D+'/cc14.py',a],cwd=W,capture_output=True,text=True,env=dict(os.environ,KEEPHEAD='1'))
    ok=r.stdout.split()[2] if r.stdout else '?'
    b=subprocess.run(['python3',D+'/comdat.py',D+'/newobj/%s.obj'%a,sym],capture_output=True,text=True).stdout.split()
    ret=subprocess.run(['python3',D+'/rb.py','27',a],cwd=D,capture_output=True,text=True).stdout.split()[1]
    print(a, t, 'cc=%s'%ok, 'EQ' if b and b[0]==ret else 'NEQ/none', b[:1])
    open(sp,'w').write(head)
