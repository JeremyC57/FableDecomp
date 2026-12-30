// NScript::CV_TravellingHeroesScript::CTH_Trigger_Oakvale_Gossip::Main() -- Travelling Heroes Oakvale gossip trigger: register an alive-filter over Me, start a script frame, make Me persistent; between the gameflow positions 900 (arena) and 2300 (oracle), unless the hero killed Whisper, set up the Oakvale guild whisper gossip; then remove Me
// Leaf: ?Main@CTH_Trigger_Oakvale_Gossip@CV_TravellingHeroesScript@NScript@@EAEXXZ
// Identity (naming wave 11): ?Main@CTH_Trigger_Oakvale_Gossip@CV_TravellingHeroesScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F4304 slot 1 is stored by the factory 0x00EE05C0 registered as "TH_Trigger_Oakvale_Gossip"
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE06B0, 298 bytes (+6 int3), `ret`.
// Label correction: the catalog row says CTH_Trigger_Oakvale::Main; the factory record at 0x00EDF119 (`push 1Ch`, the
//   name "TH_Trigger_Oakvale_Gossip" @ 0x012F40D8, creator 0x00EE05C0) builds the object whose vtable 0x012F4304 has this
//   Main in slot 1, so the class is CTH_Trigger_Oakvale_Gossip (CTH_Trigger_Oakvale's Main is 0x00EE0A20).
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, the filter registration @ 0x00F35B10, the
//   filter's out-of-line destructor @ 0x00E241B0, IsDone @ 0x00F35B30 (five times); CGameScriptInterface slots 7
//   NewScriptFrame, 477 SetThingPersistent(const CScriptThing&, bool) (vtable 0x01260F0C slot 477 = 0x0088E5A0) and 108
//   RemoveThing(const CScriptThing&, bool, bool); CV_TravellingHeroesScript::GossipSetup(CCharString, CCharString,
//   CCharString, CCharString) @ 0x00EE07E0 (four by-value strings built in their argument slots with CCharString(const
//   char*, long) @ 0x0099EBF0: "TravHero Whisper", "TEXT_AI_GOSSIP_WHISPER_OAKVALE", "VILLAGE_GUILD_COMPLEX_INSIDE",
//   "FACTION_GUILD").
// Layout = Ego_r.pdb CTH_Trigger_Oakvale(_Gossip) (28 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8},
//   ParentClass +0x14 (CV_TravellingHeroesScript*; WhisperCutscenePlayed at retail +0x7C = PDB +0x90 - 0x14), PMasterData
//   +0x18 (CQ_SunnyvaleMasterData*: PostSavePosition +4, WhisperKilledByHero +0x74).
// Shape: the landed CHHUndead::Main 0x00E95E80 opening; every step re-tests IsActiveThreadTerminating() with a plain return; the three
//   RemoveThing tails are written per branch (VC7.1 merges the first and last, the middle keeps its own copy).
// Naming wave 35: identity reg 00edf155 "TH_Trigger_Oakvale_Gossip" in 00eded10; Alloc 00ee05c0; vtable 012f4304 slot 1; PDB ?Main@CTH_Trigger_Oakvale_Gossip@CV_TravellingHeroesScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CTH_Trigger_Oakvale_Gossip::Main (wave3/labels_alloc.tsv); PDB ?Main@CTH_Trigger_Oakvale_Gossip@CV_TravellingHeroesScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member; same bytes.
// Model: the master data and the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTH_TRIGGER_OAKVALE_GOSSIP_OVERRIDES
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
inline void NScript::CV_TravellingHeroesScript::CTH_Trigger_Oakvale_Gossip::Main()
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
        } else if (ParentClass.WhisperCutscenePlayed) {
            if (IsActiveThreadTerminating())
                return;
            Game->RemoveThing(Me, false, true);
        } else {
            if (IsActiveThreadTerminating())
                return;
            ParentClass.GossipSetup("TravHero Whisper", "TEXT_AI_GOSSIP_WHISPER_OAKVALE", "VILLAGE_GUILD_COMPLEX_INSIDE",
                                     "FACTION_GUILD");
            Game->RemoveThing(Me, false, true);
        }
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_TravellingHeroesScript::CTH_Trigger_Oakvale_Gossip& other) { return new NScript::CV_TravellingHeroesScript::CTH_Trigger_Oakvale_Gossip(other); }
}
