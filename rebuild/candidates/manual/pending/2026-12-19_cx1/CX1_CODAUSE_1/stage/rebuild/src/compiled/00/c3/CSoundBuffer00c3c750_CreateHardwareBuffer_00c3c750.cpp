// CSalBuffer::Use() -- create the buffer's OpenAL copy on first use: with a platform whose hardware layer exists (g_pSal, m_pHw +0x1D4)
//   and the OpenAL buffer not yet created (+0x38 bit 0), refuse a descriptor of more than two channels with -14 (C_ERR_BUFFERTYPE),
//   otherwise create the OpenAL buffer (+0x30) from the descriptor; without a hardware layer it returns 0
// Leaf: ?Use@CSalBuffer@@QAEHXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3C750, 69 bytes (+ int3 padding), thiscall, plain `ret`.
// Names (CX1 CX1_CODAUSE_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalBuffer.obj ?Use@CSalBuffer@@QAEHXZ
//   (nodup, 39 bytes). Native fork: the SDK tests g_OpenAL.IsLoaded() and has no channel check; retail tests the platform's hardware
//   layer and refuses more than two channels. Was ?CreateHardwareBuffer@CSoundBuffer_00c3c750@@QAEJXZ on a row-local model; its callers
//   SetBuffer 0x00C43E20 and QueueBuffer 0x00C43F80 bind ?Use@CSalBuffer@@QAEHXZ since CX1_CODASNP_1 (main ruling (i)).
// Callees: CSalBufferBase::GetDesc 0x00C3C4A0 (out of line, twice; SDK spelling, already bound there), CSalOpenALBuffer::Create
//   0x00C4DC40 (SDK spelling; was the row-local ?Create@CDeviceBuffer_00c3c750; the address keeps its own self until its port).
// Data: ?g_pSal@@3PAVCSalPlatform@@A (0x0143BC2C), was ?g_pAudioDevice_0143bc2c@@3PAUCAudioDevice_00c3c750@@A at the same address.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_USE_PORT30
#define FABLE_RETAIL_CSALOPENALBUFFER_ISCREATED_INLINE
#include "engine/CSalBuffer.h"
#include "engine/CSalPlatform.h"

int CSalBuffer::Use()
{
    int result = 0;
    if (g_pSal && g_pSal->IsHwCreated() && !m_OALBuffer.IsCreated()) {
        if (GetDesc().nChannels > 2)
            return -14;
        result = m_OALBuffer.Create(GetDesc());
    }
    return result;
}
