// NEntityEvents::CIsEventOfType::operator()(const CEventBase* event) const -- true when the event's type (CEventBase::GetType, slot 1) is the filter's Type
// Leaf: ??RCIsEventOfType@NEntityEvents@@QBE_NPBVCEventBase@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C4560, 23 bytes: `push esi ; mov esi,ecx ; mov ecx,[esp+8] ; mov eax,[ecx] ; call [eax+4] ;
//   sub eax,[esi] ; neg eax ; sbb eax,eax ; inc eax ; pop esi ; ret 4`. No direct callers (used through inlined event-list templates).
// Identity (LF21, LF21_ISEVTYPE_1): the body compares the argument's slot-1 virtual with the 4-byte value at this+0. Slot 1 of
//   NEntityEvents::CEventBase is GetType (engine/NEntityEvents_CEventCreatureCharging.h; retail CEventBase vtable 0x0124F2C4 slot 1), and
//   CIsEventOfType (Ego_r.pdb: EEventType Type +0) is the filter of that shape; FableWin.pdb ?operator() spelling
//   ??RCIsEventOfType@NEntityEvents@@QBE_NPBVCEventBase@1@@Z (one PDB, used as proven). It is not a CThing filter: CThing's slot 1 is
//   CBaseObject::Validate (void).
// Was ??RCThingFilter_AICreatureHasProperty@@QBE_NABVCThingAICreature@@@Z: that agree_pdb came from byte-similarity propagation off
//   0x006A75D0 (the real CThingFilter_AICreatureHasProperty::operator(), slot 48 GetAIProperty), so it was wrong; 0x006A75D0 keeps the name.
// Model: engine/NEntityEvents_EventFilters.h (FABLE_RETAIL_VILLAGER_INTERACTION_EVENT: the in-class operator()).
// Fidelity: scaffolding, not retail. The helper below takes the member's address so this TU emits the in-class operator() (a pick-any
//   COMDAT, GOTCHAS nf88 / nf387).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#include "engine/NEntityEvents_EventFilters.h"
namespace {
typedef bool (NEntityEvents::CIsEventOfType::*IsEventOfTypeFn)(const NEntityEvents::CEventBase*) const;
IsEventOfTypeFn GetIsEventOfType() { return &NEntityEvents::CIsEventOfType::operator(); }
}
