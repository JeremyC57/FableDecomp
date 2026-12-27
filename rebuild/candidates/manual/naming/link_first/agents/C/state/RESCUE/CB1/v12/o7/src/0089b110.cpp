// CGameScriptInterface::StartMovieSequence(const CCharString&, CScriptGameResourceObjectMovieBase&) -- wait for the last movie and the paused game, then start a movie sequence that lasts as long as the resource
// Leaf: ?StartMovieSequence@CGameScriptInterface@@UAEXABVCCharString@@AAVCScriptGameResourceObjectMovieBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089B110, slot 370 of the class table 0x01260F0C (its one reference).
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
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_STARTLETTERBOX
#define FABLE_RETAIL_CTCBOASTUI
#define FABLE_RETAIL_CTCBOASTUI_ACTIVE_PASS26
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_ISGAMEPAUSEDFLAGSET
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CACTIONTALKBASE_RESETLASTCAMERATAGINDEX
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThing.h"
#include "engine/CTCBoastUI.h"
#include "engine/CPlayerGui.h"
#include "engine/CScriptGameResourceObjectMovie.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"

void CGameScriptInterface::StartMovieSequence(const CCharString& script_name, CScriptGameResourceObjectMovieBase& movie)
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(hero)) {
        CTCBoastUI* boast_ui;
        if (hero->GetTC(&boast_ui))
            boast_ui->AllowUIToOpen(false);
    }
    while (InMovieSequence)
        NewScriptFrame();
    while (CPlayerGui::Get().GetSubtitleRenderer().IsGamePausedFlagSet())
        NewScriptFrame();
    InMovieSequence = true;
    StartLetterBox(0.0f, 0.5f, 16.0f / 9.0f);
    CancelAbilitiesForCutscene();
    movie.SetImplementation(new CScriptGameResourceObjectMovie(*this, true));
    NTCScriptedControl::CActionTalkBase::ResetLastCameraTagIndex();
}
