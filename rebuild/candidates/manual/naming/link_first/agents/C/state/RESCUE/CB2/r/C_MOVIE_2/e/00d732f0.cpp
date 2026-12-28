// Leaf: ?RemoveParty@CQ_HangingTreeGoodScript@NScript@@QAEX_N@Z
// CQ_HangingTreeGoodScript::RemoveParty(bool) -- re-collect the HTG_Guard things; with the exit camera, play a paused fade-out on HTG_ExitCam; remove every live guard (emptying the list), re-fetch and remove the prisoner, then restore the camera and fade back in
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D732F0, length 789 bytes (`ret 4`); called from 0x00D6FB6C, 0x00D6FBFA
//   and 0x00D74C03.
// Callees: vector<CScriptThing>::erase(iterator, iterator) 0x008AC9D0, CCharString(const char*, long) 0x0099EBF0 /
//   ~CCharString 0x0099EAE0, CScriptBase::IsActiveThreadTerminating 0x00CB7940, CBaseObject 0x0099A380 / ~ 0x0099A430,
//   movie PImp dtor 0x006E7AB0, operator delete 0x00BFE9BC / ~CBaseClass 0x0099A2E0 (inline CScriptThing copies),
//   ~CScriptThing 0x004AA840 (the early-exit copy); CScriptThing slot 0 (virtual destructor) and IsAlive (slot 75);
//   through the interface (+0x40): GetThingWithScriptName (72), GetAllThingsWithScriptName (75), RemoveThing (108),
//   StartMovieSequence (370), FadeScreenOut (373), FadeScreenIn (374), Pause (376), PauseAllNonScriptedEntities (379),
//   CameraUseCameraPoint (411), CameraDefault (416).
// Strings: "HTG_Guard" 0x012D26F8, "HTG_ExitCam" 0x012D29FC, "" 0x0122D70E, "HTG_Prisoner" 0x012D270C.
// Layout (retail = Ego_r.pdb - 0x14, 12-byte vectors): PartySuccessfullySetUp +0x49, ExitCutsceneStart +0x59, Prisoner
//   +0x74, CurrentGuardVector +0xac.
// Shape: CScriptThing model of the landed CQ_HangingTreeGoodScript::ReassignLeader 0x00D74F80; movie model of the
//   landed CMurderTwistSheriff::DoRemindingHeroToKillSheriff 0x00EB15C0 (cached interface pointer around the pause).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (struct->class; already NScript). Same bytes.
#include "fable_compiler.h"
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HangingTreeGoodScript.h"
#include "engine/CRGBColour.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"

void NScript::CQ_HangingTreeGoodScript::RemoveParty(bool useExitCamera)
{
    TRetVoid _Fail_Val;
    CurrentGuardVector.clear();
    Game->GetAllThingsWithScriptName("HTG_Guard", CurrentGuardVector);
    CScriptThing exitCam = Game->GetThingWithScriptName("HTG_ExitCam");
    if (useExitCamera) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
        Game->StartMovieSequence("", speech.movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        Game->CameraUseCameraPoint(exitCam, 0, 0, -1.0f, 0, -1);
        ExitCutsceneStart = true;
        Game->Pause(3.0f);
        Game->FadeScreenOut(1.0f, 1.0f, CRGBColour(0, 0, 0, 255));
        Game->Pause(1.0f);
    }
    while (!CurrentGuardVector.empty()) {
        if (CurrentGuardVector.back().IsAlive()) Game->RemoveThing(CurrentGuardVector.back(), false, true);
        CurrentGuardVector.pop_back();
    }
    Prisoner = Game->GetThingWithScriptName("HTG_Prisoner");
    if (Prisoner.IsAlive()) Game->RemoveThing(Prisoner, false, true);
    ExitCutsceneStart = false;
    if (useExitCamera) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game->CameraDefault();
        Game->FadeScreenIn();
    }
    PartySuccessfullySetUp = false;
}
