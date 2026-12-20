// NEntityEvents::CIsHitEventHitByExplosion::operator()(const CEventHitBase* pevent) const -- the hit event's parameters are an explosion strike
// Leaf: ??RCIsHitEventHitByExplosion@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00810F60: `mov eax,[esp+4] ; mov ecx,[eax+8] ; call 0x008688F0` (CHitParameters::IsExplosionStrike) `; ret 4`.
// Name evidence: Ego_r.pdb 0x00807080 + FableWin.pdb 0x025A7730 ??RCIsHitEventHitByExplosion@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z; Ego_r
//   places it 0x10 before ??RCIsHitEventHitByShot@ (0x00807090), as retail 0x00810F60 / 0x00810F70. The landed binder 0x0094E530
//   (CTCEntityEvents::GetEvent<CEventHitBy, CFilter_Bind2<CIsEventCreatedAfter, CIsHitEventHitByExplosion> >) calls it.
//   Was the stand-in `Cons_val` (a propagated STL label shared with 0x00810F70: a strong duplicate).
// Body: PHitParams (CCountedPointer<CHitParameters>, +0x08; its Data word at +0) ->IsExplosionStrike() 0x008688F0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITBYEXPLOSION
#include "engine/CThing.h"                     // CIntelligentPointer<CThing> members of CHitParameters need the complete CThing
#include "engine/CCountedPointer.h"
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/NEntityEvents_EventFilters.h"

bool NEntityEvents::CIsHitEventHitByExplosion::operator()(const CEventHitBase* pevent) const
{
    return pevent->PHitParams->IsExplosionStrike();
}
