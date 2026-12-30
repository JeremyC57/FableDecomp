// NScript::CPersonalScript_EmptyScript::CTrappedMan::Main() -- the trapped man on the hill: register an alive filter over Me, run a frame; then, until the script is done, wait for the hero to hit Me, show "You hit the man on the hill!" and, when his health is below 1e-4, "You hit him to the point of death!", once per script frame
// Leaf: ?Main@CTrappedMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Identity (naming wave 11): ?Main@CTrappedMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F6128 slot 1 is stored by the factory 0x00EF1D30 registered as "TrappedMan"
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF1E10, 384 bytes (entity-script vtable slot 1 = Main).
// Callees: CScriptThing(const CScriptThing&) @ 0x004ABE90 (filter member; filter vtable 0x012C32F0), the filter registration
//          @ 0x00F35B10, the filter's out-of-line dtor @ 0x00E241B0, IsDone @ 0x00F35B30, CCharString(const char*, long)
//          @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CScriptThing::MsgIsHitBy (slot 21, +0x54), CGameScriptInterface slots
//          7 NewScriptFrame (+0x1c), 112 AddScreenMessage (+0x1c0) and 264 GetHealth (+0x420); float pool 0x0129BA3C = 1e-4f.
// Layout: Ego_r.pdb CTrappedMan (28 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}, ParentClass +0x14,
//          PMasterData +0x18.
// Shape: the landed CHHUndead::Main filter block; `WAIT_UNTIL(Me.MsgIsHitBy("SCRIPT_NAME_HERO"))` is a `while (!x)` whose
//          neg/sbb/inc bool survives the string temporary's dtor (VC duplicates the test at the loop bottom); the outer
//          loop is a rotated `while (!IsActiveThreadTerminating())`.
// Naming wave 35: identity reg 00ef0b32 "TrappedMan" in 00ef0090; Alloc 00ef1d30; vtable 012f6128 slot 1; PDB ?Main@CTrappedMan@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CTrappedMan::Main (wave3/labels_alloc.tsv); PDB ?Main@CTrappedMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member; same bytes.
// Model: the script's classes are the shared headers' now; no class of its own.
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
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CPersonalScript_EmptyScript.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
using NScript::CIsThingAlive;

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CPersonalScript_EmptyScript::CTrappedMan::Main()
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
        while (!Me.MsgIsHitBy("SCRIPT_NAME_HERO")) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game->AddScreenMessage("You hit the man on the hill!", GROUP_SELECT_NONE);
        if (Game->GetHealth(Me) < 1e-4f) {
            if (IsActiveThreadTerminating())
                return;
            Game->AddScreenMessage("You hit him to the point of death!", GROUP_SELECT_NONE);
        }
        Game->NewScriptFrame();
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CPersonalScript_EmptyScript::CTrappedMan& other) { return new NScript::CPersonalScript_EmptyScript::CTrappedMan(other); }
}
