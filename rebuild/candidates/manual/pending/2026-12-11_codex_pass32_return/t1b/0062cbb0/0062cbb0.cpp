// CWorld::EATempWorldEventForWhateverYouWant(const CGameEvent*) -- the developers' scratch world event: with the dummy debug bool
// set, kill every AI creature; then, for a living hero, spawn a CREATURE_HORNET_01 at a random "ArenaSpawn" marker and move it to a
// nearby wander position (radius 0.8 to 1.0)
// Leaf: ?EATempWorldEventForWhateverYouWant@CWorld@@QAEXPBVCGameEvent@@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062CBB0, 673 bytes, thiscall, `ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ?EATempWorldEventForWhateverYouWant@CWorld@@QAEXPBVCGameEvent@@@Z (FableWin debug world_event.obj).
// Callees: GetAllThings<CThingAICreature, vector<CThingAICreature*>, CThingFilter_None> 0x0052B270 / <CThingMarker,
//   vector<CThingMarker*>, CThingFilter_HasScriptName> 0x0062E840 (both out of line), CThing::GetPos 0x004C73D0 / Kill 0x004C9B80,
//   CPlayerManager::GetMainPlayer 0x00449970, CPlayer::GetPControlledCreature 0x00487DC0, CWorld::GetWorldSeed 0x0049D810, GFROR13
//   0x00497890 (the inline GFRandom), CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, CThingAICreature::Create 0x00833800,
//   CVectorMap LowerBound const 0x004365B0 (the inline PeekTC), GFFloatRandom 0x004978A0, CTCCreatureNavigation::GetNearbyWanderPosition
//   0x006CB6E0, CTCPhysicsBase::ResetPosition (vtable +0x7C), CCharString 0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0, free 0x00BFEA14.
// Global: GDummyBool at 0x013B83C4. Ego_r PUB32 0003:478980 and FableWin PUB32 0004:510612 name the bool.
//   Both its original load and its position after GDummyInt1 through GDummyInt3 identify the retail global.
// Shape: GFFloatRandom's range is pushed as 0x3E4CCCCC (= 1.0f - 0.8f folded in float, not 0.2f's 0x3E4CCCCD) and 0.8f is added.
//   The FableWin debug record retains the discarded height diagnostic and the hero-centred search box.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGMARKER_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATUREINIT_CTOR_BODY
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C2DBoxI.h"
#include "engine/CThing.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/ThingAlive.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/CThingMarker.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CGameEvent.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/GFRandom.h"
#include "engine/GFFloatRandom.h"

extern bool GDummyBool;                                                    // 0x013B83C4

void CWorld::EATempWorldEventForWhateverYouWant(const CGameEvent* event)
{
    if (GDummyBool) {
        std::vector<CThingAICreature*> aithings;
        GetThingSearchTools().GetAllThings<CThingAICreature>(CThingFilter_None(), aithings);
        for (std::vector<CThingAICreature*>::iterator it = aithings.begin(); it != aithings.end(); ++it) {
            CThingAICreature* ai = *it;
            if (ai->GetPos().Z < 90.0) {
                long a = 0;
            }
            ai->Kill(true);
        }
    }
    CThingPlayerCreature* player_creature = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(player_creature)) {
        C2DBoxI area(player_creature->GetPos().ToC2DCoordI(), 2);
        std::vector<CThingMarker*> things;
        GetThingSearchTools().GetAllThings<CThingMarker>(CThingFilter_HasScriptName("ArenaSpawn"), things);
        long things_size = things.size();
        if (things_size != 0) {
            long index = GFRandom(things_size, GetWorldSeed());
            C3DVector create_pos = things[index]->GetPos();
            long def_index = DefinitionManager->GetDefGlobalIndexFromName("CREATURE_HORNET_01");
            CThingAICreature* creature = CThingAICreature::Create(def_index, create_pos, 4, CThingAICreatureInit());
            if (IS_THING_ALIVE(creature)) {
                const CTCCreatureNavigation* ptc_navigation;
                if (creature->PeekTC(&ptc_navigation)) {
                    const float MINIMUM_DISTANCE_TO_KEEP_FROM_POS = 0.8f;
                    float range = MINIMUM_DISTANCE_TO_KEEP_FROM_POS;
                    float distance_to_keep_within = 1.0f;
                    if (MINIMUM_DISTANCE_TO_KEEP_FROM_POS < distance_to_keep_within)
                        range += GFFloatRandom(distance_to_keep_within - MINIMUM_DISTANCE_TO_KEEP_FROM_POS, GetWorldSeed());
                    C3DVector nearby_pos;
                    if (ptc_navigation->GetNearbyWanderPosition(creature->GetPos(), range, nearby_pos, false))
                        creature->GetPhysicsTC()->ResetPosition(nearby_pos);
                }
            }
        }
    }
}
