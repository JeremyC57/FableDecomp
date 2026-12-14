// Leaf: ?Create@CThingPlayerCreature@@SIPAV1@JABVC3DVector@@JABVCThingPlayerCreatureInit@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_CREATE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_CONSTRUCT
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#include "stlport/fable_containers.h"
#include "engine/fable_nscript_forward.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/NProgressDisplay.h"

CThingPlayerCreature* CThingPlayerCreature::Create(long defIndex, const C3DVector& position,
                                                   long playerNumber, const CThingPlayerCreatureInit& init)
{
    CThingPlayerCreature* result = 0;
    CThingPlayerCreature* player = new (false) CThingPlayerCreature;
    if (player && player->ConstructFromParams(defIndex, position, playerNumber, init)) {
        NProgressDisplay::DisplayProgress("CThingPlayerCreature::Create 1", -1.0f, false, false);
        CTCPhysicsBase* physics = player->GetPhysicsTC();
        physics->ConstructFromParams(CTCParamsPhysicsBase(position, CRightHandedSet()));
        if (player->DoActivationSequence())
            result = player;
        NProgressDisplay::DisplayProgress("CThingPlayerCreature::Create 2", -1.0f, false, false);
    }
    return result;
}
