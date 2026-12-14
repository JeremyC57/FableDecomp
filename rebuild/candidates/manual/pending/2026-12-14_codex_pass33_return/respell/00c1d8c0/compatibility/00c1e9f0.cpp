#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
// Leaf: ?GetStreamBlockPadding@CSample@@QAEJXZ
// Flags: /O2 /Oy /W3
// Descriptive: private audio types inferred from the five LHA::CDriver slots, format arithmetic and stream alignment.
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#include "libpk/CStreamBuffer.h"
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

long CSample::GetStreamBlockPadding()
{
    if (!m_pHost->Payload)
        return 0;
    return GetStreamBlockTail(static_cast<CStreamBlockReader*>(m_pHost->Payload), GetStreamPosition(), m_format.m_length);
}
