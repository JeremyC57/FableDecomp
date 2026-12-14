// Leaf: ?ReadIntoBuffer@CStreamedSample@@UAEJPAUCSoundEventManager@@PAUCStreamBuffer@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: slot 1 of the streamed sample issues the stream reader request.
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#include "libpk/CStreamBuffer.h"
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

// Same two fields as the previous dispatch owner. The specific source type
// and meaning of the option word remain unknown.
struct CModeSource {
    unsigned char Unrecovered00[0x7b4];
    long m_mode;
};
struct CModeOwner {
    unsigned char Unrecovered00[0x38];
    CModeSource* m_pSource;
};

long CStreamedSample::ReadIntoBuffer(CSoundEventManager* manager, CStreamBuffer* buffer)
{
    if (!m_pHost->Payload)
        return -1;
    bool ok = static_cast<CStreamBlockReader*>(m_pHost->Payload)->Read(
        GetFirstBlock(), GetBlockCount(), GetReadLength(),
        buffer->GetPoolData(manager), buffer, static_cast<CModeOwner*>(m_pHost->Owner)->m_pSource->m_mode);
    return ok ? 0 : -1;
}
