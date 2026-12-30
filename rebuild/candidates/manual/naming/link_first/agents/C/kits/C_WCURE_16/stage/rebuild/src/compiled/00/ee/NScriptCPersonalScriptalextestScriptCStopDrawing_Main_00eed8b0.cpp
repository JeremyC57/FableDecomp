// NScript::CPersonalScript_alextestScript::CStopDrawing::Main() -- alextest script: until done, hide Me (EntitySetAsDrawable false) once the hero talks to it, hits it, or hits it with any special ability other than ability 14
// Leaf: ?Main@CStopDrawing@CPersonalScript_alextestScript@NScript@@EAEXXZ
// Identity (naming wave 11): ?Main@CStopDrawing@CPersonalScript_alextestScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F58AC slot 1 is stored by the factory 0x00EED7D0 registered as "StopDrawing"
// Retail 0x00EED8B0, 391 bytes. Callees: CScriptThing(const CScriptThing&) 0x004ABE90 (filter member), RegisterFilter
// 0x00F35B10, ~CIsThingAlive 0x00E241B0, IsDone 0x00F35B30, CCharString(const char*, long)
// 0x0099EBF0 / ~CCharString 0x0099EAE0 ("SCRIPT_NAME_HERO" 0x0125D1C8); CScriptThing (vtable 0x01238C8C) slots 21
// MsgIsHitBy, 27 MsgIsTalkedToBy, 41 MsgIsHitBySpecialAbilityFrom(long, name), 42 MsgIsHitByAnySpecialAbilityFrom
// (names from the slot targets 0x004AAB30/0x004AABD0/0x004AAD20/0x004AAD40); CGameScriptInterface slots 7
// NewScriptFrame and 511 EntitySetAsDrawable (rtti-vtables.tsv).
// Layout: Ego_r.pdb CStopDrawing (28 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}, ParentClass +0x14,
// PMasterData +0x18. Filter model as the landed CTH_Trigger_Oakvale::Main 0x00EE0A20.
// Shape: the four hero-name strings are implicit-conversion temporaries of one `||`/`&&` chain (VC's construction
// flags in ebx, `or ebx,N` per temporary, destroyed in reverse after the chain lands in a frame bool); a plain `while`
// after the first IsDone return gives retail's rotated loop (test duplicated at entry and bottom).
// Naming wave 35: identity reg 00eed476 "StopDrawing" in 00eed360; Alloc 00eed7d0; vtable 012f58ac slot 1; PDB ?Main@CStopDrawing@CPersonalScript_alextestScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CStopDrawing::Main (wave3/labels_alloc.tsv); PDB ?Main@CStopDrawing@CPersonalScript_alextestScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member; same bytes.
// Model: the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/EHeroAbility.h"
#include "engine/CPersonalScript_alextestScript.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
using NScript::CIsThingAlive;

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CPersonalScript_alextestScript::CStopDrawing::Main()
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
        bool touched = Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO") || Me.MsgIsHitBy("SCRIPT_NAME_HERO")
                    || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                        && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"));
        if (touched) {
            if (IsActiveThreadTerminating())
                return;
            Game->EntitySetAsDrawable(Me, false);
        }
        Game->NewScriptFrame();
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CPersonalScript_alextestScript::CStopDrawing& other) { return new NScript::CPersonalScript_alextestScript::CStopDrawing(other); }
}
