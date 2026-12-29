// NScript::CPersonalScript_EmptyScript::CCrateDeathMarker::Main() -- death-marker crate: alive filter on Me; each round wait for the living hero to come within 5.5 of the marker, spawn a CREATURE_BS_VILLAGER_MALE at it, fade it in (alpha 0 to 1 in 0.05 steps, one per frame), then wait until the hero is dead or more than 8 away, and end the round with a script frame
// Leaf: ?Main@CCrateDeathMarker@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Identity (naming wave 11): ?Main@CCrateDeathMarker@CPersonalScript_EmptyScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F5FC8 slot 1 is stored by the factory 0x00EF1210 registered as "CrateDeathMarker"
// Retail: Fable.exe (TLC, VC7.1) CCrateDeathMarker::Main @ 0x00EF12F0, 693 bytes. Strings: "CREATURE_BS_VILLAGER_MALE" @ 0x012E39D8, "" @ 0x0122D70E; 0.05f @ 0x0125A15C.
// Callees: CScriptThing copy ctor 0x004ABE90, ~CScriptThing 0x004AA840, CIsThingAlive dtor 0x00E241B0, RegisterFilter 0x00F35B10, IsDone 0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF / Over 0x00CBE3EA, CGameScriptInterface slots 7/70/91/510.
// Layout: entity-script base {vptr, Game +4, CScriptThing Me +8} as the landed CTrophiesBriarTrophy::Main 0x00E9D800.
// Shape: the villager is scoped inside the outer loop so its destruction precedes the round-closing NewScriptFrame (retail
//   calls 0x004AA840, then slot 7). Both `for` loops stand under the unit's macro (FABLE_RETAIL_SCRIPT_FOR_MACRO): with it
//   VC7.1 expands ~CScriptThing at the check at the head of the fade loop and at the one behind it, and calls 0x004AA840 at the others, as Fable.exe does.
// Naming wave 35: identity reg 00ef0ce6 "CrateDeathMarker" in 00ef0090; Alloc 00ef1210; vtable 012f5fc8 slot 1; PDB ?Main@CCrateDeathMarker@CPersonalScript_EmptyScript@NScript@@; refs=1; was under-qualified CCrateDeathMarker::Main (wave3/labels_alloc.tsv); PDB ?Main@CCrateDeathMarker@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member; same bytes.
// Model: the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_SCRIPT_FOR_MACRO   // the `for` macro of register_scripts.obj, engine/CEntityScriptBase.h
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CPersonalScript_EmptyScript.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
bool __fastcall IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance);    // 0x00CBE3EA
using NScript::CIsThingAlive;

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
// The endless loop is a `for` under the unit's macro, with the script language's check behind it: FableWin.exe tests a constant and jumps to that check at
//   the head of the loop (0x03AE9969, and 0x03AE9B08 for the fade). With this form VC7.1 calls ~CScriptThing 0x004AA840 where Fable.exe does, without a control.
inline void NScript::CPersonalScript_EmptyScript::CCrateDeathMarker::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return;
        while (!(Game->GetHero().IsAlive() && IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 5.5f))) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CScriptThing villager = Game->CreateCreature("CREATURE_BS_VILLAGER_MALE", Me.GetPos(), "", false);
            Game->EntitySetAlpha(villager, 0.0f, true);
            for (float alpha = 0.0f; alpha <= 1.0f; alpha += 0.05f) {
                if (IsActiveThreadTerminating())
                    return;
                Game->EntitySetAlpha(villager, alpha, true);
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            while (Game->GetHero().IsAlive() && !IsDistanceBetweenThingsOver(Me, Game->GetHero(), 8.0f)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        }
    }
    if (IsActiveThreadTerminating()) return;
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CPersonalScript_EmptyScript::CCrateDeathMarker& other) { return new NScript::CPersonalScript_EmptyScript::CCrateDeathMarker(other); }
}
