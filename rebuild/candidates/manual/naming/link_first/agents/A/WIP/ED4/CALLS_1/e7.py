import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
fresh('0074c5f0','007b1f10','004611d6','004336bc','0064560d','00625350','00675c00','006b6670','0047c250','004db3db','005b5be6')
# GFSerialiseVectorBinaryOut/In<long>
for a in ('0074c5f0','007b1f10'):
    cut(a,'struct CLongVector {','template<class T> struct CPersistTraits;','''#include "stlport/fable_containers.h"
template<class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T, std::allocator<T> >& value);      // <long> 0x00466A75
template<class T> void __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, std::vector<T, std::allocator<T> >& value);  // <long> 0x00466AA7

''')
    ed(a,('GFSerialiseVectorBinaryInLong(m_pLoadStream, &value)','GFSerialiseVectorBinaryIn(*m_pLoadStream, value)'),('GFSerialiseVectorBinaryOutLong(m_pSaveStream, &value)','GFSerialiseVectorBinaryOut(*m_pSaveStream, value)'),('CLongVector','std::vector<long>'))
# CObjectFamilyDef::Copy
wr(path('004611d6'),'''// CObjectFamilyDef::Copy(const CDefClassBase*) -- copy another object-family def over this one
// Leaf: ?Copy@CObjectFamilyDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe @ 0x004611D6. The base assignment CParentDefClassBase::operator= 0x00431ED0, then `Objects` (+0x3C) by
//   vector<CObjectFamilyEntry>::operator= 0x004611F5.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_COBJECTFAMILYDEF_DEF_OVERRIDES
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"

void CObjectFamilyDef::Copy(const CDefClassBase* source)
{
    const CObjectFamilyDef& def = *static_cast<const CObjectFamilyDef*>(source);
    CParentDefClassBase::operator=(def);
    Objects = def.Objects;
}
''','\n')
# NUISystem::CUIDef::Alloc
ed('004336bc',('void* CreateUIDef(); ','namespace NUISystem { class CUIDef { public: static CDefClassBase * __fastcall Alloc(void); }; } '),('SDefinitionType("UI", CreateUIDef)','SDefinitionType("UI", reinterpret_cast<void * (__cdecl *)()>(&NUISystem::CUIDef::Alloc))'))
# NPlayerGui::CScreenMessage
ed('0064560d',('bool IsHighlighted() const;  ','bool IsHardCoded() const;    '),('line.IsHighlighted()','line.IsHardCoded()'),('long          LineCount;   ','long          LinesInText; '),('line.LineCount','line.LinesInText'),('struct SScriptLine {','namespace NPlayerGui { class CScreenMessage { public:'))
t,n=rd(path('0064560d')); i=t.index('namespace NPlayerGui { class CScreenMessage'); j=t.index('\n};',i); t=t[:j]+'\n}; }'+t[j+3:]; t=re.sub(r'\bSScriptLine\b','NPlayerGui::CScreenMessage',t); wr(path('0064560d'),t,n)
# vector<unsigned long>::operator=
ed('00625350',('struct CAssignedMember {\n    void* m_words[3];\n    CAssignedMember& operator=(const CAssignedMember& other);   // 0x0045BC09\n};\n','#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n#include "stlport/fable_containers.h"\n'),('CAssignedMember m_6c;                   // +0x6c','std::vector<unsigned long> m_6c;        // +0x6c ChildrenNotAffected; operator= 0x0045BC09'))
# CCreatureDef: the two entry vectors
cut('00675c00','struct CWoundMorphEntryVector {','class CRandomAppearanceMorph','#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n#include "stlport/fable_containers.h"\n#include "engine/CWoundMorphs.h"                 // Morphs: vector operator= 0x00674520, then the sorted flag\n#include "engine/CExpressionSet.h"               // Expressions: vector operator= 0x00674400, then the sorted flag\n')
t,n=rd(path('00675c00')); i=t.index('class CRandomAppearanceMorph'); t=t[:i]+t[i:].replace('#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n#include "stlport/fable_containers.h"\n',''); wr(path('00675c00'),t,n)
# std::_Construct<CEnvironmentThemePriorityStackEntry>
wr(path('006b6670'),'''// std::_Construct<CEnvironmentThemePriorityStackEntry, CEnvironmentThemePriorityStackEntry>(p, value) -- placement copy of one environment-theme stack entry
// Leaf: ??$_Construct@VCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@V12@@std@@YIXPAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@ABV12@@Z
// Retail: Fable.exe @ 0x006B6670, 65 bytes; __fastcall (ecx = the slot, edx = the value).
// Callees: the copy constructor of vector<CThemeWeight> 0x006B58F0 (the base of `CArray<CThemeWeight> Themes`, +0x08).
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#include "stlport/fable_containers.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"

template void std::_Construct(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, const NEnvironmentInternal::CEnvironmentThemePriorityStackEntry&);
''','\n')
# std::_Construct<CHeroLogBook::CQuestDesc>
wr(path('0047c250'),'''// std::_Construct<CHeroLogBook::CQuestDesc, CHeroLogBook::CQuestDesc>(p, value) -- placement copy of one quest entry of the log book
// Leaf: ??$_Construct@VCQuestDesc@CHeroLogBook@@V12@@std@@YIXPAVCQuestDesc@CHeroLogBook@@ABV12@@Z
// Retail: Fable.exe @ 0x0047C250, 47 bytes; __fastcall (ecx = the slot, edx = the value).
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30 (TextDescription +0x04), vector<CQuestObjectiveDesc> copy constructor 0x0047BA50
//   (QuestSubObjectives +0x0C); ScriptID +0x00 and QuestStatus +0x08 are copied inline (the implicit copy constructor).
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CHeroLogBook.h"

template void std::_Construct(CHeroLogBook::CQuestDesc*, const CHeroLogBook::CQuestDesc&);
''','\n')
