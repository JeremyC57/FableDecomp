// NScript::CQ_HangingTreeEvilScript::OnPersist(CPersistContext& context) -- saves/loads QuestStartScreenShown by name (default false)
// Leaf: ?OnPersist@CQ_HangingTreeEvilScript@NScript@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D69450, 33 bytes, thiscall, `ret 4`; calls CPersistContext::Transfer<bool> 0x004045C0 (??$Transfer@_N@CPersistContext@@QAEXPBDAA_NAB_N@Z, already bound).
// Identity (naming wave 35, family op): outer script vtable 012d1f98 slot 4 (slot 1 RegisterMain pushes "Main" 0x012C2F94); enclosing 00d69480 (slot 2) registers 8 entity scripts whose PDB Alloc outer is CQ_HangingTreeEvilScript; PDB ?OnPersist@CQ_HangingTreeEvilScript@NScript@@; refs=1; was _unattributed::PersistTransfer_QuestStartScreenShown_00d69450.
//   ?OnPersist@CQ_HangingTreeEvilScript@NScript@@UAEXAAVCPersistContext@@@Z in Ego_r.pdb / FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv). The persisted keys are the PDB member names.
// Was: CPersistable_00d69450::PersistTransfer_QuestStartScreenShown_00d69450(CPersistContext* context) -- persists the "QuestStartScreenShown" flag at +0x54 Retail: Fable.exe (TLC, VC7.1) function @ 0x00D69450, oracle length... (catalog stand-in _unattributed).
// Classes: all from the shared headers.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CPersistContext.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HangingTreeEvilScript.h"

void NScript::CQ_HangingTreeEvilScript::OnPersist(CPersistContext& context)
{
    context.Transfer("QuestStartScreenShown", QuestStartScreenShown, false);
}
