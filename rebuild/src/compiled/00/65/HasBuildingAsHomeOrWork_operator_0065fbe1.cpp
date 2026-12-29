// HasBuildingAsHomeOrWork::operator()(const CIntelligentPointer<CThingAICreature>& creature) const -- true when the creature is alive and its home building (+0x168), else its work building (+0x170), is the held building
// Leaf: ??RHasBuildingAsHomeOrWork@@QBE_NABV?$CIntelligentPointer@VCThingAICreature@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065FBE1, 74 bytes (`ret 4`, bool in al), size-optimised.
// Callees: IS_THING_ALIVE<CIntelligentPointer<CThingAICreature> > 0x004AB8F0 (__fastcall), CBaseIntelligentPointer::GetPItem 0x00A01B50 (four times: creature, home;
//   creature, work).
// Body: the size-mode instance of the shared engine/HasBuildingAsHomeOrWork.h (switch _SIZE_INSTANCE); this row is its home.
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_HASBUILDINGASHOMEORWORK_PASS26
#define FABLE_RETAIL_HASBUILDINGASHOMEORWORK_SIZE_INSTANCE_PASS26
#define FABLE_RETAIL_HASBUILDINGASHOMEORWORK_INLINE
#include "engine/CThingAICreature.h"
#include "engine/HasBuildingAsHomeOrWork.h"

// Fidelity: scaffolding, not retail: never called. Taking the address makes VC7.1 emit the inline function.
namespace {
typedef bool (HasBuildingAsHomeOrWork::*TPredicate)(const CIntelligentPointer<CThingAICreature>&) const;
TPredicate Address() { return &HasBuildingAsHomeOrWork::operator(); }
}
