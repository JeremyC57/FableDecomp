import re
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/al10.py').read().split("W={}")[0])
O=L+'in/C_ALLOC_3/src/'
def w(r,x): open(O+r+'.cpp','w').write(x)
def sub(t,a,b,n=1):
    assert t.count(a)>=1,(a[:60]); return t.replace(a,b) if n==0 else t.replace(a,b,n)
def cut(t,a,b,new=''):
    i=t.index(a); j=t.index(b,i); return t[:i]+new+t[j:]
# 00581376
bind=[l.split('\t')[0] for l in open('rebuild/oracles/reloc_bindings.tsv') if l.rstrip('\n').split('\t')[1:3]==['00581376','0057e2f1']][0]
t=open(O+'0058123a.cpp').read()
b=t[t.index('#pragma optimize("y"'):]
b=cut(b,'CMarriageVectorInserter __fastcall __copy(CMarriageListIter','}\n\n',"""template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_aux(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&);   // 0x0058123A

template <class _InputIter, class _OutputIter>
_OutputIter __fastcall copy(_InputIter __first, _InputIter __last, _OutputIter __result)
{
    return __copy_aux(__first, __last, __result, __false_type());
}

template CMarriageVectorInserter __fastcall copy(CMarriageListIter, CMarriageListIter, CMarriageVectorInserter);
""") if False else b
i=b.index('CMarriageVectorInserter __fastcall __copy(CMarriageListIter')
b=b[:i]+"""template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_aux(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&);   // 0x0058123A

template <class _InputIter, class _OutputIter>
_OutputIter __fastcall copy(_InputIter __first, _InputIter __last, _OutputIter __result)
{
    return __copy_aux(__first, __last, __result, __false_type());
}

template CMarriageVectorInserter __fastcall copy(CMarriageListIter, CMarriageListIter, CMarriageVectorInserter);

}
"""
b=b.replace('struct input_iterator_tag { input_iterator_tag() { } };\n','')
w('00581376',f"""// std::copy(list<CHeroMarriageInfo>::iterator first, last, back_insert_iterator<vector<CHeroMarriageInfo> > result) -- STLport 4.6 _algobase.h
// Leaf: {bind}
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581376, 42 bytes, `ret 0Ch`; `__fastcall`, hidden result pointer in ecx. Callee: __copy_aux 0x0058123A with the
//   __false_type temporary. Only caller: CTCHeroStats::OnSerialise 0x0057E2F1 (`std::copy(Marriages.begin(), Marriages.end(),
//   std::back_inserter(marriages_vector))`), which emits the same function under this name.
// Model: as in 0x0058123A (CHeroMarriageInfo: 24 bytes, Ego_r.pdb members; its copy constructor is out of line).
"""+b)
# 00706ec0
t=orig('00706ec0')
t=sub(t,'''struct CModifierEntry {
    long DefIndex;
    bool Rendered;
};

''','')
i=t.index('template<class T> inline T* CopyRange'); j=t.index('class CTCBase { public:')
t=t[:i]+t[j:]
t=sub(t,'''class CTCHeroAttachableAppearanceModifiers : public CTCBase { public:
''','''class CTCHeroAttachableAppearanceModifiers : public CTCBase { public:
    class CModifierEntry { public:                // Ego_r.pdb, 8 bytes
        long DefIndex;
        bool Rendered;
    };
''')
t=sub(t,'    CModifierVectorVector AppearanceModifiers;   // +0x30','    std::vector<std::vector<CModifierEntry> > AppearanceModifiers;   // +0x30')
t=sub(t,'#include "engine/CThing.h"','#include "engine/CThing.h"\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n#include "stlport/fable_containers.h"')
w('00706ec0',t)
# 00646b12
t=orig('00646b12')
i=t.index('    struct SNode {'); j=t.index('    void*          __vftable;')
t=t[:i]+t[j:]
t=sub(t,'    CChangeTextList ChangeTexts;                // +0x64','    std::list<CChangeText> ChangeTexts;         // +0x64')
t=sub(t,'    iterator it = ChangeTexts.begin();','    std::list<CChangeText>::iterator it = ChangeTexts.begin();')
t=sub(t,'class C2DVector { public:','#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_STLP_LIST_ERASE_DECL\n#include "stlport/fable_containers.h"\nclass C2DVector { public:')
w('00646b12',t)
# 012290c0: a tree destructor
w('012290c0',orig('012290c0'))
# defs
t=orig('004ead07')
t=cut(t,'struct CShoveHaPennyRegionDefVector {','class CTavernGameShoveHaPennyDef','')
t=sub(t,'    CShoveHaPennyRegionDefVector Regions; ','    std::vector<CShoveHaPennyRegionDef> Regions; ')
t=sub(t,'class CDefClassBase;\n','#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n#include "stlport/fable_containers.h"\nclass CDefClassBase;\nclass CShoveHaPennyRegionDef;\n')
w('004ead07',t)
t=orig('004ea6dd')
t=cut(t,'struct CPrizeScoreDefVector {','class CTavernGameDef','')
t=sub(t,'    CPrizeScoreDefVector PrizeScores; ','    std::vector<CPrizeScoreDef> PrizeScores; ')
t=sub(t,'#define FABLE_RETAIL_DEF_CLASS_BASE\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n#include "stlport/fable_containers.h"\n')
t=sub(t,'class CDefString { public:','class CPrizeScoreDef;\nclass CDefString { public:')
w('004ea6dd',t)
# 0064e0da
t=orig('0064e0da')
i=t.index('struct SGuildSealMessage {'); j=t.index('class CDrawGuildSeal { public:')
t=t[:i]+t[j:]
t=sub(t,'    CMessageDeque Messages;                        // +0x68','    std::queue<std::pair<CCharString, long> > Messages;   // +0x68')
t=sub(t,'Messages.push_back(SGuildSealMessage(text, time));','Messages.push(std::pair<CCharString, long>(text, time));')
t=sub(t,'#include "engine/CVectorMap.h"','#define FABLE_RETAIL_STLP_DEQUE\n#define FABLE_RETAIL_STLP_DEQUE_PUSH_BACK_OUTOFLINE\n#include "engine/CVectorMap.h"\n#include "stlport/fable_deque.h"')
w('0064e0da',t)
# 009f5540
t=orig('009f5540')
i=t.index('template <class T> struct CRetailVector {'); j=t.index('class CJoystick {')
t=t[:i]+t[j:]
t=t.replace('CRetailVector<','std::vector<')
t=sub(t,'#include "engine/CCountedPointer.h"','#include "engine/CCountedPointer.h"\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE\n#include "stlport/fable_containers.h"')
w('009f5540',t)
# 004ec46d
w('004ec46d',head('004ec46d')+'''#define FABLE_RETAIL_CARRAY_COPY_DECL
#include "engine/CObjectAugmentationParticleSet.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

CObjectAugmentationParticleSet::CObjectAugmentationParticleSet(const CObjectAugmentationParticleSet& other)
    : PeriodSecs(other.PeriodSecs), ParticleEffect(other.ParticleEffect), ParticleEffectToBlendTo(other.ParticleEffectToBlendTo),
      AttackParticleEffect(other.AttackParticleEffect), AttackParticleEffectToBlendTo(other.AttackParticleEffectToBlendTo), StartPoint(other.StartPoint),
      EndPoint(other.EndPoint)
{
}
''')
# 009e7c00
w('009e7c00',head('009e7c00'))
