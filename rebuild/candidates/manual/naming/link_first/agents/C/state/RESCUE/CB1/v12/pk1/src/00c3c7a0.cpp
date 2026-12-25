// CVtable_012b4f84::SetupEventNotification(const SBufferDesc_00c3c7a0* desc) -- slot-2 override of the sound buffer: adopt the descriptor through the base (0x00C3C4E0, a negative status is returned as is); without a live audio device report 0; a software buffer (+0x38 bit 0) given more than two channels drops its device buffer and returns the base status; otherwise the device buffer (+0x30) is rebuilt from the adopted descriptor (+0x10), and a failure closes the object (base Close) and is returned
// Leaf: ?SetLocalDesc@CSalBuffer@@UAEHABU_CBUFFERDESC@@@Z
// Naming (R1, 2026-12-24): the self was ?SetupEventNotification@CVtable_012b4f84@@UAEJPBUSBufferDesc_00c3c7a0@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C7A0, 107 bytes (+ int3 padding), __fastcall `ret 4`, long status.
// Library: libpk audio (no PDB/RTTI); descriptive names (the slot name follows the landed base 0x00C3C4E0). Slot 2 of
//   the derived vtable 0x012B4F84 (slot 0 0x00C33330, slot 1 0x00C3C720, slot 3 0x00C3C4D0) over the landed base vtable
//   0x012B4F74. The manifest's "Audio_ProcessEventNotification" is propagated.
// Callees: the base SetupEventNotification 0x00C3C4E0 and Close 0x00C3C450 (qualified, direct calls), the device
//   buffer's Destroy 0x00C4D9B0 (stand-in spelling, the create unit) and CSalOpenALBuffer::SetLocalDesc 0x00C4E1B0
//   (engine/CSalOpenALBuffer.h, SDK name; NFB36 run sld, was the stand-in ?Rebuild@CDeviceBuffer_00c3c7a0) on the buffer at +0x30,
//   given the adopted descriptor (+0x10, a _CBUFFERDESC); the device global 0x0143BC2C (+0x1d4 interface).
// Shape: the status lives in edi; the device-missing arms share one `xor eax,eax` exit at the end; the software arm
//   tests the flag first and reads the channel count through the argument (ebx).
#define FABLE_RETAIL_CSALOPENALBUFFER_ISCREATED_INLINE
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

int CSalBuffer::SetLocalDesc(const _CBUFFERDESC& desc)
{
    int result = CSalBufferBase::SetLocalDesc(desc);
    if (result < 0)
        return result;
    if (!g_pSal || !g_pSal->IsHwCreated())
        return 0;
    if (m_OALBuffer.IsCreated() && desc.nChannels > 2) {
        m_OALBuffer.Release();
        return result;
    }
    result = m_OALBuffer.SetLocalDesc(m_Desc);
    if (result >= 0)
        return 0;
    CSalBufferBase::Release();
    return result;
}
