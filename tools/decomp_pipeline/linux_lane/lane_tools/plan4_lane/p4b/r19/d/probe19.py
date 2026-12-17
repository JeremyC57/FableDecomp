# probe19.py PLAN [ADDR...] : `pair` kind probe in the probe worktree wt_p4b19p: fable_containers.h explicit instantiation over std::pair<K,V>
import subprocess, os, sys
S='/tmp/claude-0/s/998039617953/scratchpad'; D=S+'/p4b/r14'; W=S+'/wt_p4b19p'
sys.path.insert(0, W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat=CP.catalog(W); rec={l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(S+'/p4b/r17/c6_uc.tsv')}
CS=['class CCharString {','public:','    CCharString(const CCharString& other);                       // 0x0099EC30 ??0CCharString@@QAE@ABV0@@Z',
    '    ~CCharString();                                              // 0x0099EAE0 ??1CCharString@@QAE@XZ',
    '    const CCharString& operator=(const CCharString& other);      // 0x0099EFB0 ??4CCharString@@QAEABV0@ABV0@@Z',
    '    class CCharStringData* PStringData;                          // +0x00 (Ego_r.pdb, 4 bytes)','};']
def gen(p):
    a,c,K,V,inc,extra=p; f=rec[a]; tgt=f[12]
    head=open(W+'/rebuild/src/compiled/'+cat[a]['Source']).read()
    prag=[x for x in head.splitlines() if x.startswith('#pragma optimize')]
    I='const Elem*' if c=='c' else 'Elem*'
    pre=[]; 
    if 'cs' in extra.split(','): pre=CS
    elif extra.startswith('fwd:'): pre=['class %s;'%extra[4:]]
    src='\n'.join(prag+['// Leaf: '+tgt,'#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26']+[x for x in extra.split(',') if x.startswith('#')]+['#include "rebuild_abi.h"']+['#include "%s"'%h for h in inc.split(';') if h]+
        ['#include "stlport/fable_containers.h"','']+pre+['','typedef std::pair<%s, %s > Elem;'%(K,V),
        'template Elem* __fastcall std::__uninitialized_copy<%s, Elem*>(%s, %s, Elem*, const std::__false_type&);'%(I,I,I),''])
    return src,tgt,f[8]
plan=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
want=set(sys.argv[2:])
for p in plan:
    a=p[0]
    if want and a not in want: continue
    src,tgt,selfsym=gen(p)
    sp=W+'/rebuild/src/compiled/'+cat[a]['Source']; head=open(sp).read(); open(sp,'w').write(src)
    try:
        r=subprocess.run(['timeout','400','python3',D+'/cc14.py',a],cwd=W,capture_output=True,text=True,env=dict(os.environ,S=S,KEEPHEAD='1',FABLE_ROOT=W,W=W))
        h=subprocess.run(['python3',D+'/comdat.py',D+'/headobj/%s.obj'%a,selfsym],capture_output=True,text=True).stdout.split()
        n=subprocess.run(['python3',D+'/comdat.py',D+'/newobj/%s.obj'%a,tgt],capture_output=True,text=True).stdout.split()
        lg=D+'/newobj/%s.obj.log'%a; err=' | '.join([x for x in open(lg).read().splitlines() if 'error' in x][:2])[-200:] if os.path.exists(lg) and not n else ''
        print(a, r.stdout.strip()[-30:], 'EQ' if h and n and h[0]==n[0] else 'NEQ', len(h[0])//2 if h else '-', len(n[0])//2 if n else '-', err, flush=True)
        open(S+'/p4b/r19/d/probe_%s.cpp'%a,'w').write(src)
    finally: open(sp,'w').write(head)
