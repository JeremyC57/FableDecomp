// NScript::CPersonalScript_EmptyScript::CBeggar::Main() -- the beggar entity: hold an alive filter over Me, then loop: wait until the hero talks to the beggar, sit him on the floor, wait until the hero talks to him again, stand him up
// Leaf: ?Main@CBeggar@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF3200, 443 bytes; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy ctor @ 0x004ABE90, CEntityScriptBase::SetPredicate @ 0x00F35B10, ~CIsThingAlive @ 0x00E241B0
//         , CEntityScriptBase::IsActiveThreadTerminating @ 0x00F35B30, CCharString(const char*, long)
//          @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0; CScriptThing slot 27 MsgIsTalkedToBy (0x004AABD0); CGameScriptInterface
//          slots 7 NewScriptFrame and 493 EntitySetAsSittingOnFloor (0x008A8C60, ghidra_out/cgsi_slots_aligned.tsv).
//          Literal "SCRIPT_NAME_HERO" @ 0x0125D1C8.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8 (12-byte CScriptThing, vtable 0x01238C8C)} as in the landed entity Mains
//         (CSickChildFishingSpot::Main 0x00ECD530); the CIsThingAlive filter (vtable 0x012C32F0) holds a CScriptThing copy.
// Shape: the landed alive-filter prelude, then `while (!IsActiveThreadTerminating())` around two scripted
//        WAIT_UNTIL(Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) loops written as plain `while (!x)` (retail's neg/sbb/inc bool),
//        each followed by a terminating test and the sit/stand call.
// Identity (naming wave 11): ?Main@CBeggar@CPersonalScript_EmptyScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F636C slot 1 is stored by the factory 0x00EF3120 registered as "Beggar"
// Naming wave 35: identity reg 00ef0406 "Beggar" in 00ef0090; Alloc 00ef3120; vtable 012f636c slot 1; PDB ?Main@CBeggar@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CBeggar::Main (wave3/labels_alloc.tsv); PDB ?Main@CBeggar@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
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
inline void NScript::CPersonalScript_EmptyScript::CBeggar::Main()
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
        while (!Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game->EntitySetAsSittingOnFloor(Me, true);
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        while (!Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game->EntitySetAsSittingOnFloor(Me, false);
        Game->NewScriptFrame();
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CPersonalScript_EmptyScript::CBeggar& other) { return new NScript::CPersonalScript_EmptyScript::CBeggar(other); }
}
