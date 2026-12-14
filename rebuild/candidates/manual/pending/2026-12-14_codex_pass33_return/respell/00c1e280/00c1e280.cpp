// Leaf: ?CalculateNumBytesToHold16BitData@CDriver@@UAEHXZ
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: private audio types inferred from the five LHA::CDriver slots, format arithmetic and stream alignment.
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
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;

int CDriver::CalculateNumBytesToHold16BitData()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return m_pSample->m_format.GetPCMBufferSize() + m_pSample->GetStreamBlockPadding()
           + m_pSample->GetStreamBlockPrefix();
}
