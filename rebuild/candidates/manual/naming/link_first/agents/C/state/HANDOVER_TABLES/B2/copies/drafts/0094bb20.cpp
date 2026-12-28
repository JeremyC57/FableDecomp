// CAIStateGroup_MinionHawkingFromStall::Update() -- walk to the stall (1.5m), shout the shop's hawking speech at it and pick up a new customer; schedule the next hawk 75..149 frames ahead and terminate
// Grade: RELOCATION_MATCH -- the presence test reads the bit word into a local and shifts it (`mov ecx,[eax+30h] ; shr ecx,10h ; and cl,1`; the masked form narrows to a byte load); the thing's def is a CDefPointer member (+0x70) reached through operator-> on a named shopThing local, which loads it into eax ahead of the holder's address
// Leaf: ?Update@CAIStateGroup_MinionHawkingFromStall@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094BB20, length 384 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x90 = CTCShopKeeper, bit 16 of +0x30 as a
//          bitset::test byte), CTCShopKeeper::GetShopTC @ 0x00798F50 / AcquireNewCustomer @ 0x00799900,
//          CDefClassBase::GetSubDef<...> @ 0x005130A0 on the shop thing's def (+0x04 -> +0x70), CBaseIntelligentPointer
//          ctor/GetPItem/SetPItem (by-value pointers: CIntelligentPointer<const CThing> vtable 0x01237F1C,
//          CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8), CAIStateGroupBase::AIAction_MoveToThingProximity
//          @ 0x0097E380 / AIAction_SpeakAISpeechToTarget @ 0x009812C0, GetPWorld @ 0x008FCFC0, GetPWorldSeed @ 0x008FCFD0,
//          GFROR13 @ 0x00497890, CWorld::GetWorldFrame @ 0x0049D870 (static), Terminate @ 0x008FCF40; the def's virtual
//          slot 1 (destroy on the last release).
// Shared headers (ED2 2026-12-23): the def classes, CTCShopKeeper and the state-group base; GetSubDef<CShopDef> is the shared body, out of line.
//   AIAction_SpeakAISpeechToTarget in the PDB spelling (Ego_r.pdb: protected, EAIActionReturn / EAIActionRepeat).
//   Customer +0x18 (Ego_r.pdb), next hawk frame +0x14 (descriptive); the class has no engine header.
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCSHOPKEEPER_ACQUIRE
#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE   // PLAN3 N2 S2_SIZE2: inline StatGetTypeName, so the GetSubDef<CShopDef> pick-any copy equals the home 0x005130A0 (was a call)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_INTERACTION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUP_WORKBASE_STAYINSHOP
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CTCSHOPKEEPER_CUSTOMER
#define FABLE_RETAIL_CTCSHOP_AVAILABLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWORLD
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAIBrain.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CShopDef.h"
#include "engine/CTCShopKeeper.h"
#include "engine/CAIStateGroup_WorkBase.h"
#include "engine/CWorld.h"
#include "engine/CTCShop.h"
#include "engine/GFRandom.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"

struct CAIStateGroup_MinionHawkingFromStall : CAIStateGroup_WorkBase<CAIStateGroupBase> {
    long NextHawkFrame;                                 // +0x14 (descriptive)
    CIntelligentPointer<CThingCreatureBase> Customer;   // +0x18 (Ego_r.pdb)
    virtual void Update();
};

void CAIStateGroup_MinionHawkingFromStall::Update()
{
    CTCShopKeeper* keeper;
    GetCreature().GetTC(&keeper);
    CThing& shop_thing = keeper->GetShopTC()->GetParentThing();
    CDefPointer<const CShopDef> shop_def;
    shop_thing.PeekBaseDef().GetSubDef(&shop_def);
    unsigned long phrase = shop_def->InitialHawkingPhrase;
    bool reached;
    if (AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, Customer, 1.5f, reached, AI_MOVEMENT_WALKING, true, false, true, true, 0.0f) == 2) {
        AIAction_SpeakAISpeechToTarget((EAIActionRepeat)1, &GetCreature(), Customer, phrase, false, 0x93);
        keeper->AcquireNewCustomer();
    }
    NextHawkFrame = GetWorld().GetFrame() + GFRandom(75, GetPWorldSeed()) + 75;
    Terminate();
}
