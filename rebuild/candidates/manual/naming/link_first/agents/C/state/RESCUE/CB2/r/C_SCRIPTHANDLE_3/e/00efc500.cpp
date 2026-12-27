// NScript::CPersonalScript_AardvarkScript::Main() -- the DEMON test script: take the thing scripted "DEMON" under scripted control, start a paused movie sequence, wait a second, and if the demon is still alive have it speak "Smack my bitch up" to the hero and wait until it finishes; then wait two seconds, unpause, end the movie and release the demon
// Leaf: ?Main@CPersonalScript_AardvarkScript@NScript@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EFC500, 721 bytes (+ int3 padding), plain `ret`.
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0 / dtor 0x0099EAE0,
//   CBaseObject ctor 0x0099A380 / dtor 0x0099A430, the scripted-thing handle (Speak 0x007E7390, IsPerformingScriptTask
//   0x007E7450, GetScriptThing 0x007E7490, Release 0x00CD2770, out-of-line dtor 0x007E74D0), CScriptThing out-of-line dtor
//   0x004AA840 / ~CBaseClass 0x0099A2E0, movie PImp dtor 0x006E7AB0 and implicit dtor 0x006E7B80, operator delete
//   0x00BFE9BC; CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 72 GetThingWithScriptName,
//   264 GetHealth, 370 StartMovieSequence, 376 Pause, 379 PauseAllNonScriptedEntities. Strings "DEMON" 0x012F6CD0,
//   "" 0x0122D70E, "Smack my bitch up" 0x012F6CBC; 0.0f 0x0122DEDC.
// Layout: CScriptBase keeps the game interface at +0x40 (landed 0x00EF5200 model). Handle and movie classes as the landed
//   CLeader::Main 0x00EF3F00 and CM_RestartMarker::Main 0x00DC21F0 (handle vtable 0x0127094C, movie 0x01260EF4, base
//   0x0126008C, CScriptThing 0x01238C8C).
// Shape: the inline-once destructor band (landed CLeader::Main idiom): retail expands the handle's and the demon's
//   destructors only at the return inside the StartScriptingEntity wait loop and calls the out-of-line copies elsewhere, so
//   both are destructor-less views destroyed by hand; the movie is destroyed inline except at the late terminate exit
//   (0x006E7B80).
// Identity: slot 2 of the class table 0x012F6CA8, which the class's own constructor 0x00EFC4C0 stores; virtual and public in Ego_r.pdb and FableWin.pdb.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CPersonalScript_AardvarkScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"

void NScript::CPersonalScript_AardvarkScript::Main()
{
    TRetVoid _Fail_Val;
    CScriptThing demon = Game->GetThingWithScriptName("DEMON");
    CScriptGameResourceObjectScriptedThingBase seh_demon;
    while (!Game->StartScriptingEntity(demon, seh_demon, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    {
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        Game->Pause(1.0f);
        if (Game->GetHealth(seh_demon.GetScriptThing()) > 0.0f) {
            seh_demon.Speak(Game->GetHero(), "Smack my bitch up", GROUP_SELECT_NONE, false, true, false);
            while (seh_demon.IsPerformingScriptTask()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        Game->Pause(2.0f);
    }
    seh_demon.Release();
}
