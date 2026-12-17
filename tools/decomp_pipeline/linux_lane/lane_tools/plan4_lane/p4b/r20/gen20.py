# gen20.py PLAN : D5b ~CCountedPointer<placeholder> copies take their FableWin T (pinned between proven anchors). Rewrites row sources
# in the worktree (run from its root). PLAN columns: address T(mangled, V...) obj anchor_lo idx_lo anchor_hi idx_hi ordinal n_ph n_free
import sys, re, json, os
S='/tmp/claude-0/s/998039617953/scratchpad'
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat=CP.catalog(os.getcwd())
def dem(t):
    assert t.startswith('V') and '$' not in t and '?' not in t, t
    parts=t[1:].split('@'); return '::'.join(reversed(parts)), parts
def short(x):
    m=re.match(r'^\?(\w+)@\?\$CCountedPointer@V(\w+)@@@@',x)
    if m: return 'CCountedPointer<%s>::%s'%(m.group(2),m.group(1))
    m=re.match(r'^\?\?0(\w+)@@QAE',x)
    if m: return '%s::%s'%(m.group(1),m.group(1))
    return x
for l in open(sys.argv[1]):
    a,t,obj,lo,ilo,hi,ihi,k,nph,nfree,slo,shi=l.rstrip('\n').split('\t')
    T,parts=dem(t); assert len(parts)==1, t     # pilot: global classes only
    assert short(shi)=='CCountedPointer<%s>::Reset'%T, (a,shi)
    sp='rebuild/src/compiled/'+cat[a]['Source']; old=open(sp,encoding='utf-8').read()
    m=re.search(r'^// Retail: Fable.exe \(TLC, VC7.1\) @ 0x([0-9A-F]{8}), (\d+) bytes\.', old, re.M); assert m and m.group(1).lower()==a, a
    body=old.split('\n')
    desc=[x for x in body if x.startswith('// The shared count block') or x.startswith('// freed.') or x.startswith('// ~CCountedPointer COMDAT') or x.startswith('// order of the two') or x.startswith('// Matching:')]
    assert len(desc)==5, (a, desc)
    cnt=('the module lists exactly %s ~CCountedPointer<T> copies whose T has no placed retail copy and the retail TU holds exactly %s placeholder copies (count-equal)'%(nfree,nph)) if nph==nfree else \
        ('the module lists %s ~CCountedPointer<T> copies whose T has no placed retail copy; the retail TU holds %s placeholder copies, so the pin below decides this one'%(nfree,nph))
    src=['// CCountedPointer<%s>::~CCountedPointer() -- release one counted pointer'%T,
         '// Leaf: ??1?$CCountedPointer@%s@@@@QAE@XZ'%t,
         '// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s bytes, no retail caller (the unreferenced out-of-line COMDAT copy the %s TU emits).'%(a.upper(),m.group(2),obj.split('\\')[-1][:-4]),
         '//   Callees: the count block\'s DeleteFunc (indirect), operator delete 0x00BFE9BC.',
         '//']+desc[:4]+[
         '// Identity (one PDB, owner rule 2026-11-30; PLAN5 D5b, round-15 ruling 2): T from FableWin.pdb\'s %s module stream:'%obj,
         '//   %s. This copy sits between the proven anchors 0x%s (ordinal %s, %s) and 0x%s (ordinal %s, %s);'%(cnt,lo.upper(),ilo,short(slo),hi.upper(),ihi,short(shi)),
         '//   that gap holds exactly this copy, and exactly one candidate ordinal lies between the two: ~CCountedPointer<%s> (ordinal %s).'%(T,k),
         '//   As in the module stream, the copy comes right before its own T\'s Reset. Was a generated stand-in pointee class (EXTRA_RULES 2026-10-28).',
         desc[4],
         '#include "engine/CCountedPointer.h"','class %s;'%T,'template CCountedPointer<%s>::~CCountedPointer();'%T,'']
    open(sp,'w',encoding='utf-8').write('\n'.join(src))
    print(a,T,sp)
