// CScriptHost::DeleteAllGroups() -- deletes every driver group of the bank (list at +0x74): the first one (whose destructor unlinks it) until the list is empty
// Leaf: ?DeleteAllGroups@CScriptHost@@QAEXXZ
// Naming (NE3, 2026-12-22): was CScriptHost::DeleteAllWatchers() over a CWatcher list. The object is the sound bank's numbered driver group (libpk/CDriverGroup.h).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EB40, 41 bytes (`ret`). The twin of DeleteAllScripts 0x00C0EAF0 over the list at +0x74
//   (class table 0x012B23F0). Called from the bank's destructor (0x00C0ED0E).
// Callees: the typed list's GetFirst (virtual slot 11, +0x2c), CScriptHost::DeleteGroup 0x00C0EB20.
// Shape: the list address is kept in esi, `this` in edi; the loop is rotated and the result never leaves eax.
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
#include "libpk/CScriptHost.h"

void CScriptHost::DeleteAllGroups()
{
    CDriverGroup* group = Groups.GetFirst();
    while (group) {
        DeleteGroup(group);
        group = Groups.GetFirst();
    }
}
