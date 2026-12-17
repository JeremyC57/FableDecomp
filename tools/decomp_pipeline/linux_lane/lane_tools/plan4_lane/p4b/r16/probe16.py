# probe16.py SPEC : per line (addr T extra_macros headers) write a probe row, compile (cc14), compare the Reset COMDAT with retail; restore after
import subprocess, os, sys
S='/tmp/claude-0/s/998039617953/scratchpad'; D=S+'/p4b/r14'; W=S+'/wt_p4b16'
sys.path.insert(0, W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat=CP.catalog(W)
BASE='FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT'.split()
for l in open(sys.argv[1]):
    a,t,mac,hdr=l.rstrip('\n').split('\t'); sym='?Reset@?$CDefPointer@$$CBV%s@@@@QAEXPBV%s@@@Z'%(t,t)
    sp=W+'/rebuild/src/compiled/'+cat[a]['Source']; head=open(sp).read()
    ms=BASE+([] if mac=='-' else mac.split())
    src='// probe\n// Leaf: %s\n%s\n#include "engine/CDefPointer.h"\n%s\n\ntemplate void CDefPointer<const %s>::Reset(const %s*);\n' % (sym, '\n'.join('#define '+m for m in ms), "\n".join("#include \"%s\"" % h for h in hdr.split()), t, t)
    open(sp,'w').write(src)
    try:
        r=subprocess.run(['python3',D+'/cc14.py',a],cwd=W,capture_output=True,text=True,env=dict(os.environ,KEEPHEAD='1',S=S))
        ok=r.stdout.split()[2] if r.stdout else '?'
        b=subprocess.run(['python3',D+'/comdat.py',D+'/newobj/%s.obj'%a,sym],capture_output=True,text=True).stdout.split()
        ret=subprocess.run(['python3',D+'/rb.py','45',a],cwd=D,capture_output=True,text=True).stdout.split()[1]
        lg=D+'/newobj/%s.obj.log'%a
        print(a, t, 'cc=%s'%ok, 'EQ' if b and b[0]==ret else 'NEQ/none', (' | '.join([x for x in open(lg).read().splitlines() if 'error' in x][:2])[-250:] if ok=='0' and os.path.exists(lg) else ''), flush=True)
    finally: open(sp,'w').write(head)
