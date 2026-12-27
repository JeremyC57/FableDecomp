// CPooledResource::Set3DPosition(CSoundEventManager* manager, const CSoundPosition& position) -- keeps the position
// Leaf: ?Set3DPosition@CPooledResource@@UAEXPAUCSoundEventManager@@ABUCSoundPosition@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26650, 32 bytes; slot 5 of the table 0x012B3FDC.
// Identity (descriptive; libpk has no PDB or RTTI): the table is that of the constructor 0x00C266E0 and the destructor 0x00C26550. Its twelve slots are the functions of
//   CSoundControl (libpk/CSoundControl.h), which the sound event, the event group and the emitter have too; the member is that of CPKVoiceParams at +0x24.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?SetRecord54@CPooledResource@@UAEXJABUSUnprovenRecord_00c26650@@@Z, on a local class.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPOOLEDRESOURCE_TABLE
#include "libpk/CPooledResource.h"

void CPooledResource::Set3DPosition(CSoundEventManager* manager, const CSoundPosition& position)
{
    m_params.Position = position;
}
