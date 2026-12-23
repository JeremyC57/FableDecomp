// NScript::CQ_HeroSoulsMotherScript::CHS_Screamer::OnPredicateFail() -- a screamer died: count it, fill the bar, and for the super screamer restart its timer and end its effect and attack
// Leaf: ?OnPredicateFail@CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_HeroSoulsMotherScript.h (C_SCRIPTNAMES_1).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D83F20, length 114 bytes.
// Callees: CGameScriptInterface (global @ 0x0143E8F8, and the script's own Game at +4) slots 89 SetTimer(long, long),
// 108 RemoveThing(const CScriptThing&, bool, bool) with (false, true), 543 EntityEndScreamerSuperAttackThing.
// Data: the script def @ 0x0143E90C (the bar increment float at +0xc78, the super-screamer timer time at +0xc84).
// Layout = Ego_r.pdb CHS_Screamer (44 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}, ParentClass
// +0x14 (CQ_HeroSoulsMotherScript*: retail ScreamersAlive +0x58, BarToFill +0x5c, GotSuperScreamer +0x65,
// NewSuperScreamerTimer +0x68 -- the PDB offsets sit 0x18 higher), PMasterData +0x18, SuperScreamer +0x1c,
// SuperScreamerEffect +0x20.
// Shape: `BarToFill += def` loads the def first (`fld def ; fadd member`); the parent is re-read for every access.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_HeroSoulsMotherScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/fable_script_def_global.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8

void NScript::CQ_HeroSoulsMotherScript::CHS_Screamer::OnPredicateFail()
{
    --ParentClass.ScreamersAlive;
    ParentClass.BarToFill += pGlobalScriptDef->HS_ScreamerInc;
    if (SuperScreamer) {
        ParentClass.GotSuperScreamer = false;
        pDSTGame->SetTimer(ParentClass.NewSuperScreamerTimer.TimerIndex, pGlobalScriptDef->HS_SecondsBeforeNewSuperScreamer);
        Game->RemoveThing(SuperScreamerEffect, false, true);
        Game->EntityEndScreamerSuperAttackThing(Me);
    }
}
