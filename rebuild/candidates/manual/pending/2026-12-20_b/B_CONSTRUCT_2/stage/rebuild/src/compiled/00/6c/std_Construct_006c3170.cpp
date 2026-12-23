// std::_Construct<T, T>(T*, const T&), T = std::pair<const CCharString, CCountedPointer<C3DSkeletalMorphTarget> > -- STLport 4.6 _construct.h: null-tested placement copy of the morph-target map node value: name string and counted pointer
// Leaf: ??$_Construct@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C3170, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: stands between the iterator and the _M_find / _M_insert members of map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> > (0x006C3090, 0x006C31B0). It was modelled as CMeshBankManager::CMeshDataBankInfo (same bytes).
// Name: no PDB lists this instance; spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DSkeletalMorph.h"
#include "stlport/fable_containers.h"
typedef std::pair<const CCharString, CCountedPointer<C3DSkeletalMorphTarget> > Value;
template void __fastcall std::_Construct(Value*, const Value&);
