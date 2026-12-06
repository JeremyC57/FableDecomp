// CThingCreatureBase::IsDemonDoor() const -- the creature's DemonDoor flag (bit 3 of the +0x15D flag byte)
// Leaf: ?IsDemonDoor@CThingCreatureBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FA7F0, 12 bytes: mov al,[ecx+15Dh] ; shr al,3 ; and al,1 ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?IsDemonDoor@CThingCreatureBase@@QBE_NXZ (public, inline in the class). Retail's out-of-line copy exists
//   because CTCInventoryMap::CreateMiniMapMarkers (landed row 0x00603000) takes its address for std::mem_fun_ref.
// Model: engine/CThingCreatureBase.h, the existing opt-in FABLE_RETAIL_CTHINGCREATUREBASE_ISDEMONDOOR (its comment cites this address). No header edit.
// Fidelity: scaffolding, not retail. The helper below takes the member's address, as CreateMiniMapMarkers does, so this TU emits the in-class
//   IsDemonDoor (a pick-any COMDAT, GOTCHAS nf88 / nf387).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISDEMONDOOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
namespace {
typedef bool (CThingCreatureBase::*CreatureFlagFn)() const;
CreatureFlagFn GetIsDemonDoor() { return &CThingCreatureBase::IsDemonDoor; }
}