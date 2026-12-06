// CGameScriptInterface::EntityTeleportToPosition(const CScriptThing&, const C3DVector&, float, bool, bool) const -- teleport a scripted thing: the hero
//   across maps through a move-hero-to-region game event, otherwise place it directly (snapping a creature onto navigable ground, resetting perception
//   and, for a player character, the camera) and set its facing angle; a carrier's carried objects follow.
// Leaf: ?EntityTeleportToPosition@CGameScriptInterface@@UBEXABVCScriptThing@@ABVC3DVector@@M_N2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089B780, 943 bytes, /GS (cookie 0x0139C8A8, __security_check_cookie 0x00BFE9F9), `ret 0x14`.
// Flags: /GS
// Port (agent BEH31, 2026-12-06; T3 nf437, the family's last row): the row-local CThing_Retail / CThing / CScriptThing / CWorld / CWorldMap /
//   CGameScriptInterface / CGameEvent / component models and their FABLE_FORCEINLINE lookup helpers (FindTC / FindTCPick / GetTC: the nf437
//   COMDATs) replaced by the shared headers, in the form of the landed 0x00890C80 EntityUnsheatheMeleeWeapon (FABLE_RETAIL_CTHING_ORIGINAL_VTABLE):
//   - thing.IsAlive() / GetPThing() / GetPos() are CScriptThing slots 75 / 11 / 6 (engine/CScriptThing.h, FABLE_RETAIL_NSCRIPT).
//   - The four component lookups are CThing::GetTC(id, &p) expanded (FABLE_RETAIL_CTHING_GETTC_EXPANDED; FableWin ??$GetTC@...@CThing@@): the
//     UsingComponents bit tests `[edi+20h]` sign (TCI_NAVIGATION 7), `[edi+24h]` 0x100000 (TCI_PERCEIVE_THING 52) / 0x20000000
//     (TCI_CREATURE_GENERATOR 61), `[edi+28h]` 0x40 (TCI_CARRYING 70), CVectorMap::LowerBound 0x0040F020.
//   - `GetTypeFlags() & 8` then the CThingCreatureBase view (as 0x00890C80): slot 77 (+0x134) is ?IsPlayerCharacter@CThingCreatureBase@@UBE_NXZ (was the
//     local IsCreature); 0x00661EA0 is Ego_r / FableWin ?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z (was the made-up
//     ?SetAsGameStatePersisted@CTeleportThing@@QAEX_N@Z; same run).
//   - CWorld (engine/CWorld.h): GetWorldMap slot 12, DisplayMiniMapOnRegionLoad +0x12F (was AllowRegionLoad), GetGameCamera (+0x34, FableWin inline)
//     and CAIGameCameraBase slot 9 GetCameraManager, HandleMoveHeroToRegionGameEvent 0x0049EAF0; CWorldMap: GetMapNumberAt(const C3DVector&) slot 16
//     (was GetRegionAt), GetRegionNumberMapIsIn 0x004FC190, StartMovePlayerPos 0x00502500 / EndMovePlayerPos 0x005064B0.
//   - CGameEvent (FABLE_RETAIL_CGAMEEVENT_INLINE): AddFloat / AddUBYTE / SetPlayer over AddData 0x009F1760, as the landed 0x005FB4B0.
//   - The physics component call (+0x7C) is CTCPhysicsBase slot 31 ?ResetPosition@CTCPhysicsBase@@UAEXABVC3DVector@@@Z (engine/CTCPhysicsBase.h, PDB
//     slot order; slot 30 is SetPosition), was the local SetPosition at +0x7C.
//   - CGameScriptInterface slot 418 IsCameraInScriptedMode, slot 474 EntitySetFacingAngle (was the local SetThingHeading).
//   - CTCCreatureGenerator +0xA1 is Ego_r's DoNavCheckOnGeneration (was the local Teleported); CTCCarrying::UpdateCarriedObjects 0x006A1D60
//     (engine/CTCCarrying.h, FABLE_RETAIL_CTCCARRYING_UPDATECARRIEDOBJECTS, declaration only).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_SETUPDATEMOVEMENTVECTORTHISFRAME
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATUREGENERATOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_RADII
#define FABLE_RETAIL_CTCCARRYING_UPDATECARRIEDOBJECTS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MOVEHEROTOREGION
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_MOVEPLAYERPOS
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_RESETCAMERA
#define FABLE_RETAIL_CGAMEEVENT_INLINE
#define FABLE_RETAIL_NSCRIPT
#include "engine/CThingCreatureBase.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCCreatureGenerator.h"
#include "engine/CTCCarrying.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/CGameEvent.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::EntityTeleportToPosition(const CScriptThing& thing, const C3DVector& pos, float angle, bool keep_on_ground, bool fade) const
{
    if (!thing.IsAlive())
        return;
    CThing* pthing = thing.GetPThing();
    CWorldMap& world_map = World->GetWorldMap();
    long from_map = world_map.GetMapNumberAt(thing.GetPos());
    long to_map = World->GetWorldMap().GetMapNumberAt(pos);
    long from_region = World->GetWorldMap().GetRegionNumberMapIsIn(from_map);
    long to_region = World->GetWorldMap().GetRegionNumberMapIsIn(to_map);
    if (to_region <= 0)
        return;
    if (pthing->GetType() == 2 && from_region != to_region) {
        World->DisplayMiniMapOnRegionLoad = false;
        CGameEvent event(0x2c);
        event.AddFloat(pos.X);
        event.AddFloat(pos.Y);
        event.AddFloat(pos.Z);
        event.AddFloat(angle);
        event.AddUBYTE(fade);
        event.AddUBYTE(true);
        event.AddUBYTE(false);
        event.SetPlayer(thing.GetPThing()->GetPlayerNumber());
        World->HandleMoveHeroToRegionGameEvent(event);
    } else if (pthing->GetTypeFlags() & 8) {
        CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(pthing);
        CTCCreatureNavigation* pnavigation = 0;
        if (creature->GetTC(TCI_NAVIGATION, &pnavigation))
            pnavigation->InterruptNavigation();
        creature->SetUpdateMovementVectorThisFrame(false);
        bool player_character = creature->IsPlayerCharacter();
        if (player_character) {
            creature->SetInLimbo(true);
            World->GetWorldMap().StartMovePlayerPos(creature->GetPlayerNumber(), pos, CWorldMap::WAIT_FOR_LOAD);
        }
        CTCPhysicsBase* physics = creature->GetPhysicsTC();
        physics->ResetPosition(pos);
        if (keep_on_ground && pnavigation) {
            C3DVector navigable_pos;
            if (pnavigation->GetNearestNavigablePosTo(pos, 0.8f, navigable_pos))
                physics->ResetPosition(navigable_pos);
        }
        if (player_character) {
            World->GetWorldMap().EndMovePlayerPos();
            creature->SetInLimbo(false);
        }
        CTCPerceiveThing* pperceive;
        if (creature->GetTC(TCI_PERCEIVE_THING, &pperceive))
            pperceive->ResetPerceptionVariables();
        if (player_character && !IsCameraInScriptedMode()) {
            CGameCameraManager* pcamera_manager = 0;
            if (World->GetGameCamera()->GetCameraManager(&pcamera_manager))
                pcamera_manager->ResetCamera();
        }
        EntitySetFacingAngle(thing, angle, true);
    } else {
        CTCCreatureGenerator* pgenerator;
        if (pthing->GetTC(TCI_CREATURE_GENERATOR, &pgenerator)) {
            pgenerator->InitialiseCreatureGenerator(true);
            pgenerator->DoNavCheckOnGeneration = true;
        }
        pthing->GetPhysicsTC()->ResetPosition(pos);
        EntitySetFacingAngle(thing, angle, true);
    }
    CTCCarrying* pcarrying;
    if (pthing->GetTC(TCI_CARRYING, &pcarrying))
        pcarrying->UpdateCarriedObjects();
}
