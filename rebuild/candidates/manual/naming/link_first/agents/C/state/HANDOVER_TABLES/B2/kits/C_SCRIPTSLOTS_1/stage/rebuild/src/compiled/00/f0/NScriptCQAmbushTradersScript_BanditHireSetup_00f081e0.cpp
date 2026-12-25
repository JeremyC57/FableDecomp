// CQ_AmbushTradersScript::BanditHireSetup(const CScriptThing& bandit, CScriptGameResourceObjectScriptedThingBase& banditObject) -- a living bandit confirms the hire to the hero and finishes speaking; then the hire count rises, WatchForBanditSpeechMarkers is spawned for the bandit and its health bar is added
// Revisit: inline-depth -- byte-exact, but reached with a #pragma inline_depth region retail most likely never wrote; redo pragma-free once the retail mechanism is found (docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: ?BanditHireSetup@CQ_AmbushTradersScript@NScript@@QAEJABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F081E0, 440 bytes, `ret 8`; Ego_r.pdb
//   ?BanditHireSetup@CQ_AmbushTradersScript@NScript@@QAEJABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@@Z.
// Callees: the object's slots 12 GetScriptThing (hidden result), 13 Speak(const CScriptThing&, const char*, method, bool x3),
//   26 IsPerformingScriptTask; interface slots 264 GetHealth (> 0.0f 0x0122DEDC), 70 (+0x118, returns the hero; manifest
//   "GetHero"), 7 NewScriptFrame; IsActiveThreadTerminating 0x00CB7940; operator new 0x00BFEA1A (0x48 bytes),
//   CSpawnedFuncBase(name, 0) 0x00CDD450, CSpawnedFunc1 vtable 0x012F7EBC, WatchForBanditSpeechMarkers 0x00F07B80,
//   CScriptThing copy 0x004ABE90 / out-of-line dtor 0x004AA840 (the by-value parameter inside the inlined ctor),
//   AddSpawnedFunction 0x00CB7E50 ("" region), AddBanditHealthBar 0x00F07A80 (its result is returned).
// Layout (retail = Ego_r.pdb - 0x14 for the script; engine/CQ_AmbushTradersScript.h); the quest data counter +0xD0 is
//   AmbushTradersBanditHireCount of engine/CQ_SunnyvaleMasterData.h).
// Shape: the empty region string is a `CCharString("")` temporary at the call of AddSpawnedFunction, with its own frame slot (frame+4) as in retail.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
// Naming (NF162, 2026-11-20, q6380): the callee 0x00CB7E50 respelled in the row from the
//   invented Add to ?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z (Ego_r.pdb name set; the landed self
//   row 0x00CB7E50 and 305 of the 333 landed referencers bind it).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() { }
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/C3DVector.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

// Layout: CSpawnedFuncBase is the retail polymorphic suspendable-process chain from the shared headers
//   (FABLE_RETAIL_SUSPENDABLE_PROCESS opt-in: CSpawnedFuncBase : CSuspendableProcessMicrothread : CASuspendableProcess :
//   CBaseClassNonCopyable : CBaseClass, 0x34 bytes, vtable 0x012C2F9C; ctor 0x00CDD450).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"                     // slot 4 0x00F06370 is only declared
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_BANDITALLY
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CQ_SunnyvaleMasterData.h"
using NScript::CQ_AmbushTradersScript;

#pragma inline_depth(1)
long NScript::CQ_AmbushTradersScript::BanditHireSetup(const CScriptThing& bandit, CScriptGameResourceObjectScriptedThingBase& banditObject)
{
    if (Game->GetHealth(banditObject.GetScriptThing()) > 0.0f) {
        banditObject.Speak(Game->GetHero(), "TEXT_QST_003_BANDIT_HIRE_CONFIRM", GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);
        while (banditObject.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return 0;
        }
        if (IsActiveThreadTerminating())
            return 0;
    }
    ++MasterScriptData->AmbushTradersBanditHireCount;
    AddSpawnedFunction(new CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing>("WatchForBanditSpeechMarkers", 0,
        this, &NScript::CQ_AmbushTradersScript::WatchForBanditSpeechMarkers, bandit), CCharString(""));
    return AddBanditHealthBar(bandit);
}
