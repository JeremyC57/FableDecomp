// std::__uninitialized_copy for CDefendingCombatantInfo::CProng -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAVCProng@CDefendingCombatantInfo@@PAV12@@std@@YIPAVCProng@CDefendingCombatantInfo@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F10F0, length 131 bytes (+ int3 padding), `ret 8`.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90.
// Layout (Ego_r.pdb CDefendingCombatantInfo::CProng, 28 bytes; landed CProng::SetPOccupyingAttacker @ 0x006F17A0):
//   Blocked bool +0x00, Prong C3DVector +0x01 (byte-packed: the C3DVector record has alignment 1), ProngBlockageTimer
//   +0x10, POccupier CIntelligentPointer<CThingCreatureBase> +0x14.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"
typedef CDefendingCombatantInfo::CProng CProng;
template CProng* __fastcall std::__uninitialized_copy<CProng*,CProng*>(CProng*, CProng*, CProng*, const std::__false_type&);
