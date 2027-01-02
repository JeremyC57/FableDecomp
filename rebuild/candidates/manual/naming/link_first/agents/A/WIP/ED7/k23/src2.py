"""src.py : texts of C_NAMES2_2"""
def d(s): return ''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
LEAF={'004b77a0':'??_G?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@QAEPAXI@Z',
'004b86b0':'??$_Destroy@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@0@@Z',
'006fb730':'??_G?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@QAEPAXI@Z',
'004cbb80':'??0?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@QAE@ABV?$CIntelligentPointer@VCThing@@@@ABQAVCTCBase@@@Z',
'00765cc0':'??0CObjectAugmentationSoundSet@@QAE@XZ',
'007688e0':'??$__default_constructed_aux@VCObjectAugmentationSoundSet@@@std@@YI?AVCObjectAugmentationSoundSet@@PAV1@ABU__false_type@0@@Z',
'00768fa0':'??$__default_constructed@VCObjectAugmentationSoundSet@@@std@@YI?AVCObjectAugmentationSoundSet@@PAV1@@Z',
'00623c10':'??$__median@VCTestQuest@@VCTestQuestNameCompare@@@std@@YIABVCTestQuest@@ABV1@00VCTestQuestNameCompare@@@Z',
'00a45a10':'??$__median@VC3DSkeletalBoneMorph@@P6I_NABV1@0@Z@std@@YIABVC3DSkeletalBoneMorph@@ABV1@00P6I_N00@Z@Z',
'00ad0750':'??$__median@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@P6I_NABV123@0@Z@std@@YIABVCGroup@COptimisedVertex@QuadricOptimiserInternals@@ABV123@00P6I_N00@Z@Z',
'00496ee0':'??$__median@VCWideString@@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@std@@YIABVCWideString@@ABV1@00VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z',
'00497740':'?__introsort_loop@@YIXPAVCWideString@@00HVCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z'}
PAR={}; FLAGS={'007688e0':['/Gr'],'00768fa0':['/Gr']}; SAME=[]
IH='engine/CObjectAugmentationSoundSet.h'
HED=[('include/'+IH,''' CObjectAugmentationSoundSet();
''','''#ifndef FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_CTOR_INLINE
 CObjectAugmentationSoundSet();
#else
 // Opt-in (rows 0x00765CC0 / 0x007688E0 / 0x00768FA0): FableWin.pdb has the constructor on line 16 of tc_object_augmentations.hpp. Retail keeps it at 0x00765CC0
 // and expands it in std::__default_constructed 0x00768FA0 and std::__default_constructed_aux 0x007688E0.
 CObjectAugmentationSoundSet() : Played(false), Sound("", -1), Handle(0xFFFFFFFF) { }
#endif
''')]
NC='; no caller and no stored address in Fable.exe'
NOUSE='// Fidelity: scaffolding, not retail. Its use makes the compiler write %s; internal to this unit, never called.\n'
def head(what,a,rest,conv,more=NC): return '// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s%s.\n%s'%(what,LEAF[a],a.upper(),conv,more,rest)
def texts(src):
    T={}; QM=d('CCHARSTRING CQUESTMANAGER CQUESTMANAGER_LOADGAMESTATE CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS')
    QI='#include "engine/CScriptInfo.h"\n#include "engine/CScriptInfoManager.h"\n#include "engine/CQuestManager.h"\n\ntypedef std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> TPersistEntry;\n'
    T['004b77a0']=head("std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo>::`scalar deleting destructor'(unsigned int) -- the implicit destructor (persist script, quest name, then the key), then operator delete for bit 0",'004b77a0',
    '''// Name: the class from the object. quest_manager.obj (FableWin.pdb) has this pair, and the function stands among its members: destructor 0x004B6A80, this one, std::_Destroy 0x004B86B0;
//   VC7.1 writes the three in this order. SQuestPersistEntry, the name before, was made up.
// Callees: CCharString::~CCharString 0x0099EAE0 three times, operator delete 0x00BFE9BC.
''','52 bytes, thiscall, `ret 4`; written by the compiler')+QM+QI+'''namespace {
'''+NOUSE%'the deleting destructor'+'''void DeleteEntry(TPersistEntry* entry) { delete entry; }
void (*const DeleteEntryUse)(TPersistEntry*) = &DeleteEntry;
}
'''
    T['004b86b0']=head('std::_Destroy<pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> >(pair*) -- STLport stl/_construct.h: the destructor of the pair, expanded','004b86b0',
    '''// Name: FableWin.pdb, quest_manager.obj, which has the pair too. The destructor of the pair is 0x004B6A80, with the same bytes; this one stands behind it, among the STLport helpers of
//   quest_manager.obj, where VC7.1 writes std::_Destroy. It was named as the destructor of pair<CCharString, CSymbolMap::CSymbolInfo> before, a pair that quest_manager.obj does not have.
// Callee: CCharString::~CCharString 0x0099EAE0, the third time by `jmp`.
''','31 bytes, fastcall')+d('STLP_DESTROY_FASTCALL')+QM+QI+'''
template void __fastcall std::_Destroy<TPersistEntry>(TPersistEntry*);
'''
    T['006fb730']=head("std::pair<CCharString, CSymbolMap::CSymbolInfo>::`scalar deleting destructor'(unsigned int) -- the implicit destructor (entry name, group name, then the key), then operator delete for bit 0",'006fb730',
    '''// Name: the class from the object. In animation_event_manager.obj the function stands between the destructor of this pair 0x006FB460 and its std::_Destroy 0x006FB8D0; VC7.1 writes the three
//   in this order. SSymbolMapEntry, the name before, was made up.
// Callees: CCharString::~CCharString 0x0099EAE0 three times, operator delete 0x00BFE9BC.
''','52 bytes, thiscall, `ret 4`; written by the compiler')+d('CCHARSTRING CSYMBOLMAP CSYMBOLMAP_SLONGMAP')+'''#include "engine/CSymbolMap.h"

typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> TSymbolEntry;
namespace {
'''+NOUSE%'the deleting destructor'+'''void DeleteEntry(TSymbolEntry* entry) { delete entry; }
void (*const DeleteEntryUse)(TSymbolEntry*) = &DeleteEntry;
}
'''
    T['004cbb80']=head('std::pair<CIntelligentPointer<CThing>, CTCBase*>::pair(const CIntelligentPointer<CThing>&, CTCBase* const&) -- the pointer is copied (base constructor, own vtable, item of the source), then the component','004cbb80',
    '''// Name: the types are those of FableWin.pdb: thing.obj has this pair only with CTCBase* (the element of CThing::TCsToBeRemoved); its deleting destructor is 0x004CB450. The
//   constructor itself is spelled as in STLport, which no PDB has. The second type was `int` before, which has the same bytes; the pair with `int` is 0x0080DEF0.
// Callees: CBaseIntelligentPointer: constructor 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90.
''','46 bytes, thiscall, returns this, `ret 8`')+d('CINTELLIGENTPOINTER CINTELLIGENTPOINTER_COPY')+'''#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CTCBase;

typedef std::pair<CIntelligentPointer<CThing>, CTCBase*> TComponentToRemove;
template TComponentToRemove::pair(const CIntelligentPointer<CThing>&, CTCBase* const&);
'''
    T['00765cc0']=head('CObjectAugmentationSoundSet::CObjectAugmentationSoundSet() -- not yet played, empty sound name, no sound handle','00765cc0',
    '''// Name: both PDBs. FableWin.pdb has it on line 16 of tc_object_augmentations.hpp, in the class; the body is in engine/CObjectAugmentationSoundSet.h. VC7.1 writes it before
//   std::__default_constructed_aux 0x007688E0 and std::__default_constructed 0x00768FA0, which expand it.
// Callee: CCharString::CCharString(const char*, long) 0x0099EBF0 with the empty text 0x0122D70E.
''','32 bytes, thiscall, returns this')+d('CCHARSTRING COBJECTAUGMENTATIONSOUNDSET_CTOR_INLINE COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_DTOR')+'''#include <new>
#include "engine/CObjectAugmentationSoundSet.h"
namespace {
'''+NOUSE%'the constructor'+'''void MakeSoundSet(void* place) { new (place) CObjectAugmentationSoundSet; }
void (*const MakeSoundSetUse)(void*) = &MakeSoundSet;
}
'''
    SS=d('STLP_MAP PASS22_LIP_SYNC_SAMPLE_READ CCHARSTRING COBJECTAUGMENTATIONSOUNDSET_CTOR_INLINE COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_COPY COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_DTOR').replace('SAMPLE_READ\n','SAMPLE_READ   // STLport\'s __default_constructed in fable_map.h\n')+'#include "engine/CObjectAugmentationSoundSet.h"\n#include "stlport/fable_map.h"\n\n'
    T['007688e0']=head('std::__default_constructed_aux<CObjectAugmentationSoundSet>(CObjectAugmentationSoundSet*, const __false_type&) -- STLport: `return _Tp();`, the constructor expanded in the result','007688e0',
    '''// Name: descriptive (no PDB has STLport). fastcall with a class as result: the place of the result in ecx, the null pointer in edx, the tag on the stack. Neither is read. The landed pairs
//   0x00A606C0 / 0x00A60860 and 0x005BB32E / 0x005BB9E4 are the same two helpers, made for operator[] of a map; here it is map<EObjectAugmentationType, CObjectAugmentationSoundSet>
//   0x0076AFF0. It was named as the copy constructor of the class before, but nothing is copied.
// Callee: CCharString::CCharString(const char*, long) 0x0099EBF0 with the empty text 0x0122D70E.
''','34 bytes, fastcall, `ret 4`')+SS+'template CObjectAugmentationSoundSet std::__default_constructed_aux<CObjectAugmentationSoundSet>(CObjectAugmentationSoundSet*, const std::__false_type&);\n'
    T['00768fa0']=head('std::__default_constructed<CObjectAugmentationSoundSet>(CObjectAugmentationSoundSet*) -- STLport: the call of __default_constructed_aux, expanded','00768fa0',
    '''// Name: descriptive (no PDB has STLport). fastcall with a class as result: the place of the result in ecx, the null pointer in edx, which is not read. The constructor of the class, whose name
//   this address had before, is 0x00765CC0; the bytes are the same. See 0x007688E0.
// Callee: CCharString::CCharString(const char*, long) 0x0099EBF0 with the empty text 0x0122D70E.
''','32 bytes, fastcall')+SS+'template CObjectAugmentationSoundSet std::__default_constructed<CObjectAugmentationSoundSet>(CObjectAugmentationSoundSet*);\n'
    MED=d('STLP_INTROSORT_LOOP SOUND_ATMOS_MEDIAN_OUTOFLINE')
    T['00623c10']=head('std::__median<CTestQuest, CTestQuestNameCompare>(a, b, c, comp) -- STLport stl/_algo.c: the middle one of three test quests, by display name','00623c10',
    '''// Name: descriptive (no PDB has STLport); the template function in std, as 0x00623C80 and 0x00623E90 of the same sort. It was a plain function outside std before.
// Callee: CTestQuestNameCompare::operator() 0x006238A0, five places; the empty comparator is passed by value, so its address is that of the second stack argument.
''','107 bytes, fastcall, `ret 8`')+MED+d('CTESTQUEST_NAMECOMPARE')+'''#include "stlport/fable_containers.h"
#include "engine/CTestQuest.h"

template const CTestQuest& __fastcall std::__median(const CTestQuest&, const CTestQuest&, const CTestQuest&, CTestQuestNameCompare);
'''
    T['00a45a10']=head('std::__median<C3DSkeletalBoneMorph, bool (__fastcall*)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&)>(a, b, c, comp) -- STLport stl/_algo.c: the middle one of three by the function comp','00a45a10',
    '''// Name: descriptive (no PDB has STLport). The element from its place: lib_3d_skeletal_morph.obj, where the landed sort helpers 0x00A45B00 to 0x00A46E00 around it work on C3DSkeletalBoneMorph
//   with a comparator of this type. It had a made-up element type before.
''','89 bytes, fastcall, `ret 8`')+MED+d('CCHARSTRING SKELETAL_MORPH_FILE_PASS30')+'''#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"

typedef bool (__fastcall* TBoneMorphCompare)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&);
template const C3DSkeletalBoneMorph& __fastcall std::__median(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&, TBoneMorphCompare);
'''
    T['00ad0750']=head('std::__median<QuadricOptimiserInternals::COptimisedVertex::CGroup, bool (__fastcall*)(const CGroup&, const CGroup&)>(a, b, c, comp) -- STLport stl/_algo.c: the middle one of three by the function comp','00ad0750',
    '''// Name: descriptive (no PDB has STLport). The element from its place: lib_3d_quadric_optimiser_internals.obj, where the landed sort helpers 0x00AD08B0 to 0x00AD1DD0 behind it work on CGroup
//   with a comparator of this type (CGroup::CompareWeight 0x00AC6B40). It had a made-up element type before.
''','89 bytes, fastcall, `ret 8`')+MED+d('QUADRIC_COPTIMISEDVERTEX_CGROUP')+'''#include "stlport/fable_containers.h"
#include "engine/QuadricOptimiserTypes.h"

typedef QuadricOptimiserInternals::COptimisedVertex::CGroup TGroup;
typedef bool (__fastcall* TGroupCompare)(const TGroup&, const TGroup&);
template const TGroup& __fastcall std::__median(const TGroup&, const TGroup&, const TGroup&, TGroupCompare);
'''
    T['00496ee0']=head('std::__median<CWideString, NGameComponentHelpers::CCaseInsensitiveStringCompare>(a, b, c, comp) -- STLport stl/_algo.c: the middle one of three wide strings, without regard to case','00496ee0',
    '''// Name: descriptive (no PDB has STLport); the template function in std, as 0x00496FD0 of the same sort. It was a plain function outside std before. Caller: __introsort_loop 0x00497740.
// Callees: CWideString::GetAsCharArray 0x0099AF10, _wcsicmp 0x00F3FB84; the comparator is expanded five times.
''','175 bytes, fastcall, `ret 8`',more='')+MED+d('CCHARSTRING CWIDESTRING')+'''#include "fable_string.h"
#include "engine/NGameComponentHelpers_CCaseInsensitiveStringCompare.h"

typedef NGameComponentHelpers::CCaseInsensitiveStringCompare TCompare;
inline bool TCompare::operator()(const CWideString& a, const CWideString& b) const { return _wcsicmp(a.GetAsCharArray(), b.GetAsCharArray()) < 0; }
template const CWideString& __fastcall std::__median(const CWideString&, const CWideString&, const CWideString&, TCompare);
'''
    t=open(W+'rebuild/src/compiled/'+src('00497740')).read()
    for a,b in (('const CWideString& __fastcall __median(const CWideString& a, const CWideString& b, const CWideString& c, TCompare comp);  // 0x00496EE0','namespace std {\ntemplate <class _Tp, class _Compare>\nconst _Tp& __fastcall __median(const _Tp& a, const _Tp& b, const _Tp& c, _Compare comp);  // 0x00496EE0\n}'),
        ('CWideString(__median(*first,','CWideString(std::__median(*first,')): assert t.count(a)==1,a; t=t.replace(a,b)
    T['00497740']=t
    return T
import os; W=os.environ['W'].rstrip('/')+'/'
