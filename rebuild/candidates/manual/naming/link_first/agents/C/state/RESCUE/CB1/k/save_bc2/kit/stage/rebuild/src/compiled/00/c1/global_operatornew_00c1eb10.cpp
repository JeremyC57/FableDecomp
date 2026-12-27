// CSample::~CSample() -- takes the sample out of the pointer array of its bank
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EB10, 19 bytes. Stores the class's own table 0x012B3404, then removes itself from the array at +0x2C
//   (m_samples) of the bank m_pHost (+4).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1eb10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CSample@@UAE@XZ
// Flags: /O2 /Oy /W3
// Inline-budget: depth zero keeps the deleting slot calling the real destructor.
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

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
CSample::~CSample()
{
    m_pHost->m_samples.Remove(this);
}
