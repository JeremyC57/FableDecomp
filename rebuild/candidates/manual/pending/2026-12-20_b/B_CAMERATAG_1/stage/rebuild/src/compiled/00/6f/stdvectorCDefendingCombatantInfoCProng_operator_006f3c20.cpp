// std::vector<CProng>::operator= -- STLport 4.6: copy the prongs of x, reusing the storage when it is large enough
// Leaf: ??4?$vector@VCProng@CDefendingCombatantInfo@@V?$allocator@VCProng@CDefendingCombatantInfo@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F3C20, 325 bytes, thiscall, `ret 4`.
// Element: CDefendingCombatantInfo::CProng, 28 bytes, the element of CCombatRing::Prongs (Ego_r.pdb, FableWin.pdb): Blocked +0x00, Prong +0x01 (byte-packed),
//   ProngBlockageTimer +0x10, POccupier +0x14.
// Callers: CCombatRing::operator= 0x006F41E0 and the CCombatRing __copy 0x006F4470.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x006F14A0, __copy 0x006F0640, _Destroy 0x006F2B00.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"

template std::vector<CDefendingCombatantInfo::CProng>& std::vector<CDefendingCombatantInfo::CProng>::operator=(const std::vector<CDefendingCombatantInfo::CProng>&);
