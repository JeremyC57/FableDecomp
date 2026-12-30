// NScript::CV_TravellingHeroesScript::CTH_Trigger_Oakvale::Main() -- Travelling Heroes Oakvale trigger: register an alive-filter over Me, start a script frame, make Me persistent; between the gameflow positions 900 (arena) and 2300 (oracle), unless the hero killed Whisper, spawn the rival hero's whisper creature at Me (script "TH_Whisper"); then remove Me
// Leaf: ?Main@CTH_Trigger_Oakvale@CV_TravellingHeroesScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Identity (naming wave 11): ?Main@CTH_Trigger_Oakvale@CV_TravellingHeroesScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F4364 slot 1 is stored by the factory 0x00EE0930 registered as "TH_Trigger_Oakvale"
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE0A20, 307 bytes (+13 int3), `ret`.
// Identity: the factory record at 0x00EDF0C0 ("TH_Trigger_Oakvale" @ 0x012F40F4, creator 0x00EE0930) builds the object
//   whose vtable 0x012F4364 has this Main in slot 1 (its sibling 0x00EE06B0 is CTH_Trigger_Oakvale_Gossip::Main).
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, the filter registration @ 0x00F35B10, the
//   filter's out-of-line destructor @ 0x00E241B0, IsDone @ 0x00F35B30, CScriptThing (vtable 0x01238C8C) slot 6 GetPos,
//   ~CScriptThing @ 0x004AA840, CCharString(const char*, long) @ 0x0099EBF0 ("TH_Whisper" @ 0x012F4160,
//   "CREATURE_RIVAL_HERO_WHISPER" @ 0x012F4380), ~CCharString @ 0x0099EAE0; CGameScriptInterface slots 7 NewScriptFrame,
//   91 CreateCreature(const CCharString&, const C3DVector&, const CCharString&, bool) (CScriptThing by value), 108
//   RemoveThing(const CScriptThing&, bool, bool), 477 SetThingPersistent(const CScriptThing&, bool).
// Layout = Ego_r.pdb CTH_Trigger_Oakvale (28 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}, ParentClass
//   +0x14 (CV_TravellingHeroesScript*), PMasterData +0x18 (CQ_SunnyvaleMasterData*: PostSavePosition +4, WhisperKilledByHero +0x74).
// Shape: the gossip trigger's body (0x00EE06B0) with the creature spawn in place of the gossip set-up: the two literal
//   names are implicit CCharString conversions built before the other arguments (right to left), the created creature a
//   discarded temporary destroyed first; the handled arm keeps its own RemoveThing + return.
// Naming wave 35: identity reg 00edf0eb "TH_Trigger_Oakvale" in 00eded10; Alloc 00ee0930; vtable 012f4364 slot 1; PDB ?Main@CTH_Trigger_Oakvale@CV_TravellingHeroesScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CTH_Trigger_Oakvale::Main (wave3/labels_alloc.tsv); PDB ?Main@CTH_Trigger_Oakvale@CV_TravellingHeroesScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member; same bytes.
// Model: the master data and the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTH_TRIGGER_OAKVALE_OVERRIDES
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_TravellingHeroesScript.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
using NScript::CIsThingAlive;

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_TravellingHeroesScript::CTH_Trigger_Oakvale::Main()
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
    Game->SetThingPersistent(Me, true);
    if (PMasterData->PostSavePosition > EGP_ARENA && PMasterData->PostSavePosition < EGP_THE_ORACLE) {
        if (IsActiveThreadTerminating())
            return;
        if (PMasterData->WhisperKilledByHero) {
            if (IsActiveThreadTerminating())
                return;
            Game->RemoveThing(Me, false, true);
            return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game->CreateCreature("CREATURE_RIVAL_HERO_WHISPER", Me.GetPos(), "TH_Whisper", false);
        Game->RemoveThing(Me, false, true);
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_TravellingHeroesScript::CTH_Trigger_Oakvale& other) { return new NScript::CV_TravellingHeroesScript::CTH_Trigger_Oakvale(other); }
}
