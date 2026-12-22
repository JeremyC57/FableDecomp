// std::__copy<const CProng*, CProng*, int> -- STLport 4.6 random-access copy: assign (last - first) prongs in order, return the advanced result
// Leaf: ??$__copy@PBVCProng@CDefendingCombatantInfo@@PAV12@H@std@@YIPAVCProng@CDefendingCombatantInfo@@PBV12@0PAV12@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F0640, 112 bytes, `__fastcall` (first in ecx, last in edx), `ret 0Ch`.
// Element: CDefendingCombatantInfo::CProng, 28 bytes, the element of CCombatRing::Prongs (Ego_r.pdb, FableWin.pdb): Blocked +0x00, Prong +0x01 (byte-packed),
//   ProngBlockageTimer +0x10, POccupier +0x14.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, SetPItem 0x00A01B90.
// Caller: vector<CProng>::operator= 0x006F3C20.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"
typedef CDefendingCombatantInfo::CProng TProng;
template TProng* __fastcall std::__copy<const TProng*, TProng*, int>(const TProng*, const TProng*, TProng*, const std::random_access_iterator_tag&, int*);
