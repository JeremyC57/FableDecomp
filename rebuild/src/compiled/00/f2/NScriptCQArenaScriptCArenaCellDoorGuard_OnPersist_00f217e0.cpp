// NScript::CQ_ArenaScript::CArenaCellDoorGuard::OnPersist(CPersistContext& context) -- save / load EarlyTalk and ChamTalk (default false) by name
// Leaf: ?OnPersist@CArenaCellDoorGuard@CQ_ArenaScript@NScript@@EAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F217E0, 67 bytes, `ret 4`. Slot 4 of the CArenaCellDoorGuard vtable 0x012F95A8 (slot 0 its scalar deleting destructor,
// slot 1 Main, 3 GetParentScript); FableWin.pdb ?OnPersist@CArenaCellDoorGuard@CQ_ArenaScript@NScript@@EAEXAAVCPersistContext@@@Z; the keys are the PDB
// member names (Ego_r layout, engine/CQ_ArenaScript.h). Callees: CPersistContext::Transfer<bool> 0x004045C0 (twice).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_NSCRIPT
#include "engine/CQ_ArenaScript.h"
#include "engine/CPersistContext.h"

void NScript::CQ_ArenaScript::CArenaCellDoorGuard::OnPersist(CPersistContext& context)
{
    context.Transfer("EarlyTalk", EarlyTalk, false);
    context.Transfer("ChamTalk", ChamTalk, false);
}
