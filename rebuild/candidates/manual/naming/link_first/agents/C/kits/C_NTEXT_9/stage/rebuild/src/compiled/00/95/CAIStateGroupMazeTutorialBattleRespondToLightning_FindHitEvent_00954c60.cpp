// CAIStateGroup_MazeTutorialBattleRespondToLightning::FindHitEvent() -- true when the creature's entity-event component holds an event of type 0x1b created after FrameOfLastHit
// Leaf: ?FindHitEvent@CAIStateGroup_MazeTutorialBattleRespondToLightning@@IAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00954C60, length 105 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound const @ 0x004365B0 (the const instantiation of the inlined interface lookup, type
// 0x42 = CTCEntityEvents, `test byte ptr [eax+28h],4`), CTCEntityEvents::HasEvent<NEntityEvents::
// CIsEventOfTypeCreatedAfter>(const CIsEventOfTypeCreatedAfter&) @ 0x00956650.
//
// Shape: `if (GetInterface(&events, 0x42)) { if (events->HasEvent(CIsEventOfTypeCreatedAfter(EVENT_HIT_BY_SPECIAL_ABILITY,
// FrameOfLastHit))) return true; } return false;` -- the predicate temporary {type, frame} is built in the
// lookup key's frame slot (8-byte frame: key and predicate share it), the nested form keeps `mov al,1` before
// the shared `xor al,al` tail. PDB: FrameOfLastHit +0x20.
// The class comes from its engine header.
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLERESPONDTOLIGHTNING_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLERESPONDTOLIGHTNING_FINDHITEVENT
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENT_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCBoss.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_MazeTutorialBattleRespondToLightning.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/CTCEntityEvents.h"

namespace NEntityEvents {
class CIsEventOfTypeCreatedAfter { public:
    EEventType Type;
    long       WorldFrame;
    CIsEventOfTypeCreatedAfter(EEventType type, long world_frame) : Type(type), WorldFrame(world_frame) { }
};
}

bool CAIStateGroup_MazeTutorialBattleRespondToLightning::FindHitEvent()
{
    const CTCEntityEvents* events;
    if (GetCreature().PeekTC(TCI_ENTITY_EVENTS, &events)) {
        if (events->HasEvent(NEntityEvents::CIsEventOfTypeCreatedAfter(NEntityEvents::EVENT_HIT_BY_SPECIAL_ABILITY, FrameOfLastHit)))
            return true;
    }
    return false;
}
