// CVtable_012b4f74::Setup(const SBufferDesc& desc) -- validate the descriptor kind (0..6, else -3), store it via SetDesc, and for kinds 0..2 with sound hardware present create the audio buffer at +0x30, closing the object again when that fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3C6B0, length 97 bytes (`ret 4`).
// Callees: SetDesc @ 0x00C3C3E0 (this chunk), the +0x30 member's Create @ 0x00C4DC40 (catalog: CAudioBuffer::Create),
// Close @ 0x00C3C450 (slot 1 of vtable 0x012B4F74, called non-virtually = qualified call), global 0x0143BC2C (+0x1d4 tested).
// Label: "CShaderRenderManager::SetupProjectionWithValidation" is propagated; same no-RTTI class as 0x00C3C3E0.
// Shape: the `desc.m_kind` test is unsigned (`jbe`/`ja`); the four conditions are one && chain in source order.
// Leaf: ?Create@CSalBuffer@@QAEHABU_CBUFFERDESC@@@Z
// Naming (R1, 2026-12-24): the self was ?Setup@CVtable_012b4f74@@QAEJABUSBufferDesc@@@Z.
#define FABLE_RETAIL_CSALBUFFER_USE_PORT30
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalBuffer.h"
#include "engine/CSalPlatform.h"

int CSalBuffer::Create(const _CBUFFERDESC& desc)
{
    if (desc.nChannels > 6)
        return -3;
    int result = CSalBufferBase::Create(desc);
    if (result >= 0 && g_pSal && g_pSal->IsHwCreated() && desc.nChannels <= 2) {
        result = m_OALBuffer.Create(m_Desc);
        if (result < 0)
            CSalBufferBase::Release();
    }
    return result;
}
