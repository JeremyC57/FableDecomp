// CAIStateGroup_GameMaster::InitStateGroup(const CWorld& world, CThingAICreature& creature) -- runs the go-to-pub initialisation, then resets the react timer, the follow flag and the pub pointer
// Leaf: ?InitStateGroup@CAIStateGroup_GameMaster@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094C7E0, length 102 bytes (+ int3 padding), `ret 8`.
// Callees: CAIStateGroup_GoToPub::InitStateGroup @ 0x00947DB0 (the base implementation, both arguments forwarded),
// CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor @ 0x00A01B10/90/50/0x00A01C10.
// Shape: base call first (arguments loaded before `push esi`), then TimeNextReactToPlayer (+0xa8) and
// WasAllowedToFollowPlayer (+0xac) cleared with immediates, then `PPub = 0;`: a
// CIntelligentPointer<CThingBuilding> temporary (vtable 0x01244344), the inline operator= and the
// base destructor.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_OVERRIDES
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_GameMaster.h"

void CAIStateGroup_GameMaster::InitStateGroup(const CWorld& world, CThingAICreature& creature)
{
    CAIStateGroup_GoToPub::InitStateGroup(world, creature);
    TimeNextReactToPlayer = 0;
    WasAllowedToFollowPlayer = false;
    PPub = 0;
}
