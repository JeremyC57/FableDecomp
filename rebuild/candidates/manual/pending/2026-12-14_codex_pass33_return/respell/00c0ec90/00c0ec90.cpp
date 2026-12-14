// Leaf: ?PurgeUnreferencedOwners@CScriptHost@@QAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: CScriptHost and the custom driver use the same sample key and typed driver list.
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
FABLE_STATIC_ASSERT_AT(311, sizeof(CSample)==32);
FABLE_STATIC_ASSERT_AT(312, offsetof(CScriptHost,Drivers)==0x50);
FABLE_STATIC_ASSERT_AT(313, offsetof(CScriptHost,Samples)==0x2c);

void CScriptHost::PurgeUnreferencedOwners()
{
    if (Deferred) {
        for (;;) {
            CSample* found = 0;
            for (unsigned long i = 0; !found && i < SampleCount; ++i) {
                CSample* sample = Samples[i];
                if (sample->IsUnreferenced())
                    found = sample;
            }
            if (!found)
                break;
            DestroyOwner(found);
        }
    }
}
