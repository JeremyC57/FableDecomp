// CScriptHost::PurgeUnreferencedOwners() -- while the host's purge flag at +0x48 is set, repeatedly find the first owner in the array at +0x2c (count +0x34) whose reference count is zero and destroy it (its scripts, then the owner), until none is left
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EC90, 78 bytes (`ret`). Descriptive names (no PDB covers this library): the
//   manifest's "UISystem_ProcessInputEventLoop" is propagated. The only caller is the `__stdcall` callback thunk
//   0x00C088C0 (`mov ecx,[esp+4] ; call ; ret 4`). The +0x48 word is the one the landed TryActivate 0x00C0E600 tests.
// Callees: CSample::IsUnreferenced @ 0x00C1EA20 (`cmp word [ecx+1Eh],0 ; sete al`), CScriptHost::DestroyOwner
//   @ 0x00C0EC10 (also deletes the owner, whose destructor drops it from the array).
// Shape: the inner search is `for (i = 0; !found && i < count; ++i)`: after `inc esi` the found test comes first and
//   jumps straight to the destroy call; the exhausted exit tests found again; both destroy arms jump back to the reset.
//   The outer loop is `for (;;) { ... if (!found) break; DestroyOwner(found); }` with found declared inside: a
//   `do { ... if (found) DestroyOwner(found); } while (found);` merges the two arms, re-tests found and swaps ebx/edi.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c0ec90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?PurgeUnreferencedOwners@CScriptHost@@QAEXXZ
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

void CScriptHost::PurgeUnreferencedOwners()
{
    if (Deferred) {
        for (;;) {
            CSample* found = 0;
            for (unsigned long i = 0; !found && i < SampleCount; ++i) {
                CSample* sample = Samples[i];
                if (sample->IsUnreferenced())
                    found = sample;
            }
            if (!found)
                break;
            DestroyOwner(found);
        }
    }
}
