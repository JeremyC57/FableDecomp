// NScript::CQ_ArenaScript::CNeedle::OnPersist(CPersistContext& context) -- save / load EarlyTalk, ChamTalk (default false) and HintNumber (default 0) by name
// Leaf: ?OnPersist@CNeedle@CQ_ArenaScript@NScript@@EAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F21720, 96 bytes, `ret 4`. Slot 4 of the CNeedle vtable 0x012F911C (slot 0 its scalar deleting destructor,
// slot 1 Main, 3 GetParentScript); FableWin.pdb ?OnPersist@CNeedle@CQ_ArenaScript@NScript@@EAEXAAVCPersistContext@@@Z; the keys are the PDB
// member names (Ego_r layout, engine/CQ_ArenaScript.h). Callees: CPersistContext::Transfer<bool> 0x004045C0 (twice), Transfer<long> 0x00410BE0.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_NSCRIPT
#include "engine/CQ_ArenaScript.h"
#include "engine/CPersistContext.h"

void NScript::CQ_ArenaScript::CNeedle::OnPersist(CPersistContext& context)
{
    context.Transfer("EarlyTalk", EarlyTalk, false);
    context.Transfer("ChamTalk", ChamTalk, false);
    context.Transfer("HintNumber", HintNumber, 0L);
}
