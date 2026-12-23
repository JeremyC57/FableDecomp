// std::vector<CCombatRing>::push_back(const CCombatRing& x) -- construct at finish, or grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@VCCombatRing@CDefendingCombatantInfo@@V?$allocator@VCCombatRing@CDefendingCombatantInfo@@@std@@@std@@QAEXABVCCombatRing@CDefendingCombatantInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F4930, 87 bytes, `ret 4`.
// Label correction: catalog "CDefendingCombatantInfo_PushBackProng" -> STLport vector<CCombatRing>::push_back.
// Callees: vector<CProng>::vector(const vector&) 0x006F20A0, _M_insert_overflow 0x006F4750 -- given a same-TU noinline
//   STAND-IN body here (not the real grow code; only its call matters) so the empty __false_type temporary shares x's
//   argument slot as in retail.
// Model (2026-12-23): the local container and class stand-ins replaced by stlport/fable_containers.h and engine/CDefendingCombatantInfo.h.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDefendingCombatantInfo.h"
template void std::vector<CDefendingCombatantInfo::CCombatRing>::push_back(const CDefendingCombatantInfo::CCombatRing&);
