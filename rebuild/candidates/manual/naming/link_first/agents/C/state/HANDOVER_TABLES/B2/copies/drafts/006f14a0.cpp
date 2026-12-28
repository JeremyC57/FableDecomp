// std::__uninitialized_copy<const CProng*, CProng*> -- STLport 4.6: copy-construct each prong into raw memory, return the advanced result
// Leaf: ??$__uninitialized_copy@PBVCProng@CDefendingCombatantInfo@@PAV12@@std@@YIPAVCProng@CDefendingCombatantInfo@@PBV12@0PAV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F14A0, 131 bytes, `__fastcall`, `ret 8`.
// Element: CDefendingCombatantInfo::CProng, 28 bytes, the element of CCombatRing::Prongs (Ego_r.pdb, FableWin.pdb): Blocked +0x00, Prong +0x01 (byte-packed),
//   ProngBlockageTimer +0x10, POccupier +0x14.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90. Vtable: 0x0123E7D8.
// Callers: vector<CProng>::operator= 0x006F3C20 and the copy constructor 0x006F20A0, both from const iterators; the overflow 0x006F3F00 calls the
//   non-const instance 0x006F10F0, which has the same body.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // ??_G 0x004D6915 is size code in Fable.exe, this unit is speed code
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"
typedef CDefendingCombatantInfo::CProng TProng;
template TProng* __fastcall std::__uninitialized_copy<const TProng*, TProng*>(const TProng*, const TProng*, TProng*, const std::__false_type&);
