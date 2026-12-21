// public: struct ThingLList * __thiscall std::vector<struct ThingLList, class std::allocator<struct ThingLList>>::erase(struct ThingLList *, struct ThingLList *)
// Leaf: ?erase@?$vector@UThingLList@@V?$allocator@UThingLList@@@std@@@std@@QAEPAUThingLList@@PAU3@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00529F50; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00522A20 (CThingManager::InitThingTypes) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z.
// Model: the caller 0x00522A20's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCHARSTRING
#include "rebuild_abi.h"
#include "engine/CThingManager.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingVillage.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingObject.h"
#include "engine/CThingSoundEmitter.h"
#include "engine/CThingHolySite.h"
#include "engine/CThingSwitch.h"
#include "engine/CThingTrackNode.h"
#include "engine/CThingMarker.h"
#include "engine/CThingPhysicalSwitch.h"
#include "engine/CThingDeadCreature.h"
#include "engine/CThingNoise.h"
#include "engine/CThing.h"
namespace std {
template<> void vector<CThingTypeInfo>::resize(size_type,const CThingTypeInfo&);
}
template ThingLList * std::vector<ThingLList, std::allocator<ThingLList> >::erase(ThingLList *, ThingLList *);
