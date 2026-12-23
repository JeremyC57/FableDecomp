// NScript::CQ_TraderConflictGoodScript::CTraderToRescue::OnPredicateFail() -- the trader was killed: the quest fails with its text
// Leaf: ?OnPredicateFail@CTraderToRescue@CQ_TraderConflictGoodScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_TraderConflictGoodScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DFB100, length 131 bytes (padded to 144), `ret`.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (the empty literal @ 0x0122D70E), CScriptThing
// slot 18 MsgIsKilledBy(const CCharString&) (+0x48, 0x004AAAF0), ~CCharString @ 0x0099EAE0,
// CWideString::CWideString(const wchar_t*) @ 0x0099B6B0 (L"TEXT_QST_B11_QUEST_FAILED_TRADERS_DIED" @ 0x012DEC88),
// CGameScriptInterface slot 655 GetActiveQuestName() (+0xa3c, by value) and slot 289 SetQuestAsFailed (+0x484:
// name, true, message, true), ~CWideString @ 0x0099B510.
// Layout = Ego_r.pdb CTraderToRescue (32 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8},
// ParentClass +0x14, PMasterData +0x18, BarIndex +0x1c.
// Shape: the killed-by string is a named local in its own block with the result in a bool declared outside (retail
// `lea edx ; push edx`); the message is a named local built before any argument push.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_TRADERCONFLICTGOODSCRIPT_TRADERTORESCUE
#define FABLE_RETAIL_CQ_TRADERCONFLICTGOODSCRIPT_CTRADERTORESCUE_VIRTUALS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_TraderConflictGoodScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_TraderConflictGoodScript::CTraderToRescue::OnPredicateFail()
{
    bool killed;
    {
        CCharString anyone("");
        killed = Me.MsgIsKilledBy(anyone);
    }
    if (killed)
    {
        CWideString message(L"TEXT_QST_B11_QUEST_FAILED_TRADERS_DIED");
        Game->SetQuestAsFailed(Game->GetActiveQuestName(), true, message, true);
    }
}
