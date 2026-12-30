// CAIStateGroup_ServeFood::MakeFood(pos, owner) -- create an OBJECT_VILLAGE_TAVERN_APPLE at the position for the main player, give it the created-entity and owned-entity components (both for the owner) and return it
// Leaf: ?MakeFood@CAIStateGroup_ServeFood@@IAEPAVCThingObject@@ABVC3DVector@@PAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00923510.
// Name: Ego_r.pdb and FableWin.pdb (protected, returns CThingObject*).
// Callees: CAIStateGroupBase::GetWorld 0x008FCFC0 and PeekPlayerManager 0x008FCF80, CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410,
//   CPlayerManager::GetMainPlayer 0x00449960, CThingObject::Create 0x00703210, CThing::AddTC 0x004C9D60, CVectorMap::LowerBound 0x0040F020,
//   CTCOwnedEntity::SetPOwner 0x007E8590; CTCCreatedEntity::SetPCreator is expanded (the pointer vtable is 0x01237F1C).
// Model: shared headers; the group is engine/CAIStateGroup_ServeFood.h with the typed members of Ego_r.pdb.
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCTAVERNTABLE_SEATS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTHING_CREATEDBYOWNER
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_GETNUMBER
#define FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_MEMBERS
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CAIBrain.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCTavernTable.h"
#include "engine/CAIStateGroup_ServeFood.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCCreatedEntity.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CWorld.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"

CThingObject* CAIStateGroup_ServeFood::MakeFood(const C3DVector& pos, CThing* owner)
{
    long def_index = GetWorld().PeekDefinitionManager().GetDefGlobalIndexFromName("OBJECT_VILLAGE_TAVERN_APPLE");
    long player = PeekPlayerManager().GetMainPlayer().GetNumber();
    CThingObject* food = CThingObject::Create(def_index, pos, player, 0, 0, "");
    food->SetAsCreatedByOwnerThingCreation(true);
    food->AddTC("CTCCreatedEntity", false, 0);
    CTCCreatedEntity* created;
    food->GetTC(TCI_CREATED_ENTITY, &created);
    created->SetPCreator(*owner);
    food->AddTC("CTCOwnedEntity", false, 0);
    CTCOwnedEntity* owned;
    food->GetTC(TCI_OWNED_ENTITY, &owned);
    owned->SetPOwner(owner);
    return food;
}
