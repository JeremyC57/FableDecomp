// Link-only dependencies of Update. Tests call WanderWithinTavern directly.
#include <stdlib.h>
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONWANDER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_METHODS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/C3DVector.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroup_TavernServer.h"
#include "engine/CAIBrain.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CThingBuilding.h"
#include "engine/ThingAlive.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCTavernTable.h"
#include "engine/CTCTavernJug.h"


bool CAIStateGroup_TavernServer::WalkToPoint(const C3DVector&,const CRightHandedSet&) { abort(); return false; }
void CTCTavernTable::FreeServingPoint(long) { abort(); }
void CAIStateGroupBase::Terminate() { abort(); }
bool CAIStateGroup_TavernServer::PutDownJug() { abort(); return false; }
bool CAIStateGroup_TavernServer::GetOldJugPoint() { abort(); return false; }
bool CAIStateGroup_TavernServer::FillTankard() { abort(); return false; }
EAIActionReturn CAIStateGroupBase::AIAction_DoNothing() { abort(); return AI_ACTION_NULL; }
bool CAIStateGroupBase::IsStopping() const { abort(); return false; }
bool CAIStateGroup_TavernServer::PickUpJug() { abort(); return false; }
bool CAIStateGroup_TavernServer::GetJug() { abort(); return false; }
bool CAIStateGroup_TavernServer::IsCarryingJug() { abort(); return false; }
bool CAIStateGroup_TavernServer::GetServingPoint() { abort(); return false; }
CTCVillage* CTCVillageMember::GetPVillage() const { abort(); return 0; }
