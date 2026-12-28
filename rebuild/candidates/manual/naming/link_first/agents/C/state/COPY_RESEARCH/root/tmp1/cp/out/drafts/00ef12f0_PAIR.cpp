// NScript::CPersonalScript_EmptyScript::CCrateDeathMarker::Main() -- death-marker crate: alive filter on Me; each round wait for the living hero to come within 5.5 of the marker, spawn a CREATURE_BS_VILLAGER_MALE at it, fade it in (alpha 0 to 1 in 0.05 steps, one per frame), then wait until the hero is dead or more than 8 away, and end the round with a script frame
// Leaf: ?Main@CCrateDeathMarker@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Identity (naming wave 11): ?Main@CCrateDeathMarker@CPersonalScript_EmptyScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F5FC8 slot 1 is stored by the factory 0x00EF1210 registered as "CrateDeathMarker"
// Retail: Fable.exe (TLC, VC7.1) CCrateDeathMarker::Main @ 0x00EF12F0, 693 bytes. Strings: "CREATURE_BS_VILLAGER_MALE" @ 0x012E39D8, "" @ 0x0122D70E; 0.05f @ 0x0125A15C.
// Callees: CScriptThing copy ctor 0x004ABE90, ~CScriptThing 0x004AA840, CIsThingAlive dtor 0x00E241B0, RegisterFilter 0x00F35B10, IsDone 0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF / Over 0x00CBE3EA, CGameScriptInterface slots 7/70/91/510.
// Layout: entity-script base {vptr, Game +4, CScriptThing Me +8} as the landed CTrophiesBriarTrophy::Main 0x00E9D800.
// Shape: the villager is scoped inside the outer while so its destruction precedes the round-closing NewScriptFrame (retail
//   calls 0x004AA840, then slot 7). Retail expands the inline ~CScriptThing only at the fade-loop-top and post-fade IsDone
//   returns and calls 0x004AA840 at the fade-bottom, wait-loop, post-wait and scope-end exits; VC7.1 applies
//   `#pragma inline_depth` at the point it appears inside a body, so inline_depth(0) is toggled around exactly the four
//   out-of-line dtor sites (the call sites then tail-merge as retail does). Without it every site is expanded and the
//   round tail cross-jumps with the 5.5 wait loop.
// Naming wave 35: identity reg 00ef0ce6 "CrateDeathMarker" in 00ef0090; Alloc 00ef1210; vtable 012f5fc8 slot 1; PDB ?Main@CCrateDeathMarker@CPersonalScript_EmptyScript@NScript@@; refs=1; was under-qualified CCrateDeathMarker::Main (wave3/labels_alloc.tsv); PDB ?Main@CCrateDeathMarker@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member (class model unchanged); same bytes.
namespace NScript { class CPredicateBase; }
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
#include "engine/C3DVector.h"
void __cdecl operator delete(void* block);              // 0x00BFE9BC
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CScriptThing;
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::~CScriptThing() { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
bool __fastcall IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance);    // 0x00CBE3EA
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// NScript predicates: the retail models from the shared headers (CPredicateBase: operator() / Clone / ~ slots 0-2; CIsThingAlive: CScriptThing Thing +0x04, 0x10).
#include "engine/CIsThingAlive.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
namespace NScript {
}
namespace NScript {
}
using NScript::CIsThingAlive;

// CEntityScriptBase: the retail model from engine/CEntityScriptBase.h (vtable 0x012C3224, 7 slots, 0x14: Game +0x04, Me +0x08).
#include "engine/CEntityScriptBase.h"

namespace NScript {
class CPersonalScript_EmptyScript {                // the PDB owner script (naming wave 11); only its nested entity class is modelled
public:
    class CCrateDeathMarker;                        // the entity class below (naming wave 11)
};
}
using NScript::CPersonalScript_EmptyScript;
namespace NScript {
class CPersonalScript_EmptyScript::CCrateDeathMarker : public CEntityScriptBase {
public:
private:
        virtual void Main();   // PDB ?Main@<entity>@..@@EAEXXZ: every entity override is private (slot 1)
    virtual void Init();
public:
    virtual CScriptBase* GetParentScript() const;
public:
};
}

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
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
    while (!IsActiveThreadTerminating()) {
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
#pragma inline_depth(0)
                if (IsActiveThreadTerminating())
                    return;
#pragma inline_depth()
            }
            if (IsActiveThreadTerminating())
                return;
#pragma inline_depth(0)
            while (Game->GetHero().IsAlive() && !IsDistanceBetweenThingsOver(Me, Game->GetHero(), 8.0f)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        }
        Game->NewScriptFrame();
    }
}
#pragma inline_depth()

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CPersonalScript_EmptyScript::CCrateDeathMarker& other) { return new NScript::CPersonalScript_EmptyScript::CCrateDeathMarker(other); }
}
