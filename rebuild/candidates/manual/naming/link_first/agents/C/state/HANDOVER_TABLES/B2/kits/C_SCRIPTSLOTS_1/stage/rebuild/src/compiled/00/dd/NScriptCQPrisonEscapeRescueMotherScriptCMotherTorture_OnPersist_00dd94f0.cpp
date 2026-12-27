// NScript::CQ_PrisonEscapeRescueMotherScript::CMotherTorture::OnPersist(CPersistContext& context) -- saves/loads BrainState by name (default 0L)
// Leaf: ?OnPersist@CMotherTorture@CQ_PrisonEscapeRescueMotherScript@NScript@@EAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DD94F0, 35 bytes, thiscall, `ret 4`; calls CPersistContext::Transfer<long> 0x00410BE0 (??$Transfer@J@CPersistContext@@QAEXPBDAAJABJ@Z, already bound).
// Identity (naming wave 35, family op): reg 00dd2f52 "MotherTorture" in 00dd2ce0; Alloc 00dd68a0; vtable 012dc108 slot 4; PDB ?OnPersist@CMotherTorture@CQ_PrisonEscapeRescueMotherScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was _unattributed::PersistTransfer_BrainState_00dd94f0.
//   ?OnPersist@CMotherTorture@CQ_PrisonEscapeRescueMotherScript@NScript@@EAEXAAVCPersistContext@@@Z in Ego_r.pdb / FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv). The persisted keys are the PDB member names.
// Was: CPersistable_00dd94f0::PersistTransfer_BrainState_00dd94f0(CPersistContext* context) -- persists the BrainState dword at +0x1c with a zero default Retail: Fable.exe (TLC, VC7.1) function @ 0x00DD94F0, oracle length 35... (catalog stand-in _unattributed).
// Class: the class model of the landed Alloc row 0x00DD68A0 (rebuild/src/compiled/00/dd/NScriptCQPrisonEscapeRescueMotherScriptCMotherTorture_Alloc_00dd68a0.cpp); the PDB OnPersist declaration added; its long BrainState. CPersistContext: engine/CPersistContext.h. Only this member is graded.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_PRISONESCAPERESCUEMOTHERSCRIPT_MOTHERTORTURE
#define FABLE_RETAIL_CQ_PRISONESCAPERESCUEMOTHERSCRIPT_MOTHERTORTURE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CPersistContext.h"
#include "engine/CQ_PrisonEscapeRescueMotherScript.h"

void NScript::CQ_PrisonEscapeRescueMotherScript::CMotherTorture::OnPersist(CPersistContext& context)
{
    context.Transfer("BrainState", BrainState, 0L);
}
