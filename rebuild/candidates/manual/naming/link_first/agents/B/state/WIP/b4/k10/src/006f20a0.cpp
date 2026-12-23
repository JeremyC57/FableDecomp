// std::vector<CProng>::vector(const vector&) -- STLport 4.6: allocate x.size() prongs, then copy-construct them
// Leaf: ??0?$vector@VCProng@CDefendingCombatantInfo@@V?$allocator@VCProng@CDefendingCombatantInfo@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F20A0, 104 bytes, thiscall, `ret 4`.
// Element: CDefendingCombatantInfo::CProng, 28 bytes, the element of CCombatRing::Prongs (Ego_r.pdb, FableWin.pdb): Blocked +0x00, Prong +0x01 (byte-packed),
//   ProngBlockageTimer +0x10, POccupier +0x14.
// Callers: 0x006F3A24, 0x006F4091, 0x006F40D1, 0x006F4121, 0x006F4171, 0x006F47E0, 0x006F4960.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x006F14A0.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"

template std::vector<CDefendingCombatantInfo::CProng>::vector(const std::vector<CDefendingCombatantInfo::CProng>&);
