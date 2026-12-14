// CMemorySample::CMemorySample(CUIOwner*, void*, void*, const SUIRect&) -- UI display-element constructor: base constructor with (owner, rect), own vtable, the second and third arguments stored at +0x20 / +0x24
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1E050, 46 bytes (+2 int3 padding). Callee: the display-element base
// constructor @ 0x00C1EAA0 (owner, 20-byte rect copied by value into +0x8; registers the element in the owner's list at
// +0x2C; base vtable 0x012B3404). Own vtable 0x012B33A4 (no-RTTI module). Caller 0x00C0E7B5 (`new` of 0x28 bytes).
// Label: the manifest "CStringAndCage::CStringAndCage" (eight camera-mode parameters) is propagated; this body takes
// four arguments (`ret 10h`). The sibling 0x00C1E110 (landed, five arguments, EH-framed) has the same base; the class is
// named by address in the same way.
// Shape: the two argument stores are init-list members; the base constructor's arguments are pushed right to left.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1e050 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CMemorySample@@QAE@PAVCScriptHost@@PAXIABUCAudioFormat@@@Z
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

CMemorySample::CMemorySample(CScriptHost* host,void* data,unsigned int riff,const CAudioFormat& format)
    : CSample(host,format),Data(data),ContainsRiffEncoding(riff)
{
}
