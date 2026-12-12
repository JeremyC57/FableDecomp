// Leaf: ?IsRunnable@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@UAE_NXZ
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_GUARD_PLAYER_WEAPON_PASS32
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_DEFAULT_SQUARE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_GFWORLD3DDISTANCE_SMALLER_DECL
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "fable_string.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_MinionGuardReactToPlayerWithWeapon.h"

#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/GFWorldDistance.h"

#include "engine/CTCVillageMember.h"

bool CAIStateGroup_MinionGuardReactToPlayerWithWeapon::IsRunnable()
{
    CTCVillageMember* ptc_village_member;
    if (GetCreature().GetTC(&ptc_village_member) && ptc_village_member->GetPVillage()) {
        if (Player == 0) {
            NumberOfTimesPlayerTold = 0;
            FrameLastToldPlayer = 0;
            Player = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
        } else if (NumberOfTimesPlayerTold > 0) {
            if (GetWorld().GetFrame() - FrameLastToldPlayer > CMainGameComponent::GetConstantFPS() * 120) {
                --NumberOfTimesPlayerTold;
                FrameLastToldPlayer = PeekWorld().GetFrame();
            }
        }
        if (IS_THING_ALIVE(Player) && IsPlayerCarryingWeapon()) {
            CTCPerceiveThing* ptc_perceive = 0;
            if (GetCreature().GetTC(TCI_PERCEIVE_THING, &ptc_perceive) && ptc_perceive->IsPlayerLineOfSight()) {
                if (GFWorld2DDistanceSmallerThan(GetCreature().GetPos(), Player->GetPos(), 15.0f, false))
                    return true;
            }
        }
    }
    return false;
}
