// CShowTargetedThingHealthScript::ShowTargetedThingsHealth() -- script thread: whenever the hero targets a different
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
//   living thing, replace the quest-info health bar with one for the new target; when the old target dies and nothing
//   living is targeted, remove the bar. Runs until the thread terminates.
// Leaf: ?ShowTargetedThingsHealth@CShowTargetedThingHealthScript@NScript@@QAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EFF930, 893 bytes (+ int3 padding), plain `ret`.
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; CBaseClass() 0x0099A2D0 / ~CBaseClass 0x0099A2E0; ~CScriptThing
//   0x004AA840 (out-of-line copy); operator delete 0x00BFE9BC; CCharString(const char*, long) 0x0099EBF0 / ~CCharString
//   0x0099EAE0. CGameScriptInterface (quest +0x40) slots 7 NewScriptFrame, 71 GetHeroTargetedThing, 321 DisplayQuestInfo,
//   325 AddQuestInfoBarHealth, 338 RemoveQuestInfoElement (ghidra_out/cgsi_slots_aligned.tsv); CScriptThing slot 75
//   IsAlive (0x004AB130: `PImp && PImp->IsAlive()`) and 76 IsDead (0x004AA890: `!IsAlive()` through the vtable);
//   the thing impl's slots 75 IsAlive and 78 IsEqualTo. Literal ""
//   0x0122D70E; 1.0f pushed; the bar colour is opaque white.
// Layout: CScriptBase is 0x40 bytes in retail (as the landed CQ_HangingTreeEvilScript::MonitorEnemies 0x00D6BE20), the
//   script interface at +0x40. CScriptThing = CBaseClass (vtable) + CCountedPointer {Data, Info} (vtable 0x01238C8C), as the
//   landed CHTG_FreedomFighter::Main 0x00D701C0.
// Shape: the GOTCHAS b18 mixed-dtor recipe: `__forceinline` ~CScriptThing, `#pragma inline_depth(0)` around the two
//   late returns retail sends to the out-of-line copy, and `for (;;) { if (IsActiveThreadTerminating()) return; ... }`.
//   The counted-pointer assignment reads the source's Info then Data first (the landed RemoveParty 0x00D732F0 model).
//   IsAlive and IsDead are inline virtuals expanded on the locals, so IsDead leaves its own virtual IsAlive call.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSHOWTARGETEDTHINGHEALTHSCRIPT_THREAD
#define FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_EQUAL
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CRGBColour.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CShowTargetedThingHealthScript.h"
inline CScriptThing::CScriptThing() { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
inline bool CScriptThing::IsDead() const { return !IsAlive(); }

void NScript::CShowTargetedThingHealthScript::ShowTargetedThingsHealth()
{
    CScriptThing target;
    CScriptThing previous;
    long healthBar = -1;
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        target = Game->GetHeroTargetedThing();
        if ((target.IsAlive() && previous.IsAlive() && !(target == previous)) || (target.IsAlive() && previous.IsDead())) {
            if (IsActiveThreadTerminating())
                return;
            if (healthBar >= 0) {
#pragma inline_depth(0)
                if (IsActiveThreadTerminating())
                    return;
#pragma inline_depth()
                Game->RemoveQuestInfoElement(healthBar);
            }
            Game->DisplayQuestInfo(true);
            healthBar = Game->AddQuestInfoBarHealth(target, CRGBColour(255, 255, 255, 255), "", 1.0f);
        } else if (previous.IsAlive() && target.IsDead()) {
#pragma inline_depth(0)
            if (IsActiveThreadTerminating())
                return;
#pragma inline_depth()
            Game->RemoveQuestInfoElement(healthBar);
        }
        previous = target;
        Game->NewScriptFrame();
    }
}
