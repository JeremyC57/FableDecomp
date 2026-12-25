// CVtable_012b4f74::SetupEventNotification(const SNotificationDesc*) -- adopts a 28-byte notification descriptor, owning a freshly allocated (or reused) buffer when the caller supplies none
// Leaf: ?SetLocalDesc@CSalBufferBase@@MAEHABU_CBUFFERDESC@@@Z
// Naming (R1, 2026-12-24): the self was ?SetupEventNotification@CVtable_012b4f74@@QAEJPBUSNotificationDesc@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3C4E0, 166 bytes (+ int3 padding), `ret 4`. Label correction: the
// catalog files this row under CTCHeroStats (propagated); it is slot 2 of the no-RTTI library vtable 0x012B4F74 (the
// one the base ctor 0x00C3C3B0 stores; it zeroes this descriptor and the flags), in the 0x00C3xxxx library module, so
// the class is named after its vtable. The member name is the catalog's; the real one is unknown.
// Callees: CodaMalloc @ 0x00C3C360 and CodaFree @ 0x00C3C370 (__cdecl statics over two CRT
// imports; the same pair serves `new` of the derived 0x40-byte object in 0x00C3CD00).
// Shape: a caller-supplied buffer releases any owned one and clears the "owned" bit (2); without one the owned buffer
// is reused when the size matches, else freed and reallocated (-5 on failure); both owning paths share the
// `flags | 2` tail. An OLD descriptor mode of 0x80000000 sets flag 0x80, any other clears bit 31; then the descriptor is copied
// (`rep movsd`, 7 dwords) and the buffer word overwritten with the chosen buffer.
// Layout: descriptor copy +0x10 (its size word lands at +0x1C, its buffer at +0x28), flags +0x2C.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CodaMemory.h"
#include "engine/CSalBuffer.h"

int CSalBufferBase::SetLocalDesc(const _CBUFFERDESC& desc)
{
    void* data = desc.pvData;
    if (data == 0) {
        if ((m_ffStatus & 2) && desc.cbSize == m_Desc.cbSize) {
            data = m_Desc.pvData;
        } else {
            if (m_ffStatus & 2)
                CodaFree(m_Desc.pvData);
            data = CodaMalloc(desc.cbSize);
            if (data == 0)
                return -5;
        }
        m_ffStatus |= 2;
    } else {
        if (m_ffStatus & 2)
            CodaFree(m_Desc.pvData);
        m_ffStatus &= ~2;
    }
    if (m_Desc.ffFormat == 0x80000000)
        m_ffStatus |= 0x80;
    else
        m_ffStatus &= 0x7FFFFFFF;
    m_Desc = desc;
    m_Desc.pvData = data;
    return 0;
}
