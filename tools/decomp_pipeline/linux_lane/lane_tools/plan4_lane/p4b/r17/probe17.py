# probe17.py SPEC : per line (addr T U pragma(s|-) extra_macros headers) write a SetDynamicCast probe row, compile (cc14), compare COMDAT to retail (47 B); restore
import subprocess, os, sys
S='/tmp/claude-0/s/998039617953/scratchpad'; D=S+'/p4b/r14'; W=S+'/wt_p4b17'
sys.path.insert(0, W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat=CP.catalog(W)
BASE='FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD'.split()
def ms(t): return ('$$CBV%s@@' % t) if '::' not in t else ('$$CBV%s@@' % '@'.join(reversed(t.split('::'))))
for l in open(sys.argv[1]):
    if not l.strip() or l.startswith('#'): continue
    a,t,u,pr,mac,hdr=l.rstrip('\n').split('\t')
    sym='??$SetDynamicCast@%s@?$CDefPointer@%s@@QAEXABV?$CDefPointer@%s@@@Z' % (ms(u), ms(t), ms(u))
    sp=W+'/rebuild/src/compiled/'+cat[a]['Source']; head=open(sp).read()
    m=BASE+([] if mac=='-' else mac.split())
    src=('#pragma optimize("s",on)\n' if pr=='s' else '')+'// probe\n// Leaf: %s\n%s\n#include "engine/CDefPointer.h"\n%s\n\ntemplate void CDefPointer<const %s>::SetDynamicCast<const %s>(const CDefPointer<const %s>&);\n' % (sym, '\n'.join('#define '+x for x in m), "\n".join("#include \"%s\"" % h for h in hdr.split() if h!='-'), t, u, u)
    open(sp,'w').write(src)
    try:
        r=subprocess.run(['python3',D+'/cc14.py',a],cwd=W,capture_output=True,text=True,env=dict(os.environ,KEEPHEAD='1',S=S))
        ok=r.stdout.split()[2] if r.stdout else '?'
        b=subprocess.run(['python3',D+'/comdat.py',D+'/newobj/%s.obj'%a,sym],capture_output=True,text=True).stdout.split()
        ret=subprocess.run(['python3',D+'/rb.py','47',a],cwd=D,capture_output=True,text=True).stdout.split()[1]
        lg=D+'/newobj/%s.obj.log'%a
        print(a, t, 'cc=%s'%ok, 'EQ' if b and b[0]==ret else 'NEQ/none', b[0] if b else '-', (' | '.join([x for x in open(lg).read().splitlines() if 'error' in x][:2])[-250:] if ok=='0' and os.path.exists(lg) else ''), flush=True)
        if os.environ.get('KEEPSRC'): open(S+'/p4b/r17/probe_%s.cpp'%a,'w').write(src)
    finally: open(sp,'w').write(head)
