// CMap::GetPaddedSize @ 0x00c1ea80
// __fastcall long GetPaddedSize(CMap* this)
// sums two base/member footprint helpers plus [this+8]
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1ea80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetPaddedSize@CSample@@QAEJXZ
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

long CSample::GetPaddedSize()
{
    return GetStreamBlockPadding() + GetStreamBlockPrefix() + m_format.m_length;
}
