// CStreamSoundBank::DeleteAllSamples() -- deletes the bank's samples from the back until the count at +0x34 is zero
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0EC60, length 40 bytes.
// Callees: the remove @ 0x00C0EC10 (on `this`, one argument: the entry; manifest "CTCMapwho_ClearMessageQueue" is propagated). Shape: the entry table at +0x2c
// is indexed with `count - 1` (`mov edx,[ecx+eax*4-4]`), the count is re-read after every call (the remove decrements it); the loop head is aligned with
// a `lea ebx,[ebx]` nop. The chunk label "CDrawGuildSeal::ClearMessages" is propagated; the class is named by address.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c0ec60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DeleteAllSamples@CStreamSoundBank@@QAEXXZ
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

void CStreamSoundBank::DeleteAllSamples()
{
    while (m_samples.m_count != 0)
        DeleteSample(m_samples.m_data[m_samples.m_count - 1]);
}
