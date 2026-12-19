// NScript::CQ_HobbeToothContestScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script factory: new CQ_HobbeToothContestScript(data, game) with the constructor inlined (CScriptBase, Game / MasterScriptData, the own vtable, the WhisperCommentTimer timer)
// Leaf: ?Alloc@CQ_HobbeToothContestScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Inline-budget: the wait-loop exit expands the movie destructor and calls its pointer release.
// The poll after the loop exits the pause guard before calling the complete movie destructor.
// One depth-zero return inside the shared class preserves this split. The labels are inferred.
// Flags: /O2 /Oy /W3
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D9E190, 71 bytes (+ int3 padding to 80), static `__fastcall` (data in ecx, game in edx), plain `ret`.
// Identity (proven): NScript::CQ_HobbeToothContestScript::Alloc; evidence: the inlined constructor stores the RTTI-less vtable 0x012D65CC, whose Main (slot 2, 0x00D9A190) registers the entity scripts Q_HobbeToothHobbe, Q_HobbeToothWhisper, OrchardFarmFarmer, DrinkingHobbe ..., all nested in Ego_r.pdb NScript::CQ_HobbeToothContestScript (?Alloc@C<name>@CQ_HobbeToothContestScript@NScript@@); the timer lands at +0x60 = Ego_r CQ_HobbeToothContestScript::WhisperCommentTimer (CTimer, +0x74) - 0x14 and `new` asks 0x68 = sizeof Ego_r CQ_HobbeToothContestScript (0x7C) - 0x14; this factory is stored at 0x00CD6C8E (CScriptInfoManager registration 0x00CD52D0); the Ego_r/FableWin.pdb name sets hold ?Alloc@CQ_HobbeToothContestScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Label: the manifest's "Alloc" is generic (family J034: six one-timer quest-script factories).
// Callees: operator new 0x00BFEA1A (0x68 bytes), CScriptBase::CScriptBase 0x00CB8110 (??0CScriptBase@@QAE@XZ), the script
//   interface's RegisterTimer (slot 87, +0x15C; ?RegisterTimer@CGameScriptInterface@@UAEJXZ) through the global interface pointer
//   0x0143E8F8 (no PDB data name; the catalog spelling ?pDSTGame@@3PAVCGameScriptInterface@@A, reused).
// Layout: Ego_r.pdb CQ_HobbeToothContestScript (0x7C; retail 0x68 = Ego_r - 0x14, the script-base difference): CLevelScriptBase<T>
//   {CGameScriptInterfaceBase* Game, T* MasterScriptData} at retail +0x40 / +0x44, WhisperCommentTimer (CTimer) Ego_r +0x74 -> retail +0x60.
// Model: agent952 H037 (the out-of-line constructor of the same classes); the shared class model in engine/CQ_HobbeToothContestScript.h. (pass33 respell, 2026-12-19)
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
