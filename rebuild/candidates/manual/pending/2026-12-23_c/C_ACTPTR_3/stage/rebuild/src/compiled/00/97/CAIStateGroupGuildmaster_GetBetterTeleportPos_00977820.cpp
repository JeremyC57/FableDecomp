// CAIStateGroup_Guildmaster::GetBetterTeleportPos(C3DVector&) -- the living teleport marker that is nearest to the enemy, nearer than the creature itself, more than
//   8 away and not the last one used
// Leaf: ?GetBetterTeleportPos@CAIStateGroup_Guildmaster@@IAE_NAAVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00977820, 374 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CThing::GetPos 0x004C73D0. GFGetWorld2DDistance is expanded in place.
// Class table in the object: CIntelligentPointer<CThing> 0x01238C6C, of the pointer value that an assignment makes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER
#define FABLE_RETAIL_GFGETWORLD2DDISTANCE_X_FIRST
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/GFWorldDistance.h"
#include "engine/CAIStateGroup_Guildmaster.h"

bool CAIStateGroup_Guildmaster::GetBetterTeleportPos(C3DVector& pos)
{
    CThing* best = 0;
    float best_distance = GFGetWorld2DDistance(GetCreature().GetPos(), PEnemy->GetPos());
    for (std::vector<CIntelligentPointer<CThing> >::iterator marker = TeleportMarkers.begin(); marker != TeleportMarkers.end(); ++marker) {
        if (IS_THING_ALIVE(*marker)) {
            float distance = GFGetWorld2DDistance(PEnemy->GetPos(), (*marker)->GetPos());
            if (distance < best_distance && distance > 8.0f) {
                best_distance = distance;
                best = marker->Get();
            }
        }
    }
    if (IS_THING_ALIVE(best) && best != PLastTeleportMarker.Get()) {
        pos = best->GetPos();
        PLastTeleportMarker = best;
        return true;
    }
    return false;
}
