// NScript::CV_FishermanScript::CFishermanWasp::Main() -- the wasp-quest fisherman entity script: register an alive-filter over Me, start a frame, and
// Inline-budget: #pragma inline_depth(0) -- a written-out `return` at the end. Fable.exe calls the implicit ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 at every exit; the class table
//   needs the body in sight (??_G 0x007E7520, 87 bytes, has it expanded). Without the pragma Main expands the call there (217 v 162 bytes).
// Leaf: ?Main@CFishermanWasp@CV_FishermanScript@NScript@@EAEXXZ
// unless the script is done set the hero as Me's best enemy target and keep running frames until it is done
// Identity (naming wave 11): ?Main@CFishermanWasp@CV_FishermanScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012EA0EC slot 1 is stored by the factory 0x00E7BA40 registered as "FishermanWasp"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E7BB30, length 162 bytes (padded to 176), `ret`.
// Callees: CScriptThing copy ctor @ 0x004ABE90, the filter registration @ 0x00F35B10 (on `this`), ~CIsThingAlive
// @ 0x00E241B0 (out of line in this module), IsDone @ 0x00F35B30, CBaseObject::CBaseObject @ 0x0099A380 (the
// scripted-thing handle's root), ~CScriptGameResourceObjectScriptedThingBase @ 0x007E74D0 (labelled
// ~CScriptGameResourceObjectMovieBase), CGameScriptInterface slots 7 NewScriptFrame (+0x1C), 70 GetHero (+0x118) and
// 451 GiveThingBestEnemyTarget (+0x70C) (ghidra_out/cgsi_slots_aligned.tsv). Vtables: CIsThingAlive 0x012C32F0,
// CScriptGameResourceObjectScriptedThingBase 0x0127094C.
// Layout (the CEntityScriptBase prefix of the landed entity scripts): vptr, Game +4, CScriptThing Me +8.
// Shape: the landed CSickChildFishingSpot/CHHUndead::Main prelude (block-scoped filter); the handle is a function-scope
// local after an early `if (IsActiveThreadTerminating()) return;` (a block-scoped handle shares the filter's frame words, retail keeps
// a 0x20-byte frame); a scripted-thing handle local (never used) built after
// the done test, so its out-of-line dtor runs after the `do { NewScriptFrame(); } while (!IsActiveThreadTerminating());` loop;
// `Game->GiveThingBestEnemyTarget(Me, Game->GetHero())` fetches the outer vtable before the inner call.
// Naming wave 35: identity reg 00e7b655 "FishermanWasp" in 00e7b4e0; Alloc 00e7ba40; vtable 012ea0ec slot 1; PDB ?Main@CFishermanWasp@CV_FishermanScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CFishermanWasp::Main (wave3/labels_alloc.tsv); PDB ?Main@CFishermanWasp@CV_FishermanScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member (class model unchanged); same bytes.
// Model: the local handle and script classes are gone; the handle keeps its implicit destructor over CCountedPointer<T>.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CV_FISHERMANSCRIPT_CFISHERMANWASP
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CV_FishermanScript.h"
inline CScriptThing::~CScriptThing() { }
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }

void NScript::CV_FishermanScript::CFishermanWasp::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase seh;
    Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
