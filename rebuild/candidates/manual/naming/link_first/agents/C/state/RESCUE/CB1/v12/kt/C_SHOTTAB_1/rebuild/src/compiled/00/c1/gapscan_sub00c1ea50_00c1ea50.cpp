// Constant-return member: returns -1. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1ea50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ReadIntoBuffer@CSample@@UAEJPAUCSoundEventManager@@PAUCStreamBuffer@@@Z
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

long CSample::ReadIntoBuffer(CSoundEventManager*,CStreamBuffer*)
{
    return -1;
}
