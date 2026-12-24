// CSalSwBaseVoice::GetPlayCursor() const -- the read position of the play buffer in bytes, plus the start of the loop when the play buffer is not the data
//   of the source's own buffer; 0 without a buffer
// Leaf: ?GetPlayCursor@CSalSwBaseVoice@@UBEIXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F510, 62 bytes, thiscall, plain `ret`; slot 13 of the software voice tables 0x012B5C60, 0x012B5CD0, 0x012B5D70 and
//   0x012B8AE0; no call.
// Name: GameCODA SDK 2.10, CODAApi.lib SalSwBaseVoice.obj (one source, descriptive_names line).
// Callee: CSalBufferBase::GetDesc 0x00C3C4A0, once for the data pointer and once for the start of the loop.
// Shape: the outer `if (m_pcBuffer) { ... } return 0;`; the play buffer pointer and the product are taken into locals before the first call.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALSWBUFFER_CURSOR_PORT30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#include "engine/CSalSwBaseVoice.h"
#include "engine/CSalBuffer.h"

unsigned int CSalSwBaseVoice::GetPlayCursor() const
{
    if (m_pcBuffer) {
        void* pvPlay = m_PlayBuffer.GetBuffer();
        unsigned int cbCursor = m_PlayBuffer.GetReadPos() * m_PlayBuffer.GetObjectSize();
        if (pvPlay != m_pcBuffer->GetDesc().pvData)
            cbCursor += m_pcBuffer->GetDesc().cbLoopStart;
        return cbCursor;
    }
    return 0;
}
