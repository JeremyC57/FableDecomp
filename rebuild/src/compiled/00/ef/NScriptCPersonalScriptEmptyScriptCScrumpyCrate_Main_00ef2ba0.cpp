// NScript::CPersonalScript_EmptyScript::CScrumpyCrate::Main() -- the scrumpy crate: register an alive-filter over Me, then every frame watch who carries it: while the hero carries it the crate is invisible, a screen message says so and the "Gate" is open, and when he puts it down the gate closes and the crate fades back in; when someone else carries it the crate is dimmed to 0.2, then restored to 0.6 when it is put down
// Leaf: ?Main@CScrumpyCrate@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here). Also: engine/CCountedPointer.h included first (the header's PImp is a by-value CCountedPointer<CScriptThing>, Data +0x04 / Info +0x08; the row never expands its members).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF2BA0, length 882 bytes, plain `ret`.
// Callees: CIsThingAlive filter (vtable 0x012C32F0) over the CScriptThing copy ctor 0x004ABE90 and its out-of-line
// dtor 0x00E241B0, RegisterFilter 0x00F35B10, IsActiveThreadTerminating 0x00F35B30; CCharString 0x0099EBF0 /
// 0x0099EAE0; ~CScriptThing 0x004AA840; CScriptThing slot 63 IsBeingCarriedBy; CGameScriptInterface slots 7
// NewScriptFrame, 72 GetThingWithScriptName, 112 AddScreenMessage, 425 OpenDoor, 426 CloseDoor, 510 EntitySetAlpha.
// Literals "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E, "Gate" 0x012F6324, and the four debug screen messages
// 0x012F632C / 0x012F62F4 / 0x012F62B8 / 0x012F628C.
// Layout: Ego_r.pdb CScrumpyCrate (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
// PMasterData +0x18 (neither used here).
// Shape: the carry waits are `while (!(!x))` (retail's `test al,al ; setne`), the first carry tests plain `if (x)`.
// Naming wave 35: identity reg 00ef0470 "ScrumpyCrate" in 00ef0090; Alloc 00ef2ac0; vtable 012f6270 slot 1; PDB ?Main@CScrumpyCrate@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CScrumpyCrate::Main (wave3/labels_alloc.tsv); PDB ?Main@CScrumpyCrate@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CScrumpyCrate@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
#define FABLE_RETAIL_SCRIPT_FOR_MACRO   // the `for` macro of register_scripts.obj, engine/CEntityScriptBase.h
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "engine/CEmptyData.h"

#include "engine/CPersonalScript_EmptyScript.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }   // 0x00E241B0
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts made the predicate before this Main; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// The endless loop is a `for` under the unit's macro, with the script language's check behind it: FableWin.exe tests a constant and jumps to that check at
//   the head of the loop (0x03AEFADA). With this form VC7.1 calls ~CScriptThing 0x004AA840 where Fable.exe does, without a control.
inline void NScript::CPersonalScript_EmptyScript::CScrumpyCrate::Main()
{
    // Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
    {
        CIsThingAlive alive(Me);
        SetPredicate(alive);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return;
        if (Me.IsBeingCarriedBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating())
                return;
            Game.EntitySetAlpha(Me, 0.0f, true);
            Game.AddScreenMessage("Hero's carrying the scrumpy crate!", GROUP_SELECT_NONE);
            CScriptThing gate = Game.GetThingWithScriptName("Gate");
            Game.OpenDoor(gate);
            while (!(!Me.IsBeingCarriedBy("SCRIPT_NAME_HERO"))) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            Game.AddScreenMessage("Hero's no longer carrying the scrumpy crate!", GROUP_SELECT_NONE);
            Game.CloseDoor(gate);
            Game.EntitySetAlpha(Me, 1.0f, true);
        }
        else if (Me.IsBeingCarriedBy("")) {
            if (IsActiveThreadTerminating())
                return;
            Game.EntitySetAlpha(Me, 0.2f, true);
            Game.AddScreenMessage("Someone other than the hero is carrying the scrumpy crate!", GROUP_SELECT_NONE);
            while (!(!Me.IsBeingCarriedBy(""))) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            Game.EntitySetAlpha(Me, 0.6f, true);
            Game.AddScreenMessage("No one's carrying the scrumpy crate now!", GROUP_SELECT_NONE);
        }
    }
    if (IsActiveThreadTerminating()) return;
}

void* __cdecl operator new(unsigned int size);
inline NScript::CPersonalScript_EmptyScript::CScrumpyCrate::CScrumpyCrate(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(parent.Game, me), ParentClass(parent)
{
    PMasterData = static_cast<CEmptyData*>(data);
}
// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object with the real constructor, as Alloc 0x00EF2AC0 does, so that
//   the compiler writes the class table and Main. Alloc is only declared: its home is a strong function of its own file.
namespace {
void* MakeEntity(NScript::CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me) { return new NScript::CPersonalScript_EmptyScript::CScrumpyCrate(parent, data, me); }
}
