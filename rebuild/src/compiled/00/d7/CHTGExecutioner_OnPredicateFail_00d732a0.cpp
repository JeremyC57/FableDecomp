// NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::OnPredicateFail() -- the executioner died: the mission fails, with the reason text
// Leaf: ?OnPredicateFail@CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D732A0.
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_HangingTreeGoodScript.h (C_SCRIPTNAMES_1).
// Literal (NF418, 2026-11-25): was an extern char whose address was passed `g_PredMsg` (table ?g_PredMsg@@3DA -> 0x012D29D4); now spelled at the use site:
//   "TEXT_QST_030_FAILURE_EXECUTIONER_KILLED", retail's pooled literal at 0x012D29D4 (/GF-merged ??_C@, NF418 CLASSIFICATION.tsv).
// Helper subobject living at obj+0x9c; its method takes a void* stack arg.
// Native member => VC7.1 __fastcall (ecx=this, msg on stack, no edx).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HangingTreeGoodScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::OnPredicateFail()
{
    ParentClass->ReasonForFailing = "TEXT_QST_030_FAILURE_EXECUTIONER_KILLED";
    ParentClass->MissionFailed = true;
}
