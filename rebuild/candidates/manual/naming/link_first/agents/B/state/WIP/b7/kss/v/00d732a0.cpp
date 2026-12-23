// NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::OnPredicateFail() -- the executioner was killed: note the reason and fail the mission.
// Leaf: ?OnPredicateFail@CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D732A0, 31 bytes, thiscall; slot 5 of the vftable 0x012D29B8, which only the constructor 0x00D73220 stores.
// Callee: CCharString::operator=(const char*) 0x0099EFE0.
// Name: Ego_r.pdb and FableWin.pdb.
// Literal (NF418, 2026-11-25): "TEXT_QST_030_FAILURE_EXECUTIONER_KILLED", retail's pooled literal at 0x012D29D4.
// Layout: ParentClass +0x14; ReasonForFailing +0x9C and MissionFailed +0x4B of the script, from the shared header.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS
#include "engine/CQ_HangingTreeGoodScript.h"
void NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::OnPredicateFail()
{
    ParentClass->ReasonForFailing = "TEXT_QST_030_FAILURE_EXECUTIONER_KILLED";
    ParentClass->MissionFailed = true;
}
