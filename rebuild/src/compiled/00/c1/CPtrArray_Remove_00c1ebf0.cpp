// CPtrArray::Remove(CDisplayElement* value) -- finds the last slot holding the value, shifts the later entries down one and drops the count
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EBF0, 75 bytes (`ret 4`). Descriptive name (no PDB covers this library): the
//   manifest's "Vector_RemoveByValue" is a generic placeholder. Byte-identical to 0x00C1E900: the same pointer-array
//   template {data, capacity, count} instantiated over the owner's display-element list (+0x2C); caller the display
//   element's destructor 0x00C1EB10 (`m_pOwner->m_elements.Remove(this)`), the counterpart of the constructor
//   0x00C1EAA0 that adds it.
// Shape: Find inlined (backward scan `for (i = count - 1; i >= 0 && idx < 0; --i)`), the shift loop compares unsigned
//   against `count - 1` re-read every pass (the stores may alias the count); an absent value still decrements the
//   count, as retail does.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1ebf0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Remove@?$CPtrArray@PAUCSample@@@@QAEXPAUCSample@@@Z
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

template<class T> void CPtrArray<T>::Remove(T entry)
{
    for (unsigned long i=Find(entry);i<m_count-1;++i)
        m_data[i]=m_data[i+1];
    --m_count;
}
template void CPtrArray<CSample*>::Remove(CSample*);
