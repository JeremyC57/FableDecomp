// CTCMapwho::OnDie @ 0x00c0ead0
// Static/free style: pointer param on stack, ret 4 (stdcall).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   cdecl free function @ 0xbfe9bc
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c0ead0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DeleteDriver@CStreamSoundBank@@QAEXPAUCDriver@@@Z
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

void CStreamSoundBank::DeleteDriver(CDriver* driver)
{
    delete driver;
}
