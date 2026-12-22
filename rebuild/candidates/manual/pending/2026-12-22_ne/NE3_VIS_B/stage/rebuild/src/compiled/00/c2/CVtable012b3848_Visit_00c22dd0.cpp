// CFindResourceByEmitterVisitor::Visit(CPooledResource* resource) -- remember the visited resource (+4) when its emitter id (+0x40: m_params +0x24, EmitterId +0x1C) equals the searched one (+8)
// Leaf: ?Visit@CFindResourceByEmitterVisitor@@UAEXPAVCPooledResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C22DD0, 18 bytes, thiscall, `ret 4`.
// Identity: slot 0 of the two-slot vtable 0x012B3848 (slot 1 its scalar deleting destructor 0x00C242D0), sent by CSoundEventSet::FindWithField24 0x00C21FA0 and FindWithField10 0x00C21FF0.
//   libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the compare against the key member, then the plain store of the argument.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#include "libpk/CPooledResource.h"
#include "libpk/CSoundEventSetVisitors.h"

void CFindResourceByEmitterVisitor::Visit(CPooledResource* resource)
{
    if (resource->m_params.EmitterId == m_emitterId)
        m_pFound = resource;
}
