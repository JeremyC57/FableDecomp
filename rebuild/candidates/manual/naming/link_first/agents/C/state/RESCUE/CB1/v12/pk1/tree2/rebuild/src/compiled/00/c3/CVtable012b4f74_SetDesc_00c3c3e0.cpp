// CVtable_012b4f74::SetDesc(const SBufferDesc& desc) -- copy the 28-byte buffer descriptor in, allocate the buffer when the descriptor carries none (-5 on failure, state bit 1 = owned), flag format 0x80000000 (bit 7) and mark the descriptor set (bit 0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3C3E0, length 98 bytes (`ret 4`).
// Callees: AllocBuffer @ 0x00C3C360 (__cdecl, forwards to the allocation hook at 0x0139C97C).
// Label: the catalog's CShaderRenderManager::SetProjectionTransform is propagated. The object is the no-RTTI class
// with vtable 0x012B4F74 (landed ctor 0x00C3C3B0 clears the seven-word record at +0x10 and the state at +0x2c;
// landed Close 0x00C3C450 frees +0x28 when state bit 1 is set): the record's seventh word IS the buffer pointer
// (+0x28), which is why the slot-3 setup 0x00C3C4E0 reads the caller's buffer from desc+0x18.
// Shape: one struct assignment (`rep movsd` x7 through ebp = &m_desc); the null test re-reads the copied member.
// Leaf: ?Create@CSalBufferBase@@QAEHABU_CBUFFERDESC@@@Z
// Naming (R1, 2026-12-24): the self was ?SetDesc@CVtable_012b4f74@@QAEJABUSBufferDesc@@@Z.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CodaMemory.h"
#include "engine/CSalBuffer.h"

int CSalBufferBase::Create(const _CBUFFERDESC& desc)
{
    m_Desc = desc;
    if (!m_Desc.pvData) {
        m_Desc.pvData = CodaMalloc(m_Desc.cbSize);
        if (!m_Desc.pvData)
            return -5;
        m_ffStatus |= 2;
    }
    if (m_Desc.ffFormat == 0x80000000)
        m_ffStatus |= 0x80;
    m_ffStatus |= 1;
    return 0;
}
