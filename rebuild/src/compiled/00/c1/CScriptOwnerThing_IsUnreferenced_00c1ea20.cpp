// CSample::IsUnreferenced() const -- true when the object's 16-bit reference count (+0x1E) is zero
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1EA20, 10 bytes: xor eax,eax ; cmp word ptr [ecx+1Eh],ax ; sete al ; ret
// Identity (descriptive): the landed CStreamSoundBank::DeleteUnreferencedSamples 0x00C0EC90 (its only caller, 0x00C0ECB1) binds
//   ?IsUnreferenced@CSample@@QBE_NXZ to this address and destroys the owner when it returns true. The same
//   +0x1E word is incremented by 0x00C1EA30 and decremented by 0x00C1EA40 (the reference count). The catalog's
//   "CManager::GetKeyPressed" is a propagated label. No PDB covers libpk.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1ea20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsUnreferenced@CSample@@QBE_NXZ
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

bool CSample::IsUnreferenced() const
{
    return m_references == 0;
}
