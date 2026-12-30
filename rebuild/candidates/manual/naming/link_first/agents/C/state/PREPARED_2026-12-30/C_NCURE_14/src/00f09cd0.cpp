// Leaf: ?WatchForRegionClear@CQ_AmbushTradersScript@NScript@@QAEXXZ
// CQ_AmbushTradersScript::WatchForRegionClear() -- collect the bandit allies, convoy members and phase 1 / phase 3 guards and archers, then wait until the convoy spy is dead and every one of them is dead, setting RegionClear
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F09CD0, length 1947 bytes.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, ~CBaseClass 0x0099A2E0, operator delete
//   0x00BFE9BC, free 0x00BFEA14, AreAllThingsInVectorDead 0x00CBED00 (__fastcall), CScriptBase::IsActiveThreadTerminating
//   0x00CB7940; CScriptThing slots 0 (virtual dtor, the inline ~vector) and 75 IsAlive (inline on the local spy: PImp.Data's
//   slot 75); the game script interface (+0x40) slots 7 NewScriptFrame, 72 GetThingWithScriptName, 75
//   GetAllThingsWithScriptName.
// Strings: "AT_BanditAlly" 0x012F7D78, "AT_ConvoyMember" 0x012F7CF8, "AT_Phase3Guard" 0x012F7D18, "AT_Phase3Archer"
//   0x012F7D08, "AT_Phase1Guard" 0x012F7D38, "AT_Phase1Archer" 0x012F7D28, "AT_ConvoySpy" 0x012F7CE8.
// Layout (retail = Ego_r.pdb - 0x14): RegionClear +0x64.
// Shape: generated script code; the wait is `for (;;) { if (terminating) return; ... }` (VC duplicates the head test after
//   the NewScriptFrame); every exit expands the spy's and the six vectors' destructors inline (~vector and ~CScriptThing
//   are __forceinline; vector model of the landed CV_TempleOfLightScript::WatchForAcolyteExit 0x00EDD060).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (struct->class; already NScript). Same bytes.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE        // 0x004AB130
#define FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CQ_AmbushTradersScript.h"

bool __fastcall AreAllThingsInVectorDead(const std::vector<CScriptThing>& things);   // 0x00CBED00

namespace NScript {
using std::vector;

void CQ_AmbushTradersScript::WatchForRegionClear()
{
    vector<CScriptThing> banditAllies;
    vector<CScriptThing> convoyMembers;
    vector<CScriptThing> phase1Guards;
    vector<CScriptThing> phase1Archers;
    vector<CScriptThing> phase3Guards;
    vector<CScriptThing> phase3Archers;
    Game->GetAllThingsWithScriptName("AT_BanditAlly", banditAllies);
    Game->GetAllThingsWithScriptName("AT_ConvoyMember", convoyMembers);
    Game->GetAllThingsWithScriptName("AT_Phase3Guard", phase3Guards);
    Game->GetAllThingsWithScriptName("AT_Phase3Archer", phase3Archers);
    Game->GetAllThingsWithScriptName("AT_Phase1Guard", phase1Guards);
    Game->GetAllThingsWithScriptName("AT_Phase1Archer", phase1Archers);
    CScriptThing spy = Game->GetThingWithScriptName("AT_ConvoySpy");
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        RegionClear = !spy.IsAlive() && AreAllThingsInVectorDead(banditAllies) && AreAllThingsInVectorDead(convoyMembers)
            && AreAllThingsInVectorDead(phase3Guards) && AreAllThingsInVectorDead(phase3Archers)
            && AreAllThingsInVectorDead(phase1Guards) && AreAllThingsInVectorDead(phase1Archers);
        if (RegionClear)
            break;
        Game->NewScriptFrame();
    }
    if (IsActiveThreadTerminating())
        return;
    if (IsActiveThreadTerminating())
        return;
}
}