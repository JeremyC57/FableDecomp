// CScriptHost::DeleteGroup(CDriverGroup* group) -- deletes one driver group of the bank (null is allowed); `this` is not used
// Leaf: ?DeleteGroup@CScriptHost@@QAEXPAUCDriverGroup@@@Z
// Naming (NE3, 2026-12-22): was CTCMapwho::OnDie(Obj*) (the manifest label); the landed caller called it DeleteWatcher. The object is the sound bank's numbered driver group (libpk/CDriverGroup.h).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EB20, `ret 4`. Caller DeleteAllGroups 0x00C0EB40.
// Callees: CDriverGroup::~CDriverGroup 0x00C1E850; operator delete (MSVCR71 import thunk 0x00BFE9BC).
#include "libpk/CDriverGroup.h"
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
#include "libpk/CScriptHost.h"

void __cdecl operator delete(void* block);   // MSVCR71 import thunk 0x00BFE9BC

void CScriptHost::DeleteGroup(CDriverGroup* group)
{
    delete group;
}
