// CGameScriptInterface::AddScreenTitleMessage(const CCharString&, float, bool) const -- show a title through the hero's region display
// Leaf: ?AddScreenTitleMessage@CGameScriptInterface@@UBEXABVCCharString@@M_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089E4C0, slot 113 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCREGIONDISPLAY
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCRegionDisplay.h"

void CGameScriptInterface::AddScreenTitleMessage(const CCharString& message, float duration, bool time_out) const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(hero)) {
        CTCRegionDisplay* display;                                       // not set when the hero has no display: retail tests the word all the same
        hero->GetTC(&display);
        if (display)
            display->SetCurrentAreaName(message, duration, time_out, false, true);
    }
}
