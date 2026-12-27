// NScript::CQ_MinionClifftopChaseScript::CMagicBarrier::Main() -- a guild magic barrier: alive filter on Me, spawn the two red forcefield halves at Me turned 90 degrees; until the parent quest opens the barrier, respawn both idle halves whenever both are gone; then remove them, play the two "_OFF" effects, tell the hero the guildmaster unlocked the barrier and remove Me
// Leaf: ?Main@CMagicBarrier@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Inline-budget: `#pragma inline_depth(0)` round the definition of ~CIsThingAlive -- Fable.exe expands the filter's destructor behind SetPredicate and calls ~CScriptThing 0x004AA840 in it,
//   at 0x00DA4E62. VC7.1 has ~CScriptThing expanded in the destructor (84 bytes) and then calls it: score 78 against a limit of 74, 1,384 bytes for 1,389. The flag was tried first: with 202 values
//   of /d2inlT and /d2inlS the function is equal at T51 to T63 only, and there ??_GCScriptThing 0x004AB170 (87 bytes) gets 30: its ~CScriptThing, to be expanded, has the same score, 63, as
//   the one in ~CIsThingAlive, to be called. No value gives both.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DA4E30, 1389 bytes; entity-script Main.
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, CBaseClass dtor 0x0099A2E0, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / 0x0099EAE0, operator delete 0x00BFE9BC; CScriptThing slots
//   6 GetPos, 75 IsAlive; the thing impl's slots 10 GetHeading, 75 IsAlive; GameCalls slots 7 NewScriptFrame, 100 CreateEffect,
//   108 RemoveThing, 274 HeroReceiveMessageFromGuildMaster, 474 EntitySetFacingAngle.
// Data: "NEW_RED_FORCEFIELD_01/02" 0x012C7D6C / 0x012C7D54, "..._IDLE_01/02" 0x012C354C / 0x012C3530, "..._IDLE_01/02_OFF"
//   0x012C3470 / 0x012C3450, "TEXT_QST_045_GUILDMASTER_UNLOCKED_BARRIER" 0x012D74E4, "" 0x0122D70E, 0.0f 0x0122DEDC,
//   90.0f 0x012B7B74.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14; KilledMinionFieldGenerator +0x4c (Ego_r.pdb, FableWin.pdb).
// Shape: the same script as the landed CATO_MagicBarrier::Main 0x00CFD6C0 with one wait loop. The release and ~CScriptThing are expanded for the temporaries of the two respawn
//   assignments, which stand in the loop, and called at every way out; VC7.1 decides both by itself.
//   Retail length 1389 bytes (the row's 1392 includes the 3-byte pad).
// Naming wave 35: identity reg 00da36f0 "MagicBarrier" in 00da34b0; Alloc 00da4d40; vtable 012d74c8 slot 1; PDB ?Main@CMagicBarrier@CQ_MinionClifftopChaseScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CMagicBarrier::Main (wave3/labels_alloc.tsv); PDB ?Main@CMagicBarrier@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CMagicBarrier@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
#include "fable_compiler.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE
#include "engine/EScriptAIPriority.h"
#include "engine/EScriptEntityMoveType.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CQ_MinionClifftopChaseScript.h"
#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline CScriptThing::~CScriptThing() { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
#pragma inline_depth(0)
inline NScript::CIsThingAlive::~CIsThingAlive() { }
#pragma inline_depth()
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* thing = PImp.operator->(); if (!thing) return NullCoord; return thing->GetPos(); }   // 0x004AA980
inline float CScriptThing::GetAngleXY() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return 0.0f; float angle = imp->GetAngleXY(); return angle; }   // 0x004AAA40
inline bool BothGone(const CScriptThing& a, const CScriptThing& b) { return !a.IsAlive() && !b.IsAlive(); }
class NScript::CQ_MinionClifftopChaseScript::CMagicBarrier : public CEntityScriptBase {
protected:
    CQ_MinionClifftopChaseScript& ParentClass;          // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // slot 1
};

void NScript::CQ_MinionClifftopChaseScript::CMagicBarrier::Main()
{
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    CScriptThing barrier1 = Game->CreateEffect("NEW_RED_FORCEFIELD_01", Me.GetPos(), "", 0.0f, false, false);
    CScriptThing barrier2 = Game->CreateEffect("NEW_RED_FORCEFIELD_02", Me.GetPos(), "", 0.0f, false, false);
    if (barrier1.IsAlive() && barrier2.IsAlive()) {
        if (IsActiveThreadTerminating())
            return;
        Game->EntitySetFacingAngle(barrier1, barrier1.GetAngleXY() + 90.0f, true);
        Game->EntitySetFacingAngle(barrier2, barrier2.GetAngleXY() + 90.0f, true);
    }
    while (!ParentClass.KilledMinionFieldGenerator) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (BothGone(barrier1, barrier2)) {
            if (IsActiveThreadTerminating())
                return;
            barrier1 = Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_01", Me.GetPos(), "", 0.0f, false, false);
            barrier2 = Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_02", Me.GetPos(), "", 0.0f, false, false);
        }
    }
    if (IsActiveThreadTerminating())
        return;
    Game->RemoveThing(barrier1, false, true);
    Game->RemoveThing(barrier2, false, true);
    Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_01_OFF", Me.GetPos(), "", 0.0f, false, false);
    Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_02_OFF", Me.GetPos(), "", 0.0f, false, false);
    Game->HeroReceiveMessageFromGuildMaster("TEXT_QST_045_GUILDMASTER_UNLOCKED_BARRIER", "", true, true);
    Game->RemoveThing(Me, false, true);
}
