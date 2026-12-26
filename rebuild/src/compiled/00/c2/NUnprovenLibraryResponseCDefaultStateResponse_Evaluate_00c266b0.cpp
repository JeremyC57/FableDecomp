// CPooledResource::GetPosition(CSoundEventManager* manager, long* remaining) -- a resource that waits for its data has played nothing
// Leaf: ?GetPosition@CPooledResource@@UAEMPAUCSoundEventManager@@PAJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C266B0, 19 bytes; slot 9 of the table 0x012B3FDC.
// Identity (descriptive; libpk has no PDB or RTTI): the table is that of the constructor 0x00C266E0 and the destructor 0x00C26550. Its twelve slots are the functions of
//   CSoundControl (libpk/CSoundControl.h), which the sound event, the event group and the emitter have too; the member is that of CPKVoiceParams at +0x24.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?Evaluate@CDefaultStateResponse@NUnprovenLibraryResponse@@UAEMPAXPAH@Z, on a local class.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPOOLEDRESOURCE_TABLE
#include "libpk/CPooledResource.h"

float CPooledResource::GetPosition(CSoundEventManager* manager, long* remaining)
{
    *remaining = 0;
    return 0.0f;
}
