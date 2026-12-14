// <unattributed>::GetAlignedPosition() -- Member20 - Query()
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1D7D0, oracle length 17 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
// The manifest label for this body is propagated across byte-identical bodies and is NOT trusted;
// the class is modelled from the bytes only and the name below describes what the code does.
//
// Retail bytes:  push esi ; mov esi,ecx ; call Query ; mov ecx,[esi+20h] ; sub ecx,eax ; mov eax,ecx ; pop esi ; ret
// The difference between the long at +0x20 and a no-argument __fastcall query @ 0x00C1E9C0 on the
// same object (the manifest calls the callee CWorldMap::GetNextRegionOnRouteTo, a propagated label).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1d7d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetAlignedPosition@CStreamedSample@@QAEKXZ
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

unsigned long CStreamedSample::GetAlignedPosition()
{
    return m_position - GetStreamBlockPrefix();
}
