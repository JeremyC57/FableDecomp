// CScriptHost::DeleteAllScripts() -- destroy every script registered in the host's list at +0x50: delete its first entry (whose destructor unlinks it) until the list is empty
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EAF0, 41 bytes (`ret`). Descriptive names (no PDB covers this library):
//   the manifest's "CTCMapwho_ClearAllMappedActorsFromUI" is propagated. Called from the host destructor (0x00C0ED15;
//   host vtable 0x012B25A8, the landed CScriptHost_00c0e600 of TryActivate 0x00C0E600).
// Callees: the typed list's GetFirst (virtual slot 11, +0x2c; list vtable 0x012B2350), CScriptHost::DeleteDriver
//   @ 0x00C0EAD0 (`delete script`: destructor 0x00C1E260 unlinks the script from this list through slot 8).
// Shape: the list address is kept in esi, `this` in edi; the loop is rotated and the result never leaves eax.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c0eaf0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DeleteAllScripts@CScriptHost@@QAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: CScriptHost and the custom driver use the same sample key and typed driver list.
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
FABLE_STATIC_ASSERT_AT(311, sizeof(CSample)==32);
FABLE_STATIC_ASSERT_AT(312, offsetof(CScriptHost,Drivers)==0x50);
FABLE_STATIC_ASSERT_AT(313, offsetof(CScriptHost,Samples)==0x2c);

void CScriptHost::DeleteAllScripts()
{
    CDriver* driver = Drivers.GetFirst();
    while (driver) {
        DeleteDriver(driver);
        driver = Drivers.GetFirst();
    }
}
