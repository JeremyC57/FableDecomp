// CDriver::CDriver(CThingSearchOwner* owner, const SSearchRecord& record) -- constructor: own vtable, the owner, a copy of the 20-byte search record, then registration with the owner's host registry
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1E5A0, length 71 bytes.
// Callees: virtual slot 9 (+0x24) of the registry object at owner->m_pHost + 0x50 (the register call; the
// matching destructor 0x00C1E260, landed as "CAIStateGroupBase::PeekThingSearchTools", stores the same
// vtable and calls slot 8 of the same object to unregister).
// Vtable: 0x012B33F0 (no complete-object locator: a no-RTTI module).
// Shape: both arguments loaded first; the vtable store, the owner store, then the record copied as a whole
// plain struct through a re-based pointer (`lea ecx,[esi+8]` + five dword moves through edi); the owner
// ARGUMENT (still in eax) feeds the registration, `this` pushed.
// The manifest label "CScriptModuleBase::SetCoordAxis" is propagated from an unrelated body; the class and
// member names are descriptive.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1e5a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CDriver@@QAE@PAUCSample@@ABUCSoundPlayParameters@@@Z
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

CDriver::CDriver(CSample* sample, const CSoundPlayParameters& params)
    : m_pSample(sample), Params(params)
{
    sample->m_pHost->m_drivers.Add(this);
}
