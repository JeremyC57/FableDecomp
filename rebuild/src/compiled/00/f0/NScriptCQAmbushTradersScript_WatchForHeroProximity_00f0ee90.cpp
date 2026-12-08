// NScript::CQ_AmbushTradersScript::WatchForHeroProximity(CScriptThing spy) -- wait (one script frame at a time) until the hero is within
//   AmbushTradersSpyHeroProximity of the (by-value) spy, then set SpyHeroProximity
// Leaf: ?WatchForHeroProximity@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F0EE90, 201 bytes, `ret 0Ch` (the by-value CScriptThing).
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForHeroProximity@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z (tier 1b: bound by
//   landed callers); declared by the shared opt-in FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_CONVOYSPY.
// Callees: IsDistanceBetweenThingsUnder 0x00CBE2FF (fastcall, engine/fable_script_distance.h); CScriptBase::IsActiveThreadTerminating
//   0x00CB7940; ~CScriptThing 0x004AA840 (out of line at the late exit), ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC (the
//   inline ~CScriptThing at the in-loop terminate return); CGameScriptInterface NewScriptFrame (slot 7), GetHero (slot 70) through
//   Game +0x40; pGlobalScriptDef 0x0143E90C (CScriptDef::AmbushTradersSpyHeroProximity +0x9f8).
// Shape: the landed by-value-thing watchers (CV_TalentlessBardScript::WatchForAttack 0x00ED9790); pGlobalScriptDef declared as the
//   landed AmbushTraders rows declare it (0x00F063B0).
// Layout (engine/CQ_AmbushTradersScript.h): SpyHeroProximity +0x5d.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_CONVOYSPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_distance.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CGameScriptInterface.h"

extern CDefPointer<const CScriptDef> pGlobalScriptDef;     // 0x0143E90C ?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A
// Retail expands this at this row's sites: defined inline after the headers (as the landed 0x00ED9790).
inline CScriptThing::~CScriptThing() {}

void NScript::CQ_AmbushTradersScript::WatchForHeroProximity(CScriptThing spy)
{
    while (!IsDistanceBetweenThingsUnder(spy, Game->GetHero(), pGlobalScriptDef->AmbushTradersSpyHeroProximity)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    SpyHeroProximity = true;
}