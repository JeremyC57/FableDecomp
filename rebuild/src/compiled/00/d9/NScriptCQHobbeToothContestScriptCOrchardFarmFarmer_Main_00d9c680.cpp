// NScript::CQ_HobbeToothContestScript::COrchardFarmFarmer::Main() -- the Hobbe-tooth orchard farmer's entity thread: take scripting
//   control, then chat with the hero on a timer, react to the hero's hits (the healing spell excepted) inside a speech movie with the
//   entities paused, and play his three random idle animations; every wait polls thread termination
// Leaf: ?Main@COrchardFarmFarmer@CQ_HobbeToothContestScript@NScript@@EAEXXZ
// Inline-budget: the wait-loop exit expands the movie destructor and calls its pointer release.
// The poll after the loop exits the pause guard before calling the complete movie destructor.
// One depth-zero return inside the shared class preserves this split. The labels are inferred.
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9C680, 2048 bytes, thiscall. Identity (two sources): Ego_r.pdb and FableWin.pdb PUBLIC32
//   ?Main@COrchardFarmFarmer@CQ_HobbeToothContestScript@NScript@@EAEXXZ; vftable 0x012D6B64 of the registered allocator 0x00D9C560.
// Text: Codex pass 32 unit (pending/2026-12-11_codex_pass32_return/t1b/00d9c680), respelled by Codex pass 33 over the shared class header; the scaffolding is marked `Fidelity:`. (pass33 respell, 2026-12-19)
//   FableWin's record of Main names its eight locals (_Fail_Val, seh_me, FarmerChat, FarmerTimer, speech_movie, PauseMyEntitiesPlease,
//   QuickTimer, Conversation), which the text keeps.
// Pick-any: the object's ~CScriptGameResourceObjectMovieBase copy (25 bytes, leaf-referenced at +0x7E0) and its ??_G (46 bytes) differ from
//   retail 0x006E7B80 (66) / 0x006E7BD0 (87) and are identical (bytes, relocations, selection) to the copies landed 0x00D62480 emits
//   (2026-11-24 decision; T3 nf340 0x006E7B80 / 0x006E7BD0 lines). The copy-EQ text (without the shared movie-cleanup declaration
//   FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31) gives both 66 / 87-byte copies but moves Main to 2015 / 2048 bytes.
// Movie cleanup: HEAD selected it with FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31 (two counted-pointer destructor calls,
//   one complete movie destructor call); pass33 replaces that declaration with FABLE_RETAIL_ORCHARD_FARMER_MAIN_PASS33 and the Inline-budget block above. (pass33 respell, 2026-12-19)
#define FABLE_RETAIL_ORCHARD_FARMER_MAIN_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/TRetVoid.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/fable_script_animation_defaults.h"
#include "engine/fable_script_distance.h"
#include <stdlib.h>

#include "engine/CTimer.h"
#include "engine/CQ_HobbeToothContestScript.h"
// Fidelity: scaffolding, not retail. Addresses of the registered quest and its actual farmer factory.
namespace {
typedef NScript::CQ_HobbeToothContestScript Quest;
typedef CScriptBase* (FABLE_FASTCALL *QuestFactory)(CScriptDataBase*, CGameScriptInterfaceBase&);
QuestFactory QuestFactoryAddress()
{
    return &Quest::Alloc;
}
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Quest&, CScriptDataBase*, const CScriptThing&);
Factory FarmerFactory()
{
    return &Quest::COrchardFarmFarmer::Alloc;
}
}
