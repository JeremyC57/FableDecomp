// CStreamedSample::GetBlockCount() -- the module's total frame count divided by the owner's frames-per-second
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1D850, length 33 bytes (+15 int3). The manifest label
// "CTCCreatureNavigation::IsPosNavLineOfSightTo" is propagated (the real one is the landed 0x006CBA20). This body belongs to
// the no-RTTI script-module timer class whose vtable is 0x012B32A0 (slot 1 = 0x00C1D8C0 UpdateState, the only caller
// besides 0x00C1D979); its siblings are FramesRemaining 0x00C1D7D0, the frame sum 0x00C1D7F0 and the seconds-remaining
// twin 0x00C1D820 (same divide over FramesRemaining).
// Callees: the frame sum @ 0x00C1D7F0 (two frame queries + the count at +0x08), the frame-rate source's virtual slot 2
// (`call [edx+8]`) reached through the owner (+0x04) -> +0x04.
// Shape: the unsigned quotient (`xor edx,edx ; div ecx`); the frame count is a named local so it is computed first and
// parked in edi (the bare `a() / b()` expression calls the divisor first).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1d850 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetBlockCount@CStreamedSample@@QAEKXZ
// Flags: /O2 /Oy /W3
// Descriptive: reader arithmetic at 00C1D8C0 and 00C1D950, streamed sample table 012B32A0.
#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
FABLE_STATIC_ASSERT_AT(311, sizeof(CSample)==32);
FABLE_STATIC_ASSERT_AT(312, offsetof(CScriptHost,Drivers)==0x50);
FABLE_STATIC_ASSERT_AT(313, offsetof(CScriptHost,Samples)==0x2c);

#include "libpk/CStreamBlockReader.h"

FABLE_STATIC_ASSERT_AT(314, offsetof(CStreamedSample,m_position)==32);

unsigned long CStreamedSample::GetBlockCount()
{
    const unsigned long bytes = GetPaddedSize();
    const unsigned long blockSize = static_cast<CStreamBlockReader*>(m_pHost->Payload)->GetBlockSize();
    return bytes / blockSize;
}
