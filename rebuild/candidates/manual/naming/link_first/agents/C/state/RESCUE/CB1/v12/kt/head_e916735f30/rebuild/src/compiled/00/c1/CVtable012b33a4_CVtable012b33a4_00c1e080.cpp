// CMemorySample::~CMemorySample() -- empty virtual destructor of the libpk class with vtable 0x012B33A4: own vtable, then the base CSample destructor (tail jump)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E080, 11 bytes: `mov dword ptr [ecx],offset vtable 0x012B33A4 ; jmp 0x00C1EB10`.
// Identity: a destructor is named by the vtable it stores first. 0x012B33A4 has no complete-object locator (no-RTTI
//   libpk module, no PDB), so the class is named by its vtable as its landed constructor 0x00C1E050 is (CVtable_<va>, the
//   catalog's ??_7 convention). That constructor calls the base constructor 0x00C1EAA0 first, and the base destructor
//   0x00C1EB10 (CSample, named by its own stored vtable) is the jump target here.
//   The class's deleting destructor 0x00C1E0F0 calls this row, then operator delete 0x00BFE9BC.
//   The catalog label "CChunkedFileChunk::~CChunkedFileChunk" is propagated across this byte-twin shape and is wrong.
// Shape: an empty user destructor of a derived polymorphic class stores its own vtable and tail-jumps to the out-of-line
//   base destructor.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1e080 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CMemorySample@@UAE@XZ
// Flags: /O2 /Oy /W3
// Inline-budget: depth zero keeps the deleting slot calling the real destructor.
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

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
CMemorySample::~CMemorySample()
{
}
