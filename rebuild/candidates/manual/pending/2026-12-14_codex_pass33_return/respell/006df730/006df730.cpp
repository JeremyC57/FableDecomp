// Leaf: ??0CCreatureAction_ShowTrophy@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#define FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_USE
#define FABLE_RETAIL_SHOWTROPHY_IMPLICIT_DTOR_PASS33
#include "engine/CCreatureAction_ShowTrophy.h"

CCreatureAction_ShowTrophy::CCreatureAction_ShowTrophy(CThingCreatureBase& creature,
    CThing& trophy, const CCharString& animation, long priority)
    : CCreatureActionBase(creature, -1.0f, 0.95f, GetRandomAnimFromName(creature, animation),
                          CSoundPair(), 100, priority),
      PTrophyBeingShown(&trophy), ShowingTrophyDeedHandle(0), PostedDeed(false)
{
}
