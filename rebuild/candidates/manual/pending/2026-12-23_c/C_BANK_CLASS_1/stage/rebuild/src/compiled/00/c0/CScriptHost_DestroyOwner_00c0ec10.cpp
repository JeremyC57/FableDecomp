// CStreamSoundBank::DeleteSample(CSample* sample) -- delete every driver the list at +0x50 finds for the sample (keyed lookup, virtual slot 17), then delete the sample itself (virtual destructor)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EC10, 67 bytes (`ret 4`). Descriptive names (no PDB covers this library):
//   the manifest's "CTCMapwho_ClearMessageQueue" is propagated. Callers: the bank's purge loop 0x00C0EC90 and its
//   destructor helper 0x00C0EC60 (both pass an element of the bank's sample array at +0x2c/+0x34), 0x00C1654C.
// Callees: the typed list's Find (virtual slot 17, +0x44: forwards to the implementation's keyed search; the key is
//   passed by reference, so the argument slot's address is pushed), CStreamSoundBank::DeleteDriver @ 0x00C0EAD0, the sample's
//   scalar deleting destructor (virtual slot 0, `push 1`).
// Shape: deleting the sample, on a polymorphic class: null test, then `call [vtbl]` with 1, after the frame pops.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c0ec10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DeleteSample@CStreamSoundBank@@QAEXPAUCSample@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: CStreamSoundBank and the custom driver use the same sample key and typed driver list.
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CStreamSoundBank.h"
FABLE_STATIC_ASSERT_AT(311, sizeof(CSample)==32);
FABLE_STATIC_ASSERT_AT(312, offsetof(CStreamSoundBank,m_drivers)==0x50);
FABLE_STATIC_ASSERT_AT(313, offsetof(CStreamSoundBank,m_samples)==0x2c);

void CStreamSoundBank::DeleteSample(CSample* sample)
{
    CDriver* driver = m_drivers.FindByKey(sample);
    while (driver) {
        DeleteDriver(driver);
        driver = m_drivers.FindByKey(sample);
    }
    delete sample;
}
