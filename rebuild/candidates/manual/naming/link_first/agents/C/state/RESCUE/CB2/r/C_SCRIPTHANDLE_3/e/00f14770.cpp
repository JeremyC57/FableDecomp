// NScript::CQ_ArenaScript::CCham::Main() -- arena Cham (CQ_ArenaScript): unset Me as an opinion source, put Me in FACTION_HERO, make Me unkillable
// Leaf: ?Main@CCham@CQ_ArenaScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
//   and keep him out of the combo multiplier, wait until the arena sets ChamLeaving, take Me under scripted control
//   (priority 4, retried each frame), walk to GuardingDoorMarkerLeft and remove Me once the walk is done
// Identity (naming wave 11): ?Main@CCham@CQ_ArenaScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F8FB4 slot 1 is stored by the factory 0x00F14670 registered as "Cham"
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F14770, 517 bytes (528 with padding); entity-script vtable slot 1 (Main).
// Callees: CBaseObject ctor 0x0099A380 / dtor 0x0099A430, scripted-thing handle (vtable 0x0127094C) IsValid 0x00CD23B9 /
//   Release 0x00CD2770 / MoveToPosition 0x007E72F0 (slot 4) / IsPerformingScriptTask 0x007E7450 (slot 26) / dtor 0x007E74D0,
//   CScriptThing dtor 0x004AA840 / slot 6 GetPos, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0, operator delete 0x00BFE9BC,
//   CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30; CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity,
//   72 GetThingWithScriptName, 108 RemoveThing, 517 EntitySetAsKillable, 526 EntitySetAsToAddToComboMultiplierWhenHit,
//   601 EntitySetInFaction, 623 EntityUnsetAsOpinionSource. Literals "FACTION_HERO" 0x0126C3A4, "GuardingDoorMarkerLeft" 0x012F8FD0.
// Layout: Ego_r.pdb CCham (28 bytes, the CQ_ArenaScript one): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
//   PMasterData +0x18; CQ_ArenaScript::ChamLeaving PDB +0xcc = retail +0xb4 (CScriptBase is 0x14 smaller in retail).
// Shape: the inline-once destructor band (landed 0x00EDD060 idiom): the first wait loop's terminating return expands the
//   handle's generated destructor, every other exit calls the out-of-line copy 0x007E74D0 (tail-merged with the normal end);
//   the handle is a destructor-less view destroyed by hand per exit.
// Naming wave 35: identity reg 00f0fc46 "Cham" in 00f0fb70; Alloc 00f14670; vtable 012f8fb4 slot 1; PDB ?Main@CCham@CQ_ArenaScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CCham::Main (wave3/labels_alloc.tsv); PDB ?Main@CCham@CQ_ArenaScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member (class model unchanged); same bytes.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CQ_ArenaScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"

void NScript::CQ_ArenaScript::CCham::Main()
{
    TRetVoid _Fail_Val;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    Game.EntityUnsetAsOpinionSource(Me, false);
    Game.EntitySetInFaction(Me, "FACTION_HERO");
    Game.EntitySetAsKillable(Me, false, false);
    Game.EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    while (!ParentClass.ChamLeaving) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    seh_me.MoveToPosition(Game.GetThingWithScriptName("GuardingDoorMarkerLeft").GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);
    while (seh_me.IsPerformingScriptTask()) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game.RemoveThing(Me, false, true);
}
