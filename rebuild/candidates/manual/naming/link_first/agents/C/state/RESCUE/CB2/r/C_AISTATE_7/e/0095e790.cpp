// CAIStateGroup_BoastingCrowdMember::IsRunnable() -- the live hero runs a boasting crowd (interface 0x73) whose current group is active (state not 0 or 10) and accepts this creature: target the group's boaster
// Leaf: ?IsRunnable@CAIStateGroup_BoastingCrowdMember@@MAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retry 10b (combined getter sweep, FIXES B-15): the player manager and the brain's creature are read through inline getters (`g_pEngine->GetPlayerManager()`, `PBrain->GetCreature()`); plain member reads give the parked register difference.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095E790, length 209 bytes (+ int3 padding).
// Callees: CPlayerManager::GetMainPlayer @ 0x00449970 on the singleton 0x013B86A0's +0x1c, CPlayer::GetPControlledCreature @ 0x00487DC0,
// CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (type 0x73 = word 3 bit 19),
// CTCBoastingCrowdControl::GetCrowdGroup(CThing*, CCrowdGroup**) @ 0x00783730, the group's virtual slot 28 (+0x70),
// CIntelligentPointer<..>::CIntelligentPointer(CThing*) @ 0x004A96F0 and ::operator= @ 0x004A9760 (out of line in this TU),
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10.
// Shape: out-parameter GetInterface (component in eax), the group out-pointer is the first frame word; the pointer
// assignment goes through a named local (retail re-forms its address with `lea`).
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
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CROWD_STATE_PASS33
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCBoastingCrowdControl.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"
#include "engine/CAIStateGroup_BoastingCrowdMember.h"

// ?IsActive@CTCCreatureGroupBoastingCrowd@@QBE_NXZ (both PDBs, public), expanded here.
inline bool CTCCreatureGroupBoastingCrowd::IsActive() const { return CrowdState != EBCS_OFFLINE && CrowdState != EBCS_HERO_ATTACKED_CROWD; }

bool CAIStateGroup_BoastingCrowdMember::IsRunnable()
{
    CThingPlayerCreature* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCCreatureGroupBoastingCrowd* group;
    CTCBoastingCrowdControl* crowd;
    if (hero && !hero->IsDead() && hero->GetTC(TCI_BOASTING_CROWD_CONTROL, &crowd)) {
        if (crowd->GetCrowdGroup(*hero, &group) && group->IsActive() && group->AddNewMember(&GetCreature())) {
            CIntelligentPointer<CThing> boaster(&group->GetParentThing());
            PCrowdThing = boaster;
            return true;
        }
    }
    return false;
}
