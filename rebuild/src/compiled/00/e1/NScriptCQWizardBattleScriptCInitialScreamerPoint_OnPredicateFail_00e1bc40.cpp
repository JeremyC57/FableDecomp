// NScript::CQ_WizardBattleScript::CInitialScreamerPoint::OnPredicateFail() -- empty override (the entity does nothing when its predicate fails)
// Leaf: ?OnPredicateFail@CInitialScreamerPoint@CQ_WizardBattleScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E1BC40, 1 bytes: ret.
// Identity (naming wave 35, family ent): reg 00e1ab12 "InitialScreamerPoint" in 00e1a990; Alloc 00e1bb80; vtable 012e10cc slot 5; PDB ?OnPredicateFail@CInitialScreamerPoint@CQ_WizardBattleScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00e1bc40.
//   ?OnPredicateFail@CInitialScreamerPoint@CQ_WizardBattleScript@NScript@@EAEXXZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Empty member hook. __fastcall this=ecx. (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_WIZARDBATTLESCRIPT_CINITIALSCREAMERPOINT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_WizardBattleScript.h"

void NScript::CQ_WizardBattleScript::CInitialScreamerPoint::OnPredicateFail()
{
}
