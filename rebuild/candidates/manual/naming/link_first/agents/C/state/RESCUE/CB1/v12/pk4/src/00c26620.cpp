// CPooledResource::SetUserPitch(CSoundEventManager* manager, float pitch) -- keeps the pitch
// Leaf: ?SetUserPitch@CPooledResource@@UAEXPAUCSoundEventManager@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26620, 10 bytes; slot 3 of the table 0x012B3FDC.
// Identity (descriptive; libpk has no PDB or RTTI): the table is that of the constructor 0x00C266E0 and the destructor 0x00C26550. Its twelve slots are the functions of
//   CSoundControl (libpk/CSoundControl.h), which the sound event, the event group and the emitter have too; the member is that of CPKVoiceParams at +0x24.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?SetDword_00c26620@CClass_00c26620@@QAEXJJ@Z, on a local class.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPOOLEDRESOURCE_TABLE
#include "libpk/CPooledResource.h"

void CPooledResource::SetUserPitch(CSoundEventManager* manager, float pitch)
{
    m_params.Pitch = pitch;
}
