// NCreatureMode::CModeDragonLanded::OnActivate() -- the CModeStandBase activation (0x008621A0), then the target pointer (+0x74) set to the hero thing (game -> player manager (+0x1c) -> GetPlayer @ 0x00449970 -> GetPControlledCreature @ 0x00487DC0) through a CIntelligentPointer<CThing> temporary
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D74B0, length 94 bytes.
// Callees: CModeStandBase::OnActivate @ 0x008621A0, CPlayerManager::GetPlayer @ 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, SetPItem @ 0x00A01B90, GetPItem @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10. The temporary (frame +8) is the implicit conversion of the thing for the assignment operator: its constructor runs the base out of line, stores the CIntelligentPointer<CThing> vtable (0x01238C6C) and SetPItem's the thing; the assignment copies GetPItem into the member; the implicit destructor stores no vtable. Vtable slot 5 of CModeDragonLanded. Shape: `this` in esi, the hero in edi, `ret`.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF47 (round 7): 0x013B86A0 is ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static, read through the inline
//   CMainGameComponent::Get(), engine/CMainGameComponent.h), its PPlayerManager scoped_ptr +0x1C through the inline GetPlayerManager() (FableWin.pdb ?GetPlayerManager@CMainGameComponent@@QAEAAVCPlayerManager@@XZ); 0x00449970 is CPlayerManager::GetMainPlayer (engine/CPlayerManager.h), was the stand-in NCreatureMode::CPlayerManager::GetPlayer; was the stand-in NCreatureMode::CGame* g_pGame.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/008d74b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?OnActivate@CModeDragonLanded@NCreatureMode@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_MODE_DRAGON_LANDED_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NCreatureMode_CModeDragonLanded.h"

void NCreatureMode::CModeDragonLanded::OnActivate()
{
    CModeStandBase::OnActivate();
    PTarget = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
}
