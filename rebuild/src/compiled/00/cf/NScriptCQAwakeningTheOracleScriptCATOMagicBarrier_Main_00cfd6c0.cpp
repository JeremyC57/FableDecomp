// NScript::CQ_AwakeningTheOracleScript::CATO_MagicBarrier::Main() -- an Arena magic barrier: alive filter on Me, spawn the two red forcefield halves at Me turned 90 degrees; while the parent's stage is below 3 (else while its counter is positive) respawn both idle halves whenever both are gone; then remove them, play the two "_OFF" effects and remove Me
// Leaf: ?Main@CATO_MagicBarrier@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CFD6C0, 1504 bytes; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, CCountedPointer operator= 0x00704580, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / 0x0099EAE0; CScriptThing slots 6 GetPos, 75 IsAlive;
//   the thing impl's slots 10 GetHeading, 75 IsAlive; GameCalls slots 7, 100 CreateEffect, 108 RemoveThing,
//   474 EntitySetFacingAngle.
// Data: "NEW_RED_FORCEFIELD_01/02" 0x012C7D6C / 0x012C7D54, "..._IDLE_01/02" 0x012C354C / 0x012C3530, "..._IDLE_01/02_OFF"
//   0x012C3470 / 0x012C3450, "" 0x0122D70E, 0.0f 0x0122DEDC, 90.0f 0x012B7B74.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (TabletsCollected +0x4c, FinalSummonersAlive +0x60).
// Shape: the respawn test goes through an inline helper taking const CScriptThing& (BothGone), so its IsAlive calls stay
//   virtual; the first test on the locals is devirtualised and the inline IsAlive expands.
// Naming wave 35: identity reg 00cfb3f3 "ATO_MagicBarrier" in 00cfb080; Alloc 00cfd5d0; vtable 012c7d38 slot 1; PDB ?Main@CATO_MagicBarrier@CQ_AwakeningTheOracleScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CATO_MagicBarrier::Main (wave3/labels_alloc.tsv); PDB ?Main@CATO_MagicBarrier@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CATO_MagicBarrier@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CATO_MAGICBARRIER_ONE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CScriptThing;
template <> CCountedPointer<CScriptThing>& CCountedPointer<CScriptThing>::operator=(const CCountedPointer<CScriptThing>&);   // 0x00704580
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/C3DVector.h"
#include "engine/CQ_AwakeningTheOracleScript.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Home 0x004AAA40, the same text; Fable.exe has it expanded twice in this function.
inline float CScriptThing::GetAngleXY() const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return 0.0f;
    float angle = imp->GetAngleXY();
    return angle;
}
namespace {
inline bool BothGone(const CScriptThing& a, const CScriptThing& b) { return !a.IsAlive() && !b.IsAlive(); }
}

void NScript::CQ_AwakeningTheOracleScript::CATO_MagicBarrier::Main()
{
    SetPredicate(NScript::CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    CScriptThing barrier1 = Game->CreateEffect("NEW_RED_FORCEFIELD_01", Me.GetPos(), "", 0.0f, false, false);
    CScriptThing barrier2 = Game->CreateEffect("NEW_RED_FORCEFIELD_02", Me.GetPos(), "", 0.0f, false, false);
    if (barrier1.IsAlive() && barrier2.IsAlive()) {
        if (IsActiveThreadTerminating()) return;
        Game->EntitySetFacingAngle(barrier1, barrier1.GetAngleXY() + 90.0f, true);
        Game->EntitySetFacingAngle(barrier2, barrier2.GetAngleXY() + 90.0f, true);
    }
    if (ParentClass->TabletsCollected < 3) {
        if (IsActiveThreadTerminating()) return;
        while (ParentClass->TabletsCollected < 3) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
            if (BothGone(barrier1, barrier2)) {
                if (IsActiveThreadTerminating()) return;
                barrier1.PImp = Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_01", Me.GetPos(), "", 0.0f, false, false).PImp;
                barrier2.PImp = Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_02", Me.GetPos(), "", 0.0f, false, false).PImp;
            }
        }
        if (IsActiveThreadTerminating()) return;
    } else {
        if (IsActiveThreadTerminating()) return;
        while (ParentClass->FinalSummonersAlive > 0) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
            if (BothGone(barrier1, barrier2)) {
                if (IsActiveThreadTerminating()) return;
                barrier1.PImp = Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_01", Me.GetPos(), "", 0.0f, false, false).PImp;
                barrier2.PImp = Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_02", Me.GetPos(), "", 0.0f, false, false).PImp;
            }
        }
        if (IsActiveThreadTerminating()) return;
    }
    Game->RemoveThing(barrier1, false, true);
    Game->RemoveThing(barrier2, false, true);
    Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_01_OFF", Me.GetPos(), "", 0.0f, false, false);
    Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_02_OFF", Me.GetPos(), "", 0.0f, false, false);
    Game->RemoveThing(Me, false, true);
}