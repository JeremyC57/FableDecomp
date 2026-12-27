import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
fresh('00864d00','0041cfb2','008e8ac0','005b5be6','004da6c8','004dd7ea','00857b70')
ed('00864d00',('CanSeeOrSmellPerceivedThing() const; ','IsThingPerceived() const;            '),('CanSeeOrSmellPerceivedThing','IsThingPerceived'))
ed('0041cfb2',('class CManager {\npublic:','enum ERRORMESSAGE_TYPE { };\nclass CManager {\npublic:'),('ShowErrorMessage(long error)','ShowErrorMessage(ERRORMESSAGE_TYPE error)'))
t,n=rd(path('0041cfb2')); t=t.replace('enum ERRORMESSAGE_TYPE { };\n',''); i=t.index('namespace NUISystem {'); t=t[:i]+'enum ERRORMESSAGE_TYPE { };\n'+t[i:]; wr(path('0041cfb2'),t,n)
# CThingSearchTools::PeekClassList
t,n=rd(path('008e8ac0')); 
t=t.replace('class CWorldMap;\nclass CThingManager;\n','namespace std { template <class _Tp, class _Alloc> class list; }\nclass CClass;\nclass CWorldMap;\nclass CThingManager;\n',1)
t=re.sub(r'public:\n    CThingList\* PeekAllThings\(\) const; .*\n','protected:\n    const std::list<CClass*, std::allocator<CClass*> >& PeekClassList() const;   // 0x0049C770\npublic:\n',t)
t=t.replace('CThingList* things = PeekAllThings();','CThingList* things = (CThingList*)&PeekClassList();'); wr(path('008e8ac0'),t,n)
# map<EClothingSuitPart,long>::operator[]
t,n=rd(path('005b5be6')); t=re.sub(r'struct CSuitPartMap \{.*?\n\};\n','#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY          // operator[] 0x005BBBF3\n#include "stlport/fable_map.h"\n',t,1,re.S)
t=re.sub(r'\n    long SuitPart;  ','\n    EClothingSuitPart SuitPart;',t).replace('CSuitPartMap CurrentClothingSelected;','std::map<EClothingSuitPart, long> CurrentClothingSelected;').replace('class CThingBaseDef : public CDefClassBase','class CThingBaseDef : public CDefClassBase')
i=t.index('class CAppearanceModifierDef'); t=t[:i]+'enum EClothingSuitPart { };\n'+t[i:]; wr(path('005b5be6'),t,n)
# NHitLocations::CHitLocation: the destructor and its deleting form
H='''#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThing.h"
#include "engine/NHitLocations_CHitLocation.h"
'''
wr(path('004da6c8'),'''// NHitLocations::CHitLocation::~CHitLocation() -- release the two def pointers (PArmourDef +0x08, then PDef +0x04)
// Leaf: ??1CHitLocation@NHitLocations@@QAE@XZ
// Retail: Fable.exe @ 0x004DA6C8, 47 bytes; size-optimised module (`and dword ptr [esi+8],0`). No out-of-line callee.
// Name: Ego_r.pdb / FableWin.pdb; the class has no vtable (sizeof 24). Was the made-up ~CHitLocation_004da6c8.
#pragma optimize("s", on)
'''+H+'''
NHitLocations::CHitLocation::~CHitLocation()
{
}
''','\n')
wr(path('004dd7ea'),'''// NHitLocations::CHitLocation::`scalar deleting destructor'(unsigned int) -- the destructor 0x004DA6C8, then operator delete when bit 0 is set; returns this
// Leaf: ??_GCHitLocation@NHitLocations@@QAEPAXI@Z
// Retail: Fable.exe @ 0x004DD7EA, 28 bytes, thiscall, `ret 4`; compiler-generated, non-virtual form.
// Callees: ??1CHitLocation@NHitLocations@@QAE@XZ 0x004DA6C8, operator delete 0x00BFE9BC.
// Was CLandscapeBackgroundPatch::VectorDeletingDtor (a label propagated across identical bodies).
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#pragma optimize("s", on)
'''+H+'''
namespace {
void EmitCHitLocationDeletingDestructor(NHitLocations::CHitLocation* p)
{
    p->~CHitLocation();
}
}
''','\n')
