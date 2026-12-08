// CWorld::EATempWorldEventForWhateverYouWant(const CGameEvent*) -- the developers' scratch world event: with the dummy debug bool
// set, kill every AI creature; then, for a living hero, spawn a CREATURE_HORNET_01 at a random "ArenaSpawn" marker and move it to a
// nearby wander position (radius 0.8 to 1.0)
// Leaf: ?EATempWorldEventForWhateverYouWant@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062CBB0, 673 bytes, thiscall, `ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ?EATempWorldEventForWhateverYouWant@CWorld@@QAEXPBVCGameEvent@@@Z (FableWin debug world_event.obj).
// Callees: GetAllThings<CThingAICreature, vector<CThingAICreature*>, CThingFilter_None> 0x0052B270 / <CThingMarker,
//   vector<CThingMarker*>, CThingFilter_HasScriptName> 0x0062E840 (both out of line), CThing::GetPos 0x004C73D0 / Kill 0x004C9B80,
//   CPlayerManager::GetMainPlayer 0x00449970, CPlayer::GetPControlledCreature 0x00487DC0, CWorld::GetWorldSeed 0x0049D810, GFROR13
//   0x00497890 (the inline GFRandom), CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, CThingAICreature::Create 0x00833800,
//   CVectorMap LowerBound const 0x004365B0 (the inline PeekTC), GFFloatRandom 0x004978A0, CTCCreatureNavigation::GetNearbyWanderPosition
//   0x006CB6E0, CTCPhysicsBase::ResetPosition (vtable +0x7C), CCharString 0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0, free 0x00BFEA14.
// Global: 0x013B83C4 = GDummyBool (Ego_d carved ?GDummyBool@@3_NA, one PDB; the address by layout: GDummyInt1 0x013B83B8 /
//   GDummyInt2 0x013B83BC are landed, GDummyInt3 0x013B83C0, then the bool; read only here, never written: descriptive_names line).
// Shape: GFFloatRandom's range is pushed as 0x3E4CCCCC (= 1.0f - 0.8f folded in float, not 0.2f's 0x3E4CCCCD) and 0.8f is added.
//   Both GetPos calls whose results are unused (the killed creatures', the hero's) are in retail (DEBT).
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
#include "engine/CThing.h"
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
        std::vector<CThingAICreature*> ais;
        PeekThingSearchTools().GetAllThings<CThingAICreature>(CThingFilter_None(), ais);
        for (std::vector<CThingAICreature*>::iterator it = ais.begin(); it != ais.end(); ++it) {
            CThingAICreature* ai = *it;
            ai->GetPos();
            ai->Kill(true);
        }
    }
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        hero->GetPos();
        std::vector<CThingMarker*> markers;
        PeekThingSearchTools().GetAllThings<CThingMarker>(CThingFilter_HasScriptName("ArenaSpawn"), markers);
        long count = markers.size();
        if (count != 0) {
            C3DVector pos = markers[GFRandom(count, GetWorldSeed())]->GetPos();
            long def_index = DefinitionManager->GetDefGlobalIndexFromName("CREATURE_HORNET_01");
            CThingAICreature* creature = CThingAICreature::Create(def_index, pos, 4, CThingAICreatureInit());
            const CTCCreatureNavigation* navigation;
            if (creature && !creature->IsDead() && creature->PeekTC(&navigation)) {
                float radius = GFFloatRandom(1.0f - 0.8f, GetWorldSeed()) + 0.8f;
                C3DVector wander;
                if (navigation->GetNearbyWanderPosition(creature->GetPos(), radius, wander, false))
                    creature->GetPhysicsTC()->ResetPosition(wander);
            }
        }
    }
}
