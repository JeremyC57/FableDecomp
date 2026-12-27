// CAIStateGroup_TavernServer::InitStateGroup(const CWorld&, CThingAICreature&) -- caches the creature's walk speed, clears the jug, bar, table, pub and tankard pointers and the serving, bar and action point indices
// Leaf: ?InitStateGroup@CAIStateGroup_TavernServer@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00966930, length 352 bytes (`ret 8`, an `and esp,-8` aligned frame); slot 13 of the class table 0x0128CD14. Name: Ego_r.pdb, FableWin.pdb, Ego_d.pdb.
// Callees: the creature's virtual slot 79 (+0x13C), CThingCreatureBase::GetMaxWalkingSpeed(const C3DVector&); CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor
//   0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10 (temporaries: CIntelligentPointer<CThingObject> 0x0125A858, CIntelligentPointer<CThingBuilding> 0x01244344).
// Class (account C, 2026-12-26): engine/CAIStateGroup_TavernServer.h with typed members and the class's own virtual functions; before, a local class held it.
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_OVERRIDES
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_TavernServer.h"

void CAIStateGroup_TavernServer::InitStateGroup(const CWorld& world, CThingAICreature& creature)
{
    C3DVector direction(0.0f, 0.0f, 0.0f);
    AverageWalkSpeed = GetCreature().GetMaxWalkingSpeed(direction);
    PJug = CIntelligentPointer<CThingObject>(0);
    PBar = CIntelligentPointer<CThingObject>(0);
    PTable = CIntelligentPointer<CThingObject>(0);
    PPub = CIntelligentPointer<CThingBuilding>(0);
    PTankard = CIntelligentPointer<CThingObject>(0);
    ServingActionPointIndex = -1;
    BarActionPointIndex = -1;
    ActionPointIndex = -1;
}
