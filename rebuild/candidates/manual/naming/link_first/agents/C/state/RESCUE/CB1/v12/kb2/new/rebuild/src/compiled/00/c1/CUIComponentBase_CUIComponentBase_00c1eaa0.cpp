// CSample::CSample(CUIOwner* owner, const SUIRect& rect) -- display-element base constructor: owner at +4, own vtable, the 20-byte rect copied to +8, the two state words (1, 0), then the element registers itself at the end of the owner's element array (+0x2C)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EAA0, 102 bytes (`ret 8`). Descriptive name (no PDB covers this library): the
//   manifest's "NUISystem_CDisplayElement_Constructor" is close but propagated. Vtable 0x012B3404 (no RTTI). Called by
//   the landed derived constructors 0x00C1D880, 0x00C1E050 and 0x00C1E110 (which model it as (owner, rect)); the
//   destructor 0x00C1EB10 removes the element again through the pointer-array Remove 0x00C1EBF0.
// Callees: the element array's Grow @ 0x00C1EB30 (thiscall, slot count).
// Shape: the inline pointer-array Add over `lea edi,[eax+2Ch]` (count read before data, `inc dword ptr`); the rect is
//   an init-list copy through `lea ecx,[esi+8]`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1eaa0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CSample@@QAE@PAVCStreamSoundBank@@ABUCAudioFormat@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: memory sample path. See PROOF.md.
#define FABLE_RETAIL_MEMORY_SAMPLE_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CStreamSoundBank.h"
FABLE_STATIC_ASSERT(sizeof(CSample)==0x20);
FABLE_STATIC_ASSERT(sizeof(CMemorySample)==0x28);
FABLE_STATIC_ASSERT(offsetof(CStreamSoundBank,m_samples)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CMemorySample,Data)==0x20);

CSample::CSample(CStreamSoundBank* host,const CAudioFormat& format)
    : m_pHost(host),m_format(format),m_state(1),m_references(0)
{
    host->m_samples.Add(this);
}
