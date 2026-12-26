// CAIStateGroupBase::PeekThingSearchTools  @ 0x00c1e260
// __fastcall, returns CThingSearchTools*
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The callee is a subobject at (field4->field4) + 0x50. Its vptr is at its own
//   offset 0; we call vtable slot 8 (0x20), passing the outer 'this' as the arg.
//   vtable literal written into this->vptr
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1e260 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CDriver@@QAE@XZ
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

CDriver::~CDriver()
{
    m_pSample->m_pHost->m_drivers.Remove(this);
}
