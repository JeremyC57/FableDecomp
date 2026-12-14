// CMemorySample::CopyData(void* buffer) -- copy the object's data block (+0x20, size +8) into buffer; -1 when it holds no data, else 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1E090, 44 bytes, thiscall, `ret 4`.
// Identity (descriptive): slot 2 of the non-RTTI vtable 0x012B33A4 (slot 0 its scalar deleting destructor 0x00C1E0F0,
//   slot 1 0x00C1EA50); libpk has no PDB or RTTI, so the class is named by its vtable.
// Shape: the inline `memcpy` intrinsic (`rep movsd` of size/4, `rep movsb` of size&3).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1e090 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?CopyData@CMemorySample@@UAEJPAX@Z
// Flags: /O2 /Oy /W3
// Descriptive: memory sample path. See PROOF.md.
#define FABLE_RETAIL_MEMORY_SAMPLE_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
FABLE_STATIC_ASSERT(sizeof(CSample)==0x20);
FABLE_STATIC_ASSERT(sizeof(CMemorySample)==0x28);
FABLE_STATIC_ASSERT(offsetof(CScriptHost,Samples)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CMemorySample,Data)==0x20);

#include <string.h>
long CMemorySample::CopyData(void* out)
{
    if (!Data) return -1;
    memcpy(out,Data,m_format.m_length);
    return 0;
}
