// NEntityEvents::CIsHitEventHitByShot::operator()(const CEventHitBase* pevent) const -- the hit event's parameters are a shot strike
// Leaf: ??RCIsHitEventHitByShot@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00810F70: `mov eax,[esp+4] ; mov ecx,[eax+8] ; call 0x008688C0` (CHitParameters::IsShotStrike) `; ret 4`.
// Name evidence: Ego_r.pdb 0x00807090 + FableWin.pdb 0x025A7760 ??RCIsHitEventHitByShot@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z, declared by
//   engine/NEntityEvents_EventFilters.h; the landed callers 0x007DE2E0 and 0x0096BAC0 already bind this spelling at 0x00810F70 (census).
//   Was the stand-in `Cons_val` (shared with 0x00810F60: a strong duplicate) calling the undefined `cons_helper_008688c0`; the callee is
//   the landed 0x008688C0 ?IsShotStrike@CHitParameters@@QBE_NXZ.
// Body: PHitParams (CCountedPointer<CHitParameters>, +0x08; its Data word at +0) ->IsShotStrike() 0x008688C0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#include "engine/CThing.h"                     // CIntelligentPointer<CThing> members of CHitParameters need the complete CThing
#include "engine/CCountedPointer.h"
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/NEntityEvents_EventFilters.h"

bool NEntityEvents::CIsHitEventHitByShot::operator()(const CEventHitBase* pevent) const
{
    return pevent->PHitParams->IsShotStrike();
}
