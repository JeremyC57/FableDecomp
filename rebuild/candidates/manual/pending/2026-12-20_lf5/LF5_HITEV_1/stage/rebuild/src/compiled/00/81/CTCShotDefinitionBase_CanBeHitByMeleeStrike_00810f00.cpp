// NEntityEvents::CEventHitBase::IsKnockDown() const -- the hit parameters' KnockDown flag
// Leaf: ?IsKnockDown@CEventHitBase@NEntityEvents@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00810F00: `mov eax,[ecx+8] ; mov al,[eax+1Ah] ; ret` (PHitParams +0x08 -> CHitParameters::KnockDown +0x1A).
// Name evidence: Ego_r.pdb 0x00807020 + FableWin.pdb 0x025A7CE0 ?IsKnockDown@CEventHitBase@NEntityEvents@@QBE_NXZ (Ego_r donor order IsKnockDown / IsDecapitate =
//   retail 0x00810F00 / 0x00810F10); retail symbol map P1 (ref); the landed callers 0x0094E480 / 0x00970190 bind this spelling (census).
//   Was a made-up `CanBeHitByMeleeStrike` view (a generated body-shape label that collides with the real
//   NThingShot::CTCShotDefinitionBase::CanBeHitByMeleeStrike 0x007BEFA0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_HITFLAGS
#include "engine/CThing.h"                     // CIntelligentPointer<CThing> members of CHitParameters need the complete CThing
#include "engine/CCountedPointer.h"
#include "engine/NEntityEvents_CEventHitBase.h"

bool NEntityEvents::CEventHitBase::IsKnockDown() const
{
    return PHitParams->IsKnockDown();
}
