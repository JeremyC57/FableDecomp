// CGameScriptInterface::ResetPlayerCreatureOnlyTarget() const -- clear the hero creature's only-target (interface 8 component)
// Leaf: ?ResetPlayerCreatureOnlyTarget@CGameScriptInterface@@UBEXXZ
// Retail: Fable.exe @ 0x00899E90, 93 bytes, plain `ret`; Ego_r.pdb ?ResetPlayerCreatureOnlyTarget@CGameScriptInterface@@UBEXXZ.
// Body: hero = Component (+0x08)->GetPlayerManager() (the word at +0x1c)->GetMainPlayer() (0x00449970)->GetPControlledCreature() (0x00487DC0);
// if hero, not dead (bit 0 of +0x91) and holding interface 8 (bit 8 of UsingComponents +0x20), the component from the
// Components map (LowerBound 0x0040F020, key in the `push ecx` slot) gets CTCTargetingPlayer::SetPTargetOnlyThing(0) 0x008ABC90.
// Shape: /O2 (16-aligned entry); the GetTC out-pointer form.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_SETPTARGETONLYTHING
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCTargetingPlayer.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::ResetPlayerCreatureOnlyTarget() const
{
    CThingPlayerCreature* hero = Component->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCTargetingPlayer* tc;
        if (hero->GetTC(&tc))
            tc->SetPTargetOnlyThing(0);
    }
}
