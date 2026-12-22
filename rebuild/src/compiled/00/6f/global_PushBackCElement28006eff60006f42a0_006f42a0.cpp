// std::vector<CProng>::push_back -- STLport 4.6: append x, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$vector@VCProng@CDefendingCombatantInfo@@V?$allocator@VCProng@CDefendingCombatantInfo@@@std@@@std@@QAEXABVCProng@CDefendingCombatantInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F42A0, 59 bytes, thiscall, `ret 4`.
// Element: CDefendingCombatantInfo::CProng, 28 bytes, the element of CCombatRing::Prongs (Ego_r.pdb, FableWin.pdb): Blocked +0x00, Prong +0x01 (byte-packed),
//   ProngBlockageTimer +0x10, POccupier +0x14.
// Callees: the CProng copy constructor 0x006EFF60, _M_insert_overflow 0x006F3F00.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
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
template void std::vector<CProng>::push_back(const CProng&);
