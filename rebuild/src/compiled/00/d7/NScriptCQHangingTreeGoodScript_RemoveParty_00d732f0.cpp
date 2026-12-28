// NScript::CQ_HangingTreeGoodScript::RemoveParty(bool) -- collect the HTG_Guard things again; with the exit camera, play a paused fade-out on HTG_ExitCam; remove every live guard and empty the list, fetch the prisoner again and remove them; with the exit camera, give the camera back and fade in; the party is no longer set up.
// Leaf: ?RemoveParty@CQ_HangingTreeGoodScript@NScript@@QAEX_N@Z
// Inline-budget: `#pragma inline_depth(0)` round the movie handle's counted release (0x006E7AB0) at the one end of the movie, 0x00D73452: Fable.exe calls it there and expands the rest of ~CScriptGameResourceObjectMovieBase, where VC7.1 on the plain local expands all of it. The handle stands in storage of its own and is ended by hand for that, as in the other movie rows. `if (false)` names the whole destructor and writes no byte in this function; with it the deleting destructor 0x006E7BD0 has the 87 bytes of Fable.exe, without it 46.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D732F0, 789 bytes, `ret 4`; called from 0x00D6FB6C, 0x00D6FBFA and 0x00D74C03.
// Callees: vector<CScriptThing>::erase(iterator, iterator) 0x008AC9D0 (clear), CCharString 0x0099EBF0 / ~ 0x0099EAE0,
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940, CBaseObject 0x0099A380 / ~ 0x0099A430, the movie handle's counted release 0x006E7AB0,
//   operator delete 0x00BFE9BC and ~CBaseClass 0x0099A2E0 (the expanded ~CScriptThing), ~CScriptThing 0x004AA840 at the two early returns;
//   CScriptThing slots 0 and 75 IsAlive; CGameScriptInterfaceBase slots 72, 75, 108, 370, 373, 374, 376, 379, 411, 416.
// Strings: "HTG_Guard" 0x012D26F8, "HTG_ExitCam" 0x012D29FC, "" 0x0122D70E, "HTG_Prisoner" 0x012D270C.
// Layout: Ego_r.pdb: PartySuccessfullySetUp +0x49, ExitCutsceneStart +0x59, Prisoner +0x74, CurrentGuardVector +0xac.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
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
#include <new>

void NScript::CQ_HangingTreeGoodScript::RemoveParty(bool useExitCamera)
{
    TRetVoid _Fail_Val;
    CurrentGuardVector.clear();
    Game->GetAllThingsWithScriptName("HTG_Guard", CurrentGuardVector);
    CScriptThing exitCam = Game->GetThingWithScriptName("HTG_ExitCam");
    if (useExitCamera) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        unsigned long movie_storage[sizeof(CScriptGameResourceObjectMovieBase) / sizeof(unsigned long)];
        CScriptGameResourceObjectMovieBase& speech_movie = *new (movie_storage) CScriptGameResourceObjectMovieBase;
        Game->StartMovieSequence("", speech_movie);
        CGameScriptInterfaceBase& game = *Game;
        game.PauseAllNonScriptedEntities(true);
        Game->CameraUseCameraPoint(exitCam, 0, 0, -1.0f, 0, -1);
        ExitCutsceneStart = true;
        Game->Pause(3.0f);
        Game->FadeScreenOut(1.0f, 1.0f, CRGBColour(0, 0, 0, 255));
        Game->Pause(1.0f);
        game.PauseAllNonScriptedEntities(false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        speech_movie.PImp.CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        speech_movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
        if (false) speech_movie.CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();   // names the whole destructor: the deleting destructor 0x006E7BD0 then has its 87 bytes; no byte here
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
