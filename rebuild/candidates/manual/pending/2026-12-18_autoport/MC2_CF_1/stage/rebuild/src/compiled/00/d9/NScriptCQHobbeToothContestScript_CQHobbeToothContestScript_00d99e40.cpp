// NScript::CQ_HobbeToothContestScript::CQ_HobbeToothContestScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script constructor: CScriptBase, the level-script Game / MasterScriptData pointers, the own vtable, then the WhisperCommentTimer timer registered with the script interface
// Leaf: ??0CQ_HobbeToothContestScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Inline-budget: the wait-loop exit expands the movie destructor and calls its pointer release.
// The poll after the loop exits the pause guard before calling the complete movie destructor.
// One depth-zero return inside the shared class preserves this split. The labels are inferred.
// Flags: /O2 /Oy /W3
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D99E40, 49 bytes (64 with int3 padding), thiscall `ret 8`.
// Identity (proven): CQ_HobbeToothContestScript::CQ_HobbeToothContestScript; evidence: the body stores the RTTI-less vtable 0x012D65CC, whose Main (slot 2, 0x00D9A190)
//   registers the entity scripts Q_HobbeToothHobbe, Q_HobbeToothWhisper, OrchardFarmFarmer, DrinkingHobbe ..., all nested in Ego_r.pdb NScript::CQ_HobbeToothContestScript (?Alloc@C<name>@CQ_HobbeToothContestScript@NScript@@);
//   FableWin.pdb has ??0CQ_HobbeToothContestScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z. The registered timer lands at
//   +0x60, Ego_r.pdb CQ_HobbeToothContestScript::WhisperCommentTimer (CTimer, Ego_r +0x74; quest-script members sit 0x14 lower in retail).
// Label: the manifest's "CV_AmbushScamScript" is propagated across family H037 (seven quest-script constructors).
// Callees: CScriptBase::CScriptBase 0x00CB8110 (??0CScriptBase@@QAE@XZ), the script interface's RegisterTimer (slot 87, +0x15C)
//   through the global interface pointer 0x0143E8F8 (catalog ?pDSTGame@@3PAUCGameScriptInterface@@A, reused).
// Model: Ego_r.pdb CLevelScriptBase<T> {CGameScriptInterfaceBase* Game, T* MasterScriptData} (retail +0x40 / +0x44), CTimer
//   {long TimerIndex} with an inline constructor; the shared class model in engine/CQ_HobbeToothContestScript.h. (pass33 respell, 2026-12-19)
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
