// CUnprovenPointerArray<CUnprovenPointerElement_00C1EB30>::Grow(extra) -- grow pointer storage by the requested number of entries.
// Identity: descriptive; own Grow helper allocates4*(AllocatedCount+extra), copies exactly AllocatedCount DWORDs, deletes oldarray only when countnonzero, replaces Data and increments AllocatedCount; Count+8 belongs same three-word pointerarray based on own append callers 00C1EAA0 constructor appends own object pointer toparent+2C,00C1EBB0 generic append. Original pointer element class and array template/method names unproven; distinct descriptive pointed types avoid repeated one original symbol across independent no-ICF instances. Genuine native pointer new[]/delete[] plus memcpy intrinsics, not STLport or Dinkumware vector fiction.
// Layout: source-proven pointer elements and three-word Data/AllocatedCount/Count shape, no active header or exact original class/PDB identity. No pointed object fields or size accessed. Numeric capacity is not a fabricated vector finish pointer. Allocation byte count and copied extent preserve retail behavior, including zero additional growth.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1eb30 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Grow@?$CPtrArray@PAUCSample@@@@QAEXK@Z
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

#include <string.h>
void* __cdecl operator new[](unsigned int);
void __cdecl operator delete[](void*);
template<class T> void CPtrArray<T>::Grow(unsigned long n)
{
    T* data = new T[m_capacity+n];
    if (m_capacity) {
        memcpy(data,m_data,m_capacity*sizeof(T));
        delete[] m_data;
    }
    m_data=data;
    m_capacity+=n;
}
template void CPtrArray<CSample*>::Grow(unsigned long);
