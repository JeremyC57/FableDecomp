// NCreatureMode::CModeDragonGetHit::OnActivate() -- the CModeStandBase activation, PTarget pointed at the main player's hero, a player creature's animation suspended for this mode
// Leaf: ?OnActivate@CModeDragonGetHit@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D7510, 111 bytes (`ret`).
// Callees: CModeStandBase::OnActivate @ 0x008621A0, CPlayerManager::GetMainPlayer @ 0x00449970 (catalog label is a
// catch funclet; the 0x00449960 twin is GetMainPlayer per GOTCHAS chunk 139), CPlayer::GetPControlledCreature @ 0x00487DC0
// (GOTCHAS chunk 140), CBaseIntelligentPointer: ctor 0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50,
// ~CBaseIntelligentPointer 0x00A01C10, CThingAICreature::SuspendAI @ 0x00833A10.
// Layout: Ego_r.pdb CModeDragonGetHit: Filter +0x68, PTarget +0x74, Timer +0x7c.
// Shape: `PTarget = CIntelligentPointer<CThing>(hero)`: the 8-byte temporary (base ctor, vtable 0x01238C6C, SetPItem)
// is copied through an inline operator= (`SetPItem(other.GetPItem())`) and destroyed by the base's out-of-line dtor.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeDragonGetHit.h and the shared CThing, CIntelligentPointer in place of the local copies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NCreatureMode_CModeDragonGetHit.h"
void NCreatureMode::CModeDragonGetHit::OnActivate()
{
    CModeStandBase::OnActivate();
    PTarget = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (ParentThing.GetType() == 1)
        ((CThingAICreature&)ParentThing).SuspendAI(true, this);
}
