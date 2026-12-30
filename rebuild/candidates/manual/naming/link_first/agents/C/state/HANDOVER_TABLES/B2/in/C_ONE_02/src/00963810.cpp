// CAIStateGroup_VersusScorpionKing::FindChargeEvent() -- true while the live target has a CREATURE_CHARGING event
// Leaf: ?FindChargeEvent@CAIStateGroup_VersusScorpionKing@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00963810, length 108 bytes. Its only caller is IsScorpionChargingAtMe 0x00963880.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three calls on PTargetThing, +0x14), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020
// (inside the expanded GetTC), CTCEntityEvents::HasEventOfType @ 0x00811340.
// Shape: the two-exit `mov al,1` / `xor al,al` tail.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_VersusEnemyBase.h"
#include "engine/CAIStateGroup_VersusScorpionKing.h"

bool CAIStateGroup_VersusScorpionKing::FindChargeEvent()
{
    if (PTargetThing.Get() && !PTargetThing.Get()->IsDead()) {
        CTCEntityEvents* events;
        if (PTargetThing.Get()->GetTC(TCI_ENTITY_EVENTS, &events) && events->HasEventOfType(NEntityEvents::EVENT_CREATURE_CHARGING))
            return true;
    }
    return false;
}
