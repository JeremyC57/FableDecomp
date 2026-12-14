#define FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33
#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33
// NScript::CV_AssassinAttacksScript::WatchForAssassinDead(CScriptThing assassin) -- the per-assassin "WatchForAssassinDead" spawned thread of the Assassin Attacks quest: every script frame ask the assassin who killed it; once someone has, hand the hero the OBJECT_QUEST_CARD_ASSASSIN_ATTACKS card (first kill only), record the kill region, clear that region's active-assassin flag and, when the killer is the hero, bump the region's kill count and award the assassin experience; stop when the assassin dies unkilled or the thread is terminated
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: ?WatchForAssassinDead@CV_AssassinAttacksScript@NScript@@QAEXVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E39140, 967 bytes (`ret 0Ch`: the by-value CScriptThing, destroyed by the callee).
// Identity: Ego_r.pdb / FableWin.pdb ?WatchForAssassinDead@CV_AssassinAttacksScript@NScript@@QAEXVCScriptThing@@@Z; its
//   spawner stores 0x00E39140 in a CSpawnedFunc1<CV_AssassinAttacksScript, CScriptThing> (vtable 0x012E37BC) named
//   "WatchForAssassinDead" (0x012E37D8) at 0x00E39081.
// Callees: CBaseClass() 0x0099A2D0 / ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC, ~CScriptThing 0x004AA840,
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0, CCharString copy
//   0x0099EC30, ~CCharString 0x0099EAE0, CCharString::operator= 0x0099EFB0, CBasicString<char>::Compare 0x00411570,
//   GetRegionIdForRegion 0x00E38290; inline CScriptThing wrappers MsgWhoKilledMe (slot 19), IsNull (77), IsAlive (75),
//   GetName (1, null arm CScriptThing::NullString 0x0143E8EC); Game slots 7 NewScriptFrame, 15 GetRegionName,
//   128 GiveHeroExperience, 295 GiveHeroQuestCardDirectly, 655 GetActiveQuestName.
// Data: "OBJECT_QUEST_CARD_ASSASSIN_ATTACKS" 0x012E3814, "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E;
//   pGlobalScriptDef 0x0143E90C +0x3E4 = Ego_r CScriptDef::AssassinExperience (+0x418; 13 Dinkumware vectors ahead).
// Layout (retail = Ego_r.pdb - 0x14, STLport vector 12 bytes): RegionOfMostRecentKill +0x54, RegionInfo[5] +0x58
//   (RegionData {name, count +4, max +8, assassinActive +0xC}), RegionKillCounts +0xA8, GivenQuestCard +0xB6.
// Shape: ~CScriptThing is __forceinline; retail expands it (with the by-value parameter's) at the loop-terminate exit and
//   the two terminate checks after a kill, and calls 0x004AA840 at the other four exits: those `return`s are written
//   under `#pragma inline_depth(0)`.
//   The loop is `for(;;) { if (IsActiveThreadTerminating()) return; ...; Game.NewScriptFrame(); }` with the killed and
//   died-alive exits written as `break` to the function end: that gives retail's rotated loop and shared cleanup tail.
#include "fable_compiler.h"
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#include "fable_string.h"
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#define FABLE_RETAIL_NSCRIPT

#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) {}
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
// Inline-budget: the retail watch expands the null-arm copy here, but
// the separately called slot 19 calls the copy constructor. The ordinary
// member definition in this TU emits 57 bytes against that owner's 40.
// Fidelity: this local expansion has no retail entry or vtable slot.
// The shared public PImp view permits the same null test and dispatch.
static inline CScriptThing MsgWhoKilledMe(const CScriptThing& thing) {
    if (thing.PImp.IsNull()) return thing;
    return thing.PImp->MsgWhoKilledMe();
}
inline bool CScriptThing::IsAlive() const {return !PImp.IsNull() && PImp->IsAlive();}
inline bool CScriptThing::IsNull() const {return PImp.IsNull() || PImp->IsNull();}
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other) {PImp = other.PImp; return *this;}
// CGameScriptInterfaceBase is the retail abstract script interface from the shared headers (FABLE_RETAIL_NSCRIPT
//   opt-in: CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x0126009C, 917 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterfaceBase.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
// agentNF60: std::vector is the shared STLport 4.6 vector (stlport/fable_containers.h; was a local namespace-std stand-in).
#include "stlport/fable_containers.h"
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_DEATH_WATCH_PASS32
#define FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_GETREGIONIDFORREGION
#include "engine/CV_AssassinAttacksScript.h"

void NScript::CV_AssassinAttacksScript::WatchForAssassinDead(CScriptThing assassin)
{
    CScriptThing killer;
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        killer = MsgWhoKilledMe(assassin);
        if (!killer.IsNull()) {
            if (IsActiveThreadTerminating())
                return;
            if (IsActiveThreadTerminating())
                return;
            if (!GivenQuestCard) {
                if (IsActiveThreadTerminating())
#pragma inline_depth(0)
                    return;
#pragma inline_depth()
                Game.GiveHeroQuestCardDirectly("OBJECT_QUEST_CARD_ASSASSIN_ATTACKS", Game.GetActiveQuestName(), true);
                GivenQuestCard = true;
            }
            RegionOfMostRecentKill = Game.GetRegionName();
            AA_LocationIdentifier region = GetRegionIdForRegion(RegionOfMostRecentKill);
            RegionInfo[region].assassinActive = false;
            if (ScriptTextEquals(killer.GetName(), "SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating())
#pragma inline_depth(0)
                    return;
#pragma inline_depth()
                RegionKillCounts[region] = ++RegionInfo[region].count;
                Game.GiveHeroExperience(pGlobalScriptDef->AssassinExperience);
            }
            break;
        }
        if (!assassin.IsAlive()) {
            if (IsActiveThreadTerminating())
#pragma inline_depth(0)
                return;
#pragma inline_depth()
            break;
        }
        Game.NewScriptFrame();
    }
#pragma inline_depth(0)
}
#pragma inline_depth()