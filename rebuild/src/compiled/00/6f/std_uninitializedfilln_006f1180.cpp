// std::__uninitialized_fill_n for CDefendingCombatantInfo::CProng -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAVCProng@CDefendingCombatantInfo@@IV12@@std@@YIPAVCProng@CDefendingCombatantInfo@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F1180, 113 bytes, `ret 8` (/Gr: first in ecx -> ebp as `cur`, n in edx spilled
//   to the pushed-ecx slot and counted down there; &x and the empty __false_type tag reference on the stack).
// Caller: 0x006F3F96 in the vector<CDefendingCombatantInfo::CProng> insert helper 0x006F3F00 (28-byte stride; catalog
//   "std::vector::_Insert_range_fill_28byte").
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90;
//   CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8 stored after the base constructor.
// Layout (Ego_r.pdb CDefendingCombatantInfo::CProng, 28 bytes; as the landed __uninitialized_copy 0x006F14A0): Blocked
//   bool +0x00, Prong C3DVector +0x01 (C3DVector is 1-aligned in this module: pack(1)), ProngBlockageTimer +0x10,
//   POccupier CIntelligentPointer<CThingCreatureBase> +0x14.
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
template CProng* __fastcall std::__uninitialized_fill_n<CProng*,unsigned int,CProng>(CProng*, unsigned int, const CProng&, const std::__false_type&);
