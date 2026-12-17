# probe18.py ADDR... : 'hdr' kind probe: T's engine header + fable_containers.h explicit instantiation; compile (cc14), compare COMDAT vs HEAD self's
import subprocess, os, sys, re
S='/tmp/claude-0/s/998039617953/scratchpad'; D=S+'/p4b/r14'; W=S+'/wt_p4b18'
sys.path.insert(0, W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat=CP.catalog(W); rec={l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(S+'/p4b/r17/c6_uc.tsv')}
def gen(a):
    f=rec[a]; tgt=f[12]; selfsym=f[8]
    m=re.match(r'^\?\?\$__uninitialized_copy@P([AB])([UV])(.+?)@@P[AB][UV]',tgt); const=m.group(1)=='B'
    p=[x for x in m.group(3).split('@') if x]; T='::'.join(reversed(p)); hdr='engine/%s.h'%p[-1]
    head=open(W+'/rebuild/src/compiled/'+cat[a]['Source']).read()
    prag=[x for x in head.splitlines() if x.startswith('#pragma optimize')]
    I=('const Elem*' if const else 'Elem*')
    src='\n'.join(prag+['// Leaf: '+tgt,'#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26','#include "%s"'%hdr,'#include "stlport/fable_containers.h"','',
        'typedef %s Elem;'%T,'template Elem* __fastcall std::__uninitialized_copy<%s, Elem*>(%s, %s, Elem*, const std::__false_type&);'%(I,I,I),''])
    return src, tgt, selfsym, os.path.exists(W+'/rebuild/include/'+hdr)
for a in sys.argv[1:]:
    src,tgt,selfsym,ok=gen(a)
    if not ok: print(a,'nohdr'); continue
    sp=W+'/rebuild/src/compiled/'+cat[a]['Source']; head=open(sp).read(); open(sp,'w').write(src)
    try:
        r=subprocess.run(['timeout','400','python3',D+'/cc14.py',a],cwd=W,capture_output=True,text=True,env=dict(os.environ,S=S))
        h=subprocess.run(['python3',D+'/comdat.py',D+'/headobj/%s.obj'%a,selfsym],capture_output=True,text=True).stdout.split()
        n=subprocess.run(['python3',D+'/comdat.py',D+'/newobj/%s.obj'%a,tgt],capture_output=True,text=True).stdout.split()
        lg=D+'/newobj/%s.obj.log'%a; err=' | '.join([x for x in open(lg).read().splitlines() if 'error' in x][:2])[-200:] if os.path.exists(lg) and not n else ''
        print(a, r.stdout.strip()[-30:], 'EQ' if h and n and h[0]==n[0] else 'NEQ', len(h[0])//2 if h else '-', len(n[0])//2 if n else '-', err, flush=True)
        open(S+'/p4b/r18/probe_%s.cpp'%a,'w').write(src)
    finally: open(sp,'w').write(head)
