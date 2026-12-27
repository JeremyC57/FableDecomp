# C_FOREACH_1: six std::for_each homes over a made-up iterator class, their callers
import re,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; I=S+'lanes/CB4/in/C_FOREACH_1/'
def head(r): return open(glob.glob(S+f'wt_cb4_t/rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read().rstrip('\n')+'\n'
def w(r,t): open(I+f'src/{r}.cpp','w').write(t)
def rep(t,a,b,n=1):
    assert t.count(a)==n,(t.count(a),a[:80]); return t.replace(a,b)
IT=lambda T:f'U?$_List_iterator@{T}U?$_Nonconst_traits@{T}@std@@@std@@'
def nm(f,T): return f'??$for_each@{IT(T)}{f}@std@@YI?A{f}{IT(T)[:-5]}@0@0V1@@Z'
names={}
LIST='#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_STLP_FOR_EACH_BODY\n#include "stlport/fable_containers.h"\n#include "stlport/fable_algorithm.h"\n'
CALL='#define FABLE_RETAIL_STLP_LIST\n#include "stlport/fable_containers.h"\n#include "stlport/fable_algorithm.h"\n'
SH='SGI/STLport `for_each` over a VC6-era Dinkumware list (node {next, prev, value}); the iterator is a one-pointer class with a user copy ctor'
SH2='STLport 4.6 `for_each` (stlport/fable_algorithm.h) over std::list; the iterator is `_List_iterator`, one node pointer with a user copy ctor'
def home(r,elem,func,pre='',cut=True):
    t=head(r)
    a=t.index('template <class T> struct SListNode'); b=re.search(r'\n    return f;\n\}\n\}\n',t).end()
    mid=t[a:b]; keep=re.search(r'template <class T> class CCountedPointer \{.*?\n\};\n',mid,re.S)
    t=t[:a]+pre+LIST+t[b:]
    t=rep(t,SH,SH2)
    t=re.sub(r'template (\w+) __fastcall std::for_each\([^\n]*\n',lambda m:f'typedef std::list<{elem} >::iterator CIterator;\ntemplate {func} __fastcall std::for_each(CIterator, CIterator, {func});\n',t)
    return t
CIP='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"\n'
for r,f in (('0071b590','CKillThing'),('0071b690','CSetThingInLimbo'),('0071b700','CSetThingAsDrawable')):
    w(r,home(r,'CIntelligentPointer<CThing>',f))
t=home('0065f5d2','CIntelligentPointer<CThingBuilding>','CNearestBuildingWithProperty'); w('0065f5d2',t)
t=home('007100a0','CAnimSet','CMultiplyAnimSetAlphaBy').replace('class CMultiplyAnimSetAlphaBy {','namespace {   // the PDBs have it in an anonymous namespace\nclass CMultiplyAnimSetAlphaBy {')
t=rep(t,'typedef std::list<','}\ntypedef std::list<'); w('007100a0',t)
t=home('0085a9c0','CCountedPointer<CCombatActionBase::CStrikeEvent>','CGetActiveStrikeEventThatIsFirstToFinish','#include "engine/CCountedPointer.h"\n').replace('ev.GetPtr()','ev.Data')
t=t.replace('class CGetActiveStrikeEventThatIsFirstToFinish {','namespace {   // the PDBs have it in an anonymous namespace\nclass CGetActiveStrikeEventThatIsFirstToFinish {'); t=rep(t,'typedef std::list<','}\ntypedef std::list<'); w('0085a9c0',t)
# callers
t=head('00658e38'); t=t[:t.index('namespace std {')]+CALL+'\n'+t[t.index('class CTCVillage {'):]; w('00658e38',t)
t=head('00856e50'); a=t.index('namespace std {'); b=t.index('class CCombatActionBase {'); t=t[:a]+CALL+'\n'+t[b:]
t=t.replace('class CGetActiveStrikeEventThatIsFirstToFinish {','namespace {   // the PDBs have it in an anonymous namespace\nclass CGetActiveStrikeEventThatIsFirstToFinish {'); t=rep(t,'\nCCombatActionBase::CStrikeEvent* CCombatActionBase::Get','}\n\nCCombatActionBase::CStrikeEvent* CCombatActionBase::Get'); w('00856e50',t)
t=head('0071b200'); a=t.index('struct SThingNode {'); b=t.index('class CKillThing {'); t=t[:a]+'#include "stlport/fable_algorithm.h"\n\n'+t[b:]
t=re.sub(r'CKillThing __fastcall for_each\([^\n]*\n\n?','',t); t=rep(t,'    CThingList ObjectList;','    std::list<CIntelligentPointer<CThing> > ObjectList;'); t=rep(t,'    for_each(','    std::for_each('); w('0071b200',t)
for r in ('0071b2a0','0071b2d0'):
    t=head(r); a=t.index('struct SThingListNode {'); b=re.search(r'class CSetThing\w+ \{',t).start(); t=t[:a]+CIP+CALL+'\n'+t[b:]
    t=re.sub(r'CSetThing\w+ __fastcall ForEach\w+\(.*?\);[^\n]*\n\n?','',t,flags=re.S); t=re.sub(r'\bForEachSetThing\w+\(','std::for_each(',t); t=rep(t,'CThingList ObjectList;','std::list<CIntelligentPointer<CThing> > ObjectList;')
    x,y=('CSetThingAsDrawable','CSetThingInLimbo') if r=='0071b2a0' else ('CSetThingInLimbo','CSetThingAsDrawable'); t=t.replace(x,y)
    if r=='0071b2a0': t=t.replace('drawable','in_limbo').replace('m_in_limbo','m_inLimbo')
    else: t=t.replace('m_inLimbo','m_drawable').replace('inLimbo','drawable')
    w(r,t)
t=head('0065f056'); t=t.replace('const CIntelligentPointer<CThing>& thing','const CIntelligentPointer<CThingBuilding>& thing').replace('operator()(const CIntelligentPointer<CThing>&)','operator()(const CIntelligentPointer<CThingBuilding>&)'); w('0065f056',t)
rows=sorted(x[-12:-4] for x in glob.glob(I+'src/*.cpp')); open(I+'rows.txt','w').write('\n'.join(rows)+'\n'); print(len(rows))
# comments
def ed(r,*prs):
    t=open(I+f'src/{r}.cpp').read()
    for a,b in prs: t=rep(t,a,b)
    w(r,t)
ed('0071b2a0',("""// Name: the PDB lists CTCThingOwner::SetAsDrawable(bool) (public, non-virtual) and this slot-16 virtual holds the same
// for_each body; the slot name is kept because the virtual it overrides is not identified.
// Callees: std::_For_each<list iterator, CSetThingInLimbo> @ 0x0071B700""","""// Callees: std::for_each<list iterator, CSetThingInLimbo> @ 0x0071B690, whose functor calls CThing::SetInLimbo 0x004C8CF0"""))
ed('0071b2d0',("""The callee and functor keep their landed stand-in spellings (FableWin pairs SetAsDrawable with
//   for_each<CSetThingAsDrawable>, so the two for_each stand-ins at 0x0071B690 / 0x0071B700 are swapped: NAME_FIXES). Same bytes.""","""FableWin pairs SetAsDrawable with
//   for_each<CSetThingAsDrawable>. Same bytes."""),
 ("std::_For_each<list iterator, CSetThingAsDrawable> @ 0x0071B690","std::for_each<list iterator, CSetThingAsDrawable> @ 0x0071B700, whose functor calls the virtual slot 28"))
ed('0071b2a0',('forwards a in_limbo flag','forwards the in-limbo flag'))
t=open(I+'src/0085a9c0.cpp').read(); l=t.split('\n'); l[0]=l[0].replace('const_iterator','iterator'); w('0085a9c0','\n'.join(l))
