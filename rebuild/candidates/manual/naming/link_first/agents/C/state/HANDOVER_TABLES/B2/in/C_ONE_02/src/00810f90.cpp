// CIsHitEventHasHitByThing::operator()(const SHitEvent* event) -- true when the event's record (+8) still points at a live thing (the intelligent pointer at +0x50, GetPItem @ 0x00A01B50; +0x91 bit 0 clear)
// Leaf: ??RCIsHitEventHasHitByThing@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z
// Naming (R1, 2026-12-24): the self was ??RCIsHitEventHasHitByThing@@QAE_NPBUSHitEvent_00810f90@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00810F90, length 48 bytes.
// Shape: `this` unused, `test byte ptr [eax+91h],1`, `mov al,1` / `xor al,al`, `ret 4`.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/NEntityEvents_CEventHitBase.h"
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
#include "engine/NEntityEvents_EventFilters.h"

bool NEntityEvents::CIsHitEventHasHitByThing::operator()(const CEventHitBase* event) const
{
    CThing* thing = event->PHitParams->GetPThingHitting();
    if (thing && !thing->IsDead())
        return true;
    return false;
}
