// std::_Destroy<CProng*> -- STLport 4.6: run the destructor of every prong in [first, last)
// Leaf: ??$_Destroy@PAVCProng@CDefendingCombatantInfo@@@std@@YIXPAVCProng@CDefendingCombatantInfo@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F2B00, 34 bytes, `__fastcall`, plain `ret`.
// Element: CDefendingCombatantInfo::CProng, 28 bytes, the element of CCombatRing::Prongs (Ego_r.pdb, FableWin.pdb): Blocked +0x00, Prong +0x01 (byte-packed),
//   ProngBlockageTimer +0x10, POccupier +0x14.
// Callee: ~CBaseIntelligentPointer 0x00A01C10 on POccupier.
// Caller: vector<CProng>::operator= 0x006F3C20.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"
typedef CDefendingCombatantInfo::CProng TProng;
template void __fastcall std::_Destroy<TProng*>(TProng*, TProng*);
