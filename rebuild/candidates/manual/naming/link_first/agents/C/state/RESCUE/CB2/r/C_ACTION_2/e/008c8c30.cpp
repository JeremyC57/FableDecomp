// CCreatureAction_BanditKingLunge::FinishAction() -- base FinishAction; when the lunge ran its full time at a living target the bandit king gets stuck: mode 0x53, the stuck hit location on and the normal one off, a 1.5-radius obstruction half a facing ahead (ignoring the king), and a CCreatureAction_BanditKingStuck (boss def's stuck loop count) -- the obstruction is killed if that action is refused; otherwise a CCreatureAction_BanditKingUnstuck with no target
// Leaf: ?FinishAction@CCreatureAction_BanditKingLunge@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C8C30, length 830 bytes (+ int3 padding), virtual FinishAction, plain `ret`.
// Callees: CCombatActionBase::FinishAction @ 0x00859A20, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 / dtor @ 0x00A01C10,
//   CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface: 0x31 CTCCreatureModeManager bit 17 of +0x24, 0x7F CTCHitLocations
//   bit 31 of +0x2c, 0xAD CTCBoss bit 13 of +0x34, 0xED CTCDPhysicalObstruction bit 13 of +0x3c), CTCCreatureModeManager::AddMode
//   @ 0x0073AE10, CTCHitLocations::GetPHitLocationFromName @ 0x00815820 ("HIT_LOCATION_TWINBLADE_STUCK" 0x01281ACC,
//   "HIT_LOCATION_TWINBLADE" 0x01281AB4; implicit temporaries), CCharString @ 0x0099EBF0 / ~ @ 0x0099EAE0, CHitLocation::SetEnabled
//   @ 0x00816390, CThing::GetPos @ 0x004C73D0, the physics TC's slot 70 GetFacing (+0x118, hidden result), the `__fastcall`
//   CTCDPhysicalObstruction::Create @ 0x007FD4B0 (start and end both the offset position), SetThingToIgnoreObstruction @ 0x007898A3
//   (manifest "CTCTrapBase::SetThingAsImmune" is a folded twin), CCreatureAction_BanditKingStuck ctor @ 0x008C94D0,
//   CThingCreatureBase::SetCurrentAction @ 0x006644F0, CThing::Kill(bool) @ 0x004C9B80, CCombatActionBase(owner, long, const
//   CSoundPair&) @ 0x00858030 (action code 0x96), ~CCombatActionBase @ 0x0062E900. Constants: 0.5f @ 0x0122F59C, 1.5f pushed.
// Layout: retail CCombatActionBase is 0x114 bytes (Ego_r.pdb 0x12c): PCreature +0x08, TotalTime +0x10, FramesRunning +0x1c,
//   PTarget +0xa8. CCreatureAction_BanditKingStuck (0x128): TimesToLoop +0x114, PStuckEffect +0x118, PObstruction +0x120 (PDB -0x18);
//   CCreatureAction_BanditKingUnstuck (vtable 0x01281D9C): Knockdown +0x114, NoTarget +0x115. CTCBoss PBossDef +0x0c (PDB);
//   CBossDef TwinBladeStuckLoops +0x4c (PDB +0x58 less the three 12-byte STLport vectors). CThing: interface bitset +0x20, map
//   +0x44, PhysicsTC +0x60 (PDB +0x70), Dead bit +0x91.
// Shape: the target test is the inline IS_THING_ALIVE; the mode manager and hit-location lookups are the out-parameter
//   GetInterface with the result ignored (miss path reads the uninitialised out word); the boss loop count starts at 0 and is
//   read only on a hit. The offset is `position += GetPhysics()->GetFacing() * 0.5f` -- C3DVector needs a user copy ctor for
//   retail's x87 order (all three products first, Z parked in the frame, each sum consuming its product); the physics TC comes
//   through an inline GetPhysics() accessor (ecx loaded straight from +0x60). The stuck action is built in the SetCurrentAction
//   call after target, owner and self are fetched into named locals (GetPItem order PTarget, PCreature, PCreature), and the
//   refusal is stored as `bool refused = !...` before the obstruction test (neg/sbb/inc; no conditional-temporary flag word).
//   The unstuck branch is the landed WaspQueenDie temporary: inline ctor (base, vtable, NoTarget = true) in the call.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGSTUCK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGSTUCK_POINTER_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_NATURAL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_CREATURE_CTOR_INLINE
#define FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGUNSTUCK
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGLUNGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CHITLOCATION_SETENABLED
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_CREATE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCHITLOCATIONS_WITHDEFNAME
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NHitLocations_CHitLocation.h"
#include "engine/CTCHitLocations.h"
#include "engine/CTCBoss.h"
#include "engine/CTCDPhysicalObstruction.h"
#include "engine/CCreatureAction_BanditKingLunge.h"
#include "engine/CCreatureAction_BanditKingStuck.h"
#include "engine/CCreatureAction_BanditKingUnstuck.h"
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!p->IsDead())
            return true;
    }
    return false;
}

void CCreatureAction_BanditKingLunge::FinishAction()
{
    CCombatActionBase::FinishAction();
    if (IS_THING_ALIVE(PTarget) && FramesRunning >= TotalTime) {
        CTCCreatureModeManager* modeManager;
        PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager);
        modeManager->AddMode(0x53);
        CTCHitLocations* hitLocations;
        PCreature->GetTC(TCI_HIT_LOCATIONS, &hitLocations);
        NHitLocations::CHitLocation* stuck = hitLocations->GetPHitLocationWithDefName("HIT_LOCATION_TWINBLADE_STUCK");
        NHitLocations::CHitLocation* normal = hitLocations->GetPHitLocationWithDefName("HIT_LOCATION_TWINBLADE");
        if (stuck)
            stuck->SetEnabled(true);
        if (normal)
            normal->SetEnabled(false);
        long stuckLoops = 0;
        CTCBoss* boss;
        if (PCreature->GetTC(TCI_BOSS, &boss))
            stuckLoops = boss->GetBossDef().TwinBladeStuckLoops;
        C3DVector position = PCreature->GetPos();
        position += PCreature->GetPhysicsTC()->GetFacingVector() * 0.5f;
        CThing* obstruction = CTCDPhysicalObstruction::Create(position, position, 1.5f);
        if (obstruction && !obstruction->IsDead()) {
            CTCDPhysicalObstruction* physicalObstruction;
            obstruction->GetTC(TCI_PHYSICAL_OBSTRUCTION, &physicalObstruction);
            physicalObstruction->SetThingToIgnoreObstruction(PCreature.Get());
        }
        CThing* target = PTarget.Get();
        CThingCreatureBase* owner = PCreature.Get();
        CThingCreatureBase* self = PCreature.Get();
        bool refused = !self->SetCurrentAction(CCreatureAction_BanditKingStuck(*owner, *target, stuckLoops, obstruction, 0));
        if (refused && obstruction && !obstruction->IsDead())
            obstruction->Kill(true);
    }
    else {
        PCreature->SetCurrentAction(CCreatureAction_BanditKingUnstuck(*PCreature.Get()));
    }
}
