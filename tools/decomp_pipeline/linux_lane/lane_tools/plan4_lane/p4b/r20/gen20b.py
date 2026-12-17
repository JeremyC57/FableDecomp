# gen20b.py PLAN : D5b ~CCountedPointer<placeholder> copies take their FableWin T (single count-equal / pinned / placement guess).
# Rewrites row sources in the worktree (run from its root). PLAN = r20/mkplanb.py output.
import sys, re, os
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat=CP.catalog(os.getcwd())
NS={'NAnimationEvents','NEntityEvents','NTCScriptedControl'}
PRE={'CTCLight':['#include "engine/CTCLight.h"'],
     'CTCAppearanceMorphBase':['#define FABLE_RETAIL_CTCBASE','#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE','#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET',
        '#define FABLE_RETAIL_CENGINETEXTUREMORPHSET','#include "stlport/fable_containers.h"','#include "stlport/fable_map.h"','#include "engine/ETCInterfaceType.h"',
        '#include "engine/CArray.h"','#include "engine/CEngineTextureMorph.h"','#include "engine/CTCAppearanceMorphBase.h"'],
     'CThingAICreature':['#define FABLE_RETAIL_CTHINGAICREATURE_LEVELSCRIPT','#include "engine/CThingAICreature.h"']}
def cxx(t):
    const=t.startswith('$$CB'); t=t[4:] if const else t
    assert t.startswith('V') and '?' not in t, t
    parts=t[1:].split('@'); name='::'.join(reversed(parts))
    if len(parts)==1: decl=['class %s;'%parts[0]]
    elif len(parts)==2 and parts[1] in NS: decl=['namespace %s { class %s; }'%(parts[1],parts[0])]
    elif len(parts)==2 and parts[1] in PRE: decl=[]
    else: raise SystemExit('no decl for '+t)
    pre=PRE.get(parts[1],[]) if len(parts)==2 else []
    return ('const ' if const else '')+name, name, pre, decl
def short(x):
    m=re.match(r'^\?(\w+)@\?\$CCountedPointer@(?:\$\$CB)?V([\w@]+?)@@@@',x)
    if m: return 'CCountedPointer<%s>::%s'%('::'.join(reversed(m.group(2).split('@'))),m.group(1))
    m=re.match(r'^\?\?([0-9])(\w+)@@',x)
    if m: return '%s::%s%s'%(m.group(2),'~' if m.group(1)=='1' else '',m.group(2))
    m=re.match(r'^\?(\w+)@(\w+)@@',x)
    if m: return '%s::%s'%(m.group(2),m.group(1))
    return x
for l in open(sys.argv[1]):
    a,t,kind,obj,lo,ilo,hi,ihi,k,nph,nfree,kof,slo,shi=l.rstrip('\n').split('\t')
    T,bare,pre,decl=cxx(t)
    sp='rebuild/src/compiled/'+cat[a]['Source']; old=open(sp,encoding='utf-8').read()
    m=re.search(r'^// Retail: Fable.exe \(TLC, VC7.1\) @ 0x([0-9A-F]{8}), (\d+) bytes\.', old, re.M); assert m and m.group(1).lower()==a, a
    desc=[x for x in old.split('\n') if x.startswith(('// The shared count block','// freed.','// ~CCountedPointer COMDAT','// order of the two','// Matching:'))]
    assert len(desc)==5, (a, desc)
    anchors='0x%s (ordinal %s, %s) and 0x%s (ordinal %s, %s)'%(lo.upper(),ilo,short(slo),hi.upper(),ihi,short(shi))
    if kind=='single':
        ident=['// Identity (one PDB, owner rule 2026-11-30; PLAN5 D5b, P4B_R13A single-T kind): T from FableWin.pdb\'s %s module stream,'%obj,
               '//   which lists exactly one ~CCountedPointer<T> whose T has no placed retail copy (ordinal %s); the retail TU (agree_pdb anchors of that'%k,
               '//   module on both sides, nearest %s) holds exactly one placeholder copy: single T, count-equal.'%anchors]
    elif kind=='pinned':
        cnt=('count-equal, %s Ts against %s copies'%(nfree,nph)) if nph==nfree else ('the module lists %s such Ts against %s retail placeholder copies, so the pin decides this one'%(nfree,nph))
        ident=['// Identity (one PDB, owner rule 2026-11-30; PLAN5 D5b, round-15 ruling 2): T from FableWin.pdb\'s %s module stream'%obj,
               '//   (%s). This copy sits between the proven anchors %s;'%(cnt,anchors),
               '//   that gap holds exactly this copy, and exactly one unplaced candidate ordinal lies between the two: ~CCountedPointer<%s> (ordinal %s).'%(T,k)]
    else:
        i,n=kof.split(' of ')
        ident=['// Identity: PLACEMENT GUESS (rebuild/oracles/placement_guesses.tsv, basis module-order). FableWin.pdb\'s %s module stream (one PDB)'%obj,
               '//   lists exactly %s unplaced ~CCountedPointer<T> between the ordinals of the proven anchors %s,'%(n,anchors),
               '//   and the retail gap between those anchors holds exactly %s placeholder copies (count-equal gap of %s). Copy %s of %s in address order takes'%(n,n,i,n),
               '//   candidate %s of %s in module order: ~CCountedPointer<%s> (ordinal %s). That order disagrees with retail in 3 of 19 modules on the 96 placed copies.'%(i,n,T,k)]
    src=['// CCountedPointer<%s>::~CCountedPointer() -- release one counted pointer'%T,
         '// Leaf: ??1?$CCountedPointer@%s@@@@QAE@XZ'%t,
         '// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s bytes, no retail caller (the unreferenced out-of-line COMDAT copy the %s TU emits).'%(a.upper(),m.group(2),obj.split('\\')[-1][:-4]),
         '//   Callees: the count block\'s DeleteFunc (indirect), operator delete 0x00BFE9BC.','//']+desc[:4]+ident+[
         '//   Was a generated stand-in pointee class (EXTRA_RULES 2026-10-28).', desc[4]]+pre+['#include "engine/CCountedPointer.h"']+decl+[
         'template CCountedPointer<%s>::~CCountedPointer();'%T,'']
    open(sp,'w',encoding='utf-8').write('\n'.join(src))
    print(a,kind,T)
