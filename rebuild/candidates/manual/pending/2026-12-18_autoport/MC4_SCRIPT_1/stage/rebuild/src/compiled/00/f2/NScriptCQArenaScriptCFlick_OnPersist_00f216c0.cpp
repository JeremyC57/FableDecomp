// NScript::CQ_ArenaScript::CFlick::OnPersist(CPersistContext& context) -- save / load EarlyTalk, ChamTalk (default false) and HintNumber (default 0) by name
// Leaf: ?OnPersist@CFlick@CQ_ArenaScript@NScript@@EAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F216C0, 96 bytes, `ret 4`. Slot 4 of the CFlick vtable 0x012F8FE8 (slot 0 its scalar deleting destructor,
// slot 1 Main, 3 GetParentScript); FableWin.pdb ?OnPersist@CFlick@CQ_ArenaScript@NScript@@EAEXAAVCPersistContext@@@Z; the keys are the PDB
// member names (Ego_r layout, engine/CQ_ArenaScript.h). Callees: CPersistContext::Transfer<bool> 0x004045C0 (twice), Transfer<long> 0x00410BE0.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_NSCRIPT
#include "engine/CQ_ArenaScript.h"
#include "engine/CPersistContext.h"

void NScript::CQ_ArenaScript::CFlick::OnPersist(CPersistContext& context)
{
    context.Transfer("EarlyTalk", EarlyTalk, false);
    context.Transfer("ChamTalk", ChamTalk, false);
    context.Transfer("HintNumber", HintNumber, 0L);
}
